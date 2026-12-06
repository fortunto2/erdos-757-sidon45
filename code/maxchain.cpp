// Max-degree vertex-deletion chain (variant of chain.cpp; same filters, canon, controls).
//
// Delete a MAXIMUM-degree vertex at every step instead of a minimum-degree one. tau still
// drops by at most 1 per deletion (tau_k >= TAU - (N-k)), but m now falls fast, so every
// level holds sparse graphs with large tau: near Henning-Yeo-extremal and few.
// Uses Henning-Yeo (17 tau <= 5n + 3m for linear F7-free 3-graphs) once, for the target:
// deleting v of degree d gives 17(tau-1) <= 5(n-1) + 3(m-d), so Delta <= (s+12)/3 with
// s = 5n + 3m - 17 tau. DCAP is that cap; it is hereditary (degrees only drop).
// The m window per level comes from a DP: m_{k+1} = m_k + d, DCAP >= d >= ceil(3 m_{k+1}/(k+1))
// (max degree >= average), m_k <= k-2, ending in [MMIN, MMAX] at N.
// Every level graph is also checked against HY itself (a violation means a bug or a false
// theorem; it is counted, never silently dropped).
//
// usage: maxchain N MMIN MMAX TAU DCAP OUTDIR [P] [control]
#define main chain_main
#include "chain.cpp"
#undef main
#include <atomic>
#include <queue>
#include <thread>
#include <sys/mman.h>
#include <sys/stat.h>

// Work split (2026-12-04, n=25 straggler): a task is (parent, part); part p of NP takes only
// first pairs with index % NP == p, so one heavy parent spreads over NP workers. Tasks are
// handed out through a shared atomic counter (dynamic, not round-robin). Env: NP (default 1),
// START_K (resume from OUTDIR/level<START_K>.bin), DEDUP_AT (worker dedups when its buffer
// exceeds this many graphs, default 20M).
static int g_part = 0, g_np = 1;
static bool g_sparse = getenv("SPARSE") != nullptr;  // old DFS check (exponential; 4x slower at n27 L22)
static int g_sparse_from = getenv("SPARSE_FROM") ? atoi(getenv("SPARSE_FROM")) : 1 << 30;
// max over vertex sets S spanning an edge of e(S) - |S|, by project selection (edges profit 1, vertices
// cost 1), one max flow per forced edge; small fixed arrays (k <= 32, m <= 32). Same algorithm as
// research/i11/cpp/sparse_check.cpp (checked against the Python min-cut on 172 n=29 classes).
struct Flow {
  int n, head[70], nxt[600], to[600], cap[600], ne, lvl[70], it[70], q[70];
  void init(int nn) { n = nn; ne = 0; for (int i = 0; i < n; i++) head[i] = -1; }
  void add(int a, int b, int c) {
    to[ne] = b; cap[ne] = c; nxt[ne] = head[a]; head[a] = ne++;
    to[ne] = a; cap[ne] = 0; nxt[ne] = head[b]; head[b] = ne++;
  }
  bool bfs(int s, int t) {
    for (int i = 0; i < n; i++) lvl[i] = -1;
    int qh = 0, qt = 0; q[qt++] = s; lvl[s] = 0;
    while (qh < qt) { int v = q[qh++]; for (int e = head[v]; e >= 0; e = nxt[e]) if (cap[e] > 0 && lvl[to[e]] < 0) { lvl[to[e]] = lvl[v] + 1; q[qt++] = to[e]; } }
    return lvl[t] >= 0;
  }
  int dfs(int v, int t, int f) {
    if (v == t) return f;
    for (int &e = it[v]; e >= 0; e = nxt[e])
      if (cap[e] > 0 && lvl[to[e]] == lvl[v] + 1) { int d = dfs(to[e], t, std::min(f, cap[e])); if (d) { cap[e] -= d; cap[e ^ 1] += d; return d; } }
    return 0;
  }
  int maxflow(int s, int t) { int r = 0; while (bfs(s, t)) { for (int i = 0; i < n; i++) it[i] = head[i]; while (int f = dfs(s, t, 1 << 29)) r += f; } return r; }
};
static int max_excess(const G &h) {
  static thread_local Flow F;
  const int BIG = 1 << 20;
  int best = -1000;
  for (int f = 0; f < h.m; f++) {
    int s = h.m + h.k, t = s + 1;
    F.init(t + 1);
    for (int i = 0; i < h.m; i++) {
      F.add(s, i, i == f ? BIG : 1);
      for (int v = 0; v < h.k; v++) if (h.e[i] >> v & 1) F.add(i, h.m + v, BIG);
    }
    for (int v = 0; v < h.k; v++) F.add(h.m + v, t, 1);
    int cut = F.maxflow(s, t);
    best = std::max(best, (BIG + h.m - 1 - cut) - (BIG - 1));
    if (best > -2) return best;
  }
  return best;
}
static size_t g_raw = 0;  // raw count before the k-way merge dedup
static size_t g_dedup_at = (size_t)-1;  // next in-pick dedup point: max(DEDUP_AT, 2 * unique size)
static size_t g_dedup_base = (size_t)-1;

static int DCAP;
static bool feas[40][64];

static void build_windows() {
  for (int m = 0; m < 64; m++) feas[N][m] = m >= MMIN && m <= MMAX;
  for (int k = N - 1; k >= 0; k--)
    for (int m = 0; m < 64; m++) {
      feas[k][m] = false;
      if (m > (k >= 2 ? k - 2 : 0)) continue;
      for (int d = 0; d <= DCAP && m + d < 64; d++) {
        int m2 = m + d;
        if (!feas[k + 1][m2]) continue;
        if (3 * m2 > d * (k + 1)) continue;  // d >= average degree of H_{k+1}
        feas[k][m] = true;
      }
    }
}

// all ways to pick d pairwise-disjoint pairs (indices increasing) whose transversal-hit sets
// have empty common intersection (if need) and whose touched vertices keep degree < d+1.
static void pick(const G &g, int k, const std::vector<uint32_t> &pairs, const std::vector<uint64_t> &S,
                 size_t W, bool need, int d, size_t from, uint32_t used, const uint64_t *acc,
                 uint32_t *chosen, int c, uint32_t forbid, std::vector<G> &out) {
  if (c == d) {
    if (need)
      for (size_t w = 0; w < W; w++)
        if (acc[w]) return;
    G h = g;
    h.k = k;
    uint32_t nv = 1u << g.k;
    for (int i = 0; i < d; i++) h.e[h.m++] = chosen[i] | nv;
    if (!has_sdr(h) || has_f7(h)) return;
    if (g_sparse && !sparse_ok(h)) return;  // SPARSE=1: hereditary e(S) <= |S|-2 (Ma-Tang L2.4 on every subset)
    out.push_back(canon(h));
    if (out.size() > g_dedup_at) {  // one heavy (parent, part) task must not grow without bound
      dedup(out);
      g_dedup_at = std::max(g_dedup_base, 2 * out.size());  // no re-sort on every push when many are unique
    }
    return;
  }
  for (size_t i = from; i < pairs.size(); i++) {
    if (c == 0 && g_np > 1 && (int)(i % g_np) != g_part) continue;
    uint32_t p = pairs[i];
    if (p & (used | forbid)) continue;
    uint64_t a2buf[W];  // stack (GNU VLA); was a heap vector per recursion node
    if (need)
      for (size_t w = 0; w < W; w++) a2buf[w] = acc[w] & S[i * W + w];
    chosen[c] = p;
    pick(g, k, pairs, S, W, need, d, i + 1, used | p, a2buf, chosen, c + 1, forbid, out);
  }
}

static void extend_max(const G &g, std::vector<G> &out) {
  int k = g.k + 1;
  int deg[32] = {0};
  for (int i = 0; i < g.m; i++)
    for (int v = 0; v < g.k; v++) deg[v] += g.e[i] >> v & 1;
  int dmax = 0;
  for (int v = 0; v < g.k; v++) dmax = std::max(dmax, deg[v]);
  uint32_t covered[32] = {0};
  for (int i = 0; i < g.m; i++)
    for (int v = 0; v < g.k; v++)
      if (g.e[i] >> v & 1) covered[v] |= g.e[i];
  std::vector<uint32_t> pairs;
  for (int a = 0; a < g.k; a++)
    for (int b = a + 1; b < g.k; b++)
      if (!(covered[a] >> b & 1)) pairs.push_back(1u << a | 1u << b);
  int tl = lo_tau(k);
  bool need = !tau_ge(g, tl);
  if (need && !tau_ge(g, tl - 1)) return;
  std::vector<uint32_t> T;
  if (need) min_transversals(g, tl - 1, T);
  size_t W = std::max<size_t>((T.size() + 63) / 64, 1);
  std::vector<uint64_t> S(pairs.size() * W, 0);
  if (need)
    for (size_t i = 0; i < pairs.size(); i++)
      for (size_t t = 0; t < T.size(); t++)
        if (T[t] & pairs[i]) S[i * W + t / 64] |= 1ull << (t % 64);
  for (int d = std::max(dmax, 0); d <= DCAP; d++) {
    if (!feas[k][g.m + d]) continue;
    if (d == 0 && need) continue;
    // new vertex is a max-degree vertex: touched vertices need deg + 1 <= d
    uint32_t forbid = 0;
    for (int v = 0; v < g.k; v++)
      if (deg[v] + 1 > d) forbid |= 1u << v;
    std::vector<uint64_t> acc(W, ~0ull);
    if (need && T.size() % 64) acc[W - 1] = (1ull << (T.size() % 64)) - 1;
    uint32_t chosen[16];  // was 8: overflow at degree 9 (unreached in runs)
    pick(g, k, pairs, S, W, need, d, 0, 0, acc.data(), chosen, 0, forbid, out);
  }
}

int main(int argc, char **argv) {
  if (getenv("MERGE_OUT")) {  // MERGE_OUT=f maxchain merge a.bin b.bin ...: f = dedup(union of the blocks)
    std::vector<G> all;
    for (int i = 2; i < argc; i++) {
      if (access(argv[i], R_OK) != 0) { fprintf(stderr, "missing %s\n", argv[i]); return 5; }
      auto v = read_level(argv[i]);
      all.insert(all.end(), v.begin(), v.end());
    }
    dedup(all);
    std::string f = getenv("MERGE_OUT");
    write_level(f + ".tmp", all);
    if (rename((f + ".tmp").c_str(), f.c_str()) != 0) return 6;
    printf("merged %d files -> %s: %zu classes\n", argc - 2, f.c_str(), all.size());
    return 0;
  }
  if (argc < 7) {
    fprintf(stderr, "usage: maxchain N MMIN MMAX TAU DCAP OUTDIR [P] [control]\n");
    return 1;
  }
  N = atoi(argv[1]);
  MMIN = atoi(argv[2]);
  MMAX = atoi(argv[3]);
  if (MMAX > G::MAXE) { fprintf(stderr, "MMAX %d exceeds edge capacity %d\n", MMAX, G::MAXE); return 2; }  // MAXE guard
  TAU = atoi(argv[4]);
  DCAP = atoi(argv[5]);
  std::string dir = argv[6];
  int P = argc > 7 ? atoi(argv[7]) : 1;
  nauty_check(WORDSIZE, 1, MAXN, NAUTYVERSIONID);
  build_windows();
  for (int k = 0; k <= N; k++) {
    printf("window k=%d: m in {", k);
    for (int m = 0; m < 64; m++)
      if (feas[k][m]) printf(" %d", m);
    printf(" }\n");
  }
  std::vector<G> cur(1);
  int k0 = 1;
  if (getenv("START_K")) {
    int sk = atoi(getenv("START_K"));
    cur = read_level(dir + "/level" + std::to_string(sk) + ".bin");
    k0 = sk + 1;
    printf("resume from level %d: %zu classes\n", sk, cur.size());
  }
  size_t FORK_AT = getenv("FORK_AT") ? strtoull(getenv("FORK_AT"), nullptr, 10) : 1000;  // fork workers at this many parents
  int NP = getenv("NP") ? std::max(1, atoi(getenv("NP"))) : 1;
  size_t DEDUP_AT = getenv("DEDUP_AT") ? strtoull(getenv("DEDUP_AT"), nullptr, 10) : 20000000;
  g_dedup_at = g_dedup_base = DEDUP_AT;
  size_t CHUNK = getenv("CHUNK") ? strtoull(getenv("CHUNK"), nullptr, 10) : 0;  // 0: no checkpoints
  auto *next = (std::atomic<size_t> *)mmap(nullptr, sizeof(std::atomic<size_t>), PROT_READ | PROT_WRITE,
                                           MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  auto t0 = std::chrono::steady_clock::now();
  for (int k = k0; k <= N; k++) {
    std::vector<G> nxt;
    if (P <= 1 || cur.size() < FORK_AT) {
      for (auto &g : cur) extend_max(g, nxt);
    } else {
      std::vector<pid_t> kids;
      new (next) std::atomic<size_t>(0);
      size_t ntask = cur.size() * NP;
      // CHUNK mode (checkpoint): tasks go out in blocks of CHUNK; each finished block is written
      // to CKDIR/blk<b>.bin (tmp + rename) and skipped on a rerun, so a stopped box loses at most
      // the blocks in flight. CKDIR encodes k, NP and CHUNK: a rerun must use the same split.
      std::string ckdir;
      size_t nblk = 0;
      // INTERLEAVE_FROM=k: from level k on, block b holds parents b, b+nblk, b+2*nblk, ... (McKay's res/mod
      // split in geng) instead of a contiguous range. Heavy parents sit at the front of cur, so contiguous
      // blocks put them all in block 0, which then runs alone for hours. Same union, so the level is the same.
      bool ilv = CHUNK && getenv("INTERLEAVE_FROM") && k >= atoi(getenv("INTERLEAVE_FROM"));
      if (CHUNK) {
        ckdir = dir + "/ck" + std::to_string(k) + "_np" + std::to_string(NP) + "_c" + std::to_string(CHUNK) + (ilv ? "_i" : "");
        mkdir(ckdir.c_str(), 0755);
        nblk = (ntask + CHUNK - 1) / CHUNK;
      }
      // BLK_LO/BLK_HI: only blocks [lo, hi) of this level, then exit without the merge (a helper run
      // that splits a slow block of a coarser CHUNK; its blocks are joined with MERGE_OUT).
      size_t blk_lo = getenv("BLK_LO") ? strtoull(getenv("BLK_LO"), nullptr, 10) : 0;
      size_t blk_hi = getenv("BLK_HI") ? std::min(nblk, (size_t)strtoull(getenv("BLK_HI"), nullptr, 10)) : nblk;
      bool only_blocks = CHUNK && (getenv("BLK_LO") || getenv("BLK_HI"));
      new (next) std::atomic<size_t>(blk_lo);
      for (int w = 0; w < P && CHUNK; w++) {
        pid_t pid = fork();
        if (pid == 0) {
          g_np = NP;
          for (size_t b; (b = next->fetch_add(1)) < blk_hi;) {
            std::string f = ckdir + "/blk" + std::to_string(b) + ".bin";
            if (access(f.c_str(), R_OK) == 0) continue;
            std::vector<G> o;
            g_dedup_at = g_dedup_base;
            // interleaved: whole parents (all NP parts together, they share children) b, b+nblk, ...
            size_t t0 = ilv ? b * NP : b * CHUNK, t1 = ilv ? ntask : std::min(ntask, (b + 1) * CHUNK);
            for (size_t t = t0; t < t1; t = (ilv && (t + 1) % NP == 0) ? t + 1 + (nblk - 1) * NP : t + 1) {
              g_part = (int)(t % NP);
              extend_max(cur[t / NP], o);
              if (o.size() > g_dedup_at) {
                dedup(o);
                g_dedup_at = std::max(g_dedup_base, 2 * o.size());
              }
            }
            dedup(o);
            write_level(f + ".tmp", o);
            if (rename((f + ".tmp").c_str(), f.c_str()) != 0) _exit(6);
          }
          _exit(0);
        }
        kids.push_back(pid);
      }
      for (int w = 0; w < P && !CHUNK; w++) {
        pid_t pid = fork();
        if (pid == 0) {
          std::vector<G> o;
          g_np = NP;
          for (size_t t; (t = next->fetch_add(1)) < ntask;) {
            g_part = (int)(t % NP);
            extend_max(cur[t / NP], o);
            if (o.size() > g_dedup_at) {
              dedup(o);
              g_dedup_at = std::max(g_dedup_base, 2 * o.size());
            }
          }
          dedup(o);
          write_level(dir + "/shard" + std::to_string(w) + ".bin", o);
          _exit(0);
        }
        kids.push_back(pid);
      }
      for (pid_t p : kids) {  // a dead worker would silently drop its tasks: abort instead
        int st = 0;
        if (waitpid(p, &st, 0) != p || !WIFEXITED(st) || WEXITSTATUS(st) != 0) {
          fprintf(stderr, "worker %d failed (status %d) at level %d\n", (int)p, st, k);
          exit(4);
        }
      }
      if (only_blocks) {
        printf("blocks %zu..%zu of level %d written to %s\n", blk_lo, blk_hi, k, ckdir.c_str());
        exit(0);
      }
      // shards are sorted and deduped: k-way merge (O(N log P)) instead of concat + sort
      int NS = CHUNK ? (int)nblk : P;
      std::vector<std::vector<G>> sh(NS);
      size_t tot = 0;
      for (int w = 0; w < NS; w++) {
        std::string s = CHUNK ? ckdir + "/blk" + std::to_string(w) + ".bin" : dir + "/shard" + std::to_string(w) + ".bin";
        if (access(s.c_str(), R_OK) != 0) { fprintf(stderr, "missing shard %s\n", s.c_str()); exit(5); }
        sh[w] = read_level(s);
        tot += sh[w].size();
        if (!CHUNK) unlink(s.c_str());  // blocks stay until the level file is written
      }
      g_raw = tot;
      nxt.reserve(tot);
      typedef std::pair<size_t, int> HI;  // (pos, shard)
      auto cmp = [&](const HI &a, const HI &b) { return sh[b.second][b.first] < sh[a.second][a.first]; };
      std::priority_queue<HI, std::vector<HI>, decltype(cmp)> pq(cmp);
      for (int w = 0; w < NS; w++)
        if (!sh[w].empty()) pq.push({0, w});
      while (!pq.empty()) {
        HI t = pq.top();
        pq.pop();
        const G &g = sh[t.second][t.first];
        if (nxt.empty() || !(nxt.back() == g)) nxt.push_back(g);
        if (t.first + 1 < sh[t.second].size()) pq.push({t.first + 1, t.second});
      }
    }
    size_t raw = g_raw ? g_raw : nxt.size();
    g_raw = 0;
    dedup(nxt);
    // SPARSE_FROM=k: drop classes with a vertex set S, e(S) > |S| - 2 (max flow), once per class after
    // dedup. Per child (inside pick) it cost 6x at n27 L22 (689 s vs 108 s) for a 0.01% cut; per class it
    // is ~raw/classes times cheaper, and it still halves the next level where the cut is 47-99% (n=29).
    if (!nxt.empty() && nxt[0].k >= g_sparse_from) {
      int T = std::max(1, P);
      std::vector<char> bad(nxt.size(), 0);
      std::vector<std::thread> th;
      for (int w = 0; w < T; w++)
        th.emplace_back([&, w] { for (size_t i = w; i < nxt.size(); i += T) bad[i] = max_excess(nxt[i]) > -2; });
      for (auto &t : th) t.join();
      size_t j = 0;
      for (size_t i = 0; i < nxt.size(); i++) if (!bad[i]) nxt[j++] = nxt[i];
      printf("sparse filter level %d: dropped %zu of %zu classes\n", nxt[0].k, nxt.size() - j, nxt.size());
      nxt.resize(j);
    }
    std::map<std::pair<int, int>, long> by;
    long hy_bad = 0;
    {
      int T = std::max(1, P);
      std::vector<std::map<std::pair<int, int>, long>> bys(T);
      std::vector<long> bad(T, 0);
      std::vector<std::thread> th;
      for (int w = 0; w < T; w++)
        th.emplace_back([&, w] {
          for (size_t i = w; i < nxt.size(); i += T) {
            const G &g = nxt[i];
            int t = tau_of(g);
            bys[w][{g.m, t}]++;
            if (17 * t > 5 * g.k + 3 * g.m) bad[w]++;
          }
        });
      for (auto &t : th) t.join();
      for (int w = 0; w < T; w++) {
        for (auto &[key, c] : bys[w]) by[key] += c;
        hy_bad += bad[w];
      }
    }
    double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    printf("level k=%d: %zu classes (raw %zu) tau>=%d HY-violations=%ld t=%.1fs |", k, nxt.size(),
           raw, lo_tau(k), hy_bad, sec);
    for (auto &[key, c] : by) printf(" m%d/t%d:%ld", key.first, key.second, c);
    printf("\n");
    fflush(stdout);
    write_level(dir + "/level" + std::to_string(k) + ".bin", nxt);
    cur.swap(nxt);
    if (getenv("CHUNK2")) CHUNK = strtoull(getenv("CHUNK2"), nullptr, 10);  // finer blocks after the first level
  }
  FILE *f = fopen((dir + "/final.txt").c_str(), "w");
  for (auto &g : cur) {
    fprintf(f, "%d %d %d", g.k, g.m, getenv("NO_TAU") ? -1 : tau_of(g));  // NO_TAU: fast dump of a level
    for (int i = 0; i < g.m; i++) {
      fprintf(f, " ");
      int c = 0;
      for (int v = 0; v < g.k; v++)
        if (g.e[i] >> v & 1) fprintf(f, c++ ? ",%d" : "%d", v);
    }
    fprintf(f, "\n");
  }
  fclose(f);
  if (argc > 8) {
    FILE *c = fopen(argv[8], "r");
    char line[4096];
    while (fgets(line, sizeof line, c)) {
      G g;
      char *p = line;
      char name[64];
      int off, kk;
      if (sscanf(p, "%63s %d%n", name, &kk, &off) != 2) continue;
      p += off;
      g.k = kk;
      int a, b, d;
      while (sscanf(p, " %d,%d,%d%n", &a, &b, &d, &off) == 3) g.e[g.m++] = 1u << a | 1u << b | 1u << d, p += off;
      G h = canon(g);
      printf("control %s: %s\n", name, std::binary_search(cur.begin(), cur.end(), h) ? "FOUND" : "MISSING");
    }
  }
  return 0;
}
