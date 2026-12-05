// Independent re-implementation of one step of the max-degree chain (Erdős #757).
//
// Written from the spec in docs/paper-757/main.tex ("Maximum-degree chain"), sharing no code
// with chain.cpp / maxchain.cpp / review/*. In particular:
//   - canonical form: own individualisation-refinement (colour refinement on vertices, lex-min
//     certificate over all leaves, twin and component reduction); no nauty;
//   - pair choice: matchings enumerated vertex by vertex (lowest free vertex is skipped or
//     matched), not pair-index subsets;
//   - tau: minimum transversals of the parent listed by exclusion branching with a packing
//     lower bound (each set reached once, no dedup); every kept child is re-checked by a direct
//     branch-and-bound tau on the child, and a sample of rejected children too (lemma audit);
//   - linearity, max-degree property, Delta <= cap and the m window are re-checked on the child;
//   - F7 by a different search: two disjoint edges e, f and a centre c carrying three edges
//     {c, x in e, y in f};
//   - SDR by BFS augmenting paths.
//
// Spec of a step (k-1 -> k, run parameters N MMIN MMAX TAU DCAP):
//   child = parent + new vertex z with d pairwise disjoint pairs, each pair uncovered in the
//   parent; 0 <= d <= DCAP; every vertex of the child has degree <= d (so z is a max-degree
//   vertex); (k, m+d) in window W_k; tau(child) >= TAU - (N - k); child F7-free; child has an
//   SDR (injective middle assignment). Window: W_N = [MMIN, MMAX] ∩ [0, N-2]; m ∈ W_k iff
//   m <= k-2 (m = 0 for k < 2) and ∃ d in [0, DCAP]: m + d ∈ W_{k+1}, 3(m+d) <= d(k+1).
//
// usage:
//   indep step N MMIN MMAX TAU DCAP IN RECSIZE OUT THREADS [AUDIT_EVERY]
//       IN = level file (RECSIZE 76 or 132), "EMPTY" for level 0, or a text file (RECSIZE 0);
//       env K=k names the child level when IN has no records
//   indep canon IN RECSIZE OUT THREADS          canonical class set of a stored level/final
//   indep selftest
// OUT: one canonical class per line, "k m tau a,b,c a,b,c ...", sorted, unique.

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

static constexpr int MAXV = 30, MAXM = 30;

struct Hg {  // 3-uniform hypergraph, edges as vertex bitmasks
  int n = 0, m = 0;
  uint32_t e[MAXM];
};

struct Form {  // canonical form: n, m, sorted edge masks
  static constexpr int CAP = 28;  // m <= 27 for n = 29 (was 24 up to n = 25)
  uint8_t n, m;
  uint32_t e[CAP];
  bool operator<(const Form &o) const {
    if (n != o.n) return n < o.n;
    if (m != o.m) return m < o.m;
    return memcmp(e, o.e, 4 * m) < 0;
  }
  bool operator==(const Form &o) const { return n == o.n && m == o.m && !memcmp(e, o.e, 4 * m); }
};

// ---------------------------------------------------------------- invariants

static int degree_of(const Hg &h, int v) {
  int d = 0;
  for (int i = 0; i < h.m; i++) d += h.e[i] >> v & 1;
  return d;
}

static bool linear(const Hg &h) {
  for (int i = 0; i < h.m; i++) {
    if (__builtin_popcount(h.e[i]) != 3) return false;
    for (int j = i + 1; j < h.m; j++)
      if (__builtin_popcount(h.e[i] & h.e[j]) > 1) return false;
  }
  return true;
}

// is there a set of <= L vertices meeting every edge? greedy disjoint-edge packing bound.
static bool cover_le(const uint32_t *e, int m, uint32_t taken, uint32_t banned, int L) {
  uint32_t used = 0;
  int pack = 0, pick = -1, best = 4;
  for (int i = 0; i < m; i++) {
    if (e[i] & taken) continue;
    uint32_t free = e[i] & ~banned;
    if (!free) return false;
    int f = __builtin_popcount(free);
    if (f < best) best = f, pick = i;
    if (!(e[i] & used)) used |= e[i], pack++;
  }
  if (pick < 0) return true;
  if (pack > L) return false;
  uint32_t free = e[pick] & ~banned;
  while (free) {  // exclusion branching: take the lowest, or ban it and go on
    uint32_t b = free & -free;
    free ^= b;
    if (cover_le(e, m, taken | b, banned, L - 1)) return true;
    banned |= b;
  }
  return false;
}

static int tau_exact(const Hg &h) {
  int L = 0;
  while (!cover_le(h.e, h.m, 0, 0, L)) L++;
  return L;
}

// all vertex sets of size exactly L meeting every edge, assuming tau == L
static void covers_eq(const uint32_t *e, int m, uint32_t taken, uint32_t banned, int L,
                      std::vector<uint32_t> &out) {
  uint32_t used = 0;
  int pack = 0, pick = -1, best = 4;
  for (int i = 0; i < m; i++) {
    if (e[i] & taken) continue;
    uint32_t free = e[i] & ~banned;
    if (!free) return;
    int f = __builtin_popcount(free);
    if (f < best) best = f, pick = i;
    if (!(e[i] & used)) used |= e[i], pack++;
  }
  if (pick < 0) {
    if (L == 0) out.push_back(taken);  // L > 0 would mean tau < assumed: caller checks
    else out.push_back(taken | 0x80000000u);
    return;
  }
  if (pack > L) return;
  uint32_t free = e[pick] & ~banned;
  while (free) {
    uint32_t b = free & -free;
    free ^= b;
    covers_eq(e, m, taken | b, banned, L - 1, out);
    banned |= b;
  }
}

// SDR: distinct representative per edge, BFS augmenting paths
static bool sdr(const Hg &h) {
  int owner[MAXV], rep[MAXM];
  for (int v = 0; v < MAXV; v++) owner[v] = -1;
  for (int s = 0; s < h.m; s++) {
    int prev_e[MAXM], via[MAXM], q[MAXM], qh = 0, qt = 0;
    bool seen_e[MAXM] = {false};
    q[qt++] = s, seen_e[s] = true, prev_e[s] = -1;
    int endv = -1, ende = -1;
    while (qh < qt && endv < 0) {
      int i = q[qh++];
      for (uint32_t x = h.e[i]; x; x &= x - 1) {
        int v = __builtin_ctz(x);
        if (owner[v] < 0) { endv = v, ende = i; break; }
        int j = owner[v];
        if (!seen_e[j]) seen_e[j] = true, prev_e[j] = i, via[j] = v, q[qt++] = j;
      }
    }
    if (endv < 0) return false;
    int i = ende, v = endv;  // flip the path
    while (i >= 0) {
      owner[v] = i, rep[i] = v;
      if (prev_e[i] < 0) break;
      v = via[i];
      i = prev_e[i];
    }
  }
  return true;
}

// F7 = {012,034,056,135,246}: disjoint edges e={1,3,5}, f={2,4,6} and a centre c whose three
// edges each take one point of e and one of f.
static bool contains_f7(const Hg &h) {
  for (int i = 0; i < h.m; i++)
    for (int j = i + 1; j < h.m; j++) {
      uint32_t a = h.e[i], b = h.e[j];
      if (a & b) continue;
      int cnt[MAXV] = {0};
      for (int t = 0; t < h.m; t++) {
        uint32_t g = h.e[t];
        if (__builtin_popcount(g & a) != 1 || __builtin_popcount(g & b) != 1) continue;
        uint32_t c = g & ~(a | b);
        if (__builtin_popcount(c) != 1) continue;
        if (++cnt[__builtin_ctz(c)] >= 3) return true;
      }
    }
  return false;
}

// ---------------------------------------------------------------- canonical form

static std::atomic<long> g_max_leaves{0};  // diagnostics

struct Canon {
  int n, m;
  uint32_t e[MAXM];
  int inc[MAXV][16], deg[MAXV];
  std::vector<uint32_t> best;
  long leaves;

  int refine(int *col) const {  // returns number of colours, col = ranks 0..c-1
    int ncol = 0;
    for (;;) {
      std::array<uint16_t, 18> sig[MAXV];
      for (int v = 0; v < n; v++) {
        auto &s = sig[v];
        s.fill(0xFFFF);
        s[0] = col[v];
        uint16_t p[16];
        for (int t = 0; t < deg[v]; t++) {
          uint32_t o = e[inc[v][t]] & ~(1u << v);
          int x = col[__builtin_ctz(o)], y = col[31 - __builtin_clz(o)];
          p[t] = x < y ? x * 64 + y : y * 64 + x;
        }
        std::sort(p, p + deg[v]);
        for (int t = 0; t < deg[v]; t++) s[1 + t] = p[t];
      }
      int idx[MAXV];
      for (int v = 0; v < n; v++) idx[v] = v;
      std::sort(idx, idx + n, [&](int a, int b) { return sig[a] < sig[b]; });
      int c = 0;
      for (int r = 0; r < n; r++) {
        if (r && sig[idx[r]] != sig[idx[r - 1]]) c++;
        col[idx[r]] = c;
      }
      c++;
      if (c == ncol) return c;
      ncol = c;
    }
  }

  void search(int *col, int ncol) {
    if (ncol == n) {
      leaves++;
      std::vector<uint32_t> cert(m);
      for (int i = 0; i < m; i++) {
        uint32_t mk = 0;
        for (uint32_t x = e[i]; x; x &= x - 1) mk |= 1u << col[__builtin_ctz(x)];
        cert[i] = mk;
      }
      std::sort(cert.begin(), cert.end());
      if (best.empty() || cert < best) best = cert;
      return;
    }
    int size[MAXV] = {0};
    for (int v = 0; v < n; v++) size[col[v]]++;
    int tc = -1;
    for (int c = 0; c < ncol; c++)
      if (size[c] > 1 && (tc < 0 || size[c] < size[tc])) tc = c;
    std::vector<int> tried;
    for (int v = 0; v < n; v++) {
      if (col[v] != tc) continue;
      bool twin = false;  // same incident edge set as an earlier candidate
      for (int u : tried)
        if (deg[u] == deg[v] && std::equal(inc[u], inc[u] + deg[u], inc[v])) twin = true;
      if (twin) continue;
      tried.push_back(v);
      int c2[MAXV];
      for (int u = 0; u < n; u++) c2[u] = 2 * col[u] + (col[u] == tc && u != v);
      int nc = refine(c2);
      search(c2, nc);
    }
  }

  // canonical sorted edge list of a connected hypergraph on n vertices
  std::vector<uint32_t> run(int n_, int m_, const uint32_t *e_) {
    n = n_, m = m_;
    memcpy(e, e_, 4 * m);
    for (int v = 0; v < n; v++) deg[v] = 0;
    for (int i = 0; i < m; i++)
      for (uint32_t x = e[i]; x; x &= x - 1) {
        int v = __builtin_ctz(x);
        inc[v][deg[v]++] = i;
      }
    best.clear();
    leaves = 0;
    int col[MAXV] = {0};
    int nc = refine(col);
    search(col, nc);
    for (long cur = g_max_leaves.load(); leaves > cur && !g_max_leaves.compare_exchange_weak(cur, leaves);) {
    }
    return best;
  }
};

static Form canon_form(const Hg &h) {
  int comp[MAXV];
  for (int v = 0; v < h.n; v++) comp[v] = v;
  auto find = [&](int v) {
    while (comp[v] != v) v = comp[v] = comp[comp[v]];
    return v;
  };
  for (int i = 0; i < h.m; i++) {
    int r = find(__builtin_ctz(h.e[i]));
    for (uint32_t x = h.e[i]; x; x &= x - 1) comp[find(__builtin_ctz(x))] = r;
  }
  struct Part { int n; std::vector<uint32_t> cert; };
  std::vector<Part> parts;
  int isolated = 0;
  thread_local Canon C;
  for (int r = 0; r < h.n; r++) {
    if (find(r) != r) continue;
    int loc[MAXV], cn = 0;
    for (int v = 0; v < h.n; v++)
      if (find(v) == r) loc[v] = cn++;
    uint32_t ce[MAXM];
    int cm = 0;
    for (int i = 0; i < h.m; i++)
      if (find(__builtin_ctz(h.e[i])) == r) {
        uint32_t mk = 0;
        for (uint32_t x = h.e[i]; x; x &= x - 1) mk |= 1u << loc[__builtin_ctz(x)];
        ce[cm++] = mk;
      }
    if (cm == 0) { isolated++; continue; }
    parts.push_back({cn, C.run(cn, cm, ce)});
  }
  std::sort(parts.begin(), parts.end(), [](const Part &a, const Part &b) {
    if (a.n != b.n) return a.n < b.n;
    if (a.cert.size() != b.cert.size()) return a.cert.size() < b.cert.size();
    return a.cert < b.cert;
  });
  Form f;
  memset(&f, 0, sizeof f);
  f.n = h.n, f.m = h.m;
  int off = 0, k = 0;
  for (auto &p : parts) {
    for (uint32_t c : p.cert) f.e[k++] = c << off;
    off += p.n;
  }
  std::sort(f.e, f.e + f.m);
  (void)isolated;
  return f;
}

// ---------------------------------------------------------------- windows

static bool W[MAXV + 2][64];
static void windows(int N, int MMIN, int MMAX, int DCAP) {
  memset(W, 0, sizeof W);
  for (int m = MMIN; m <= MMAX && m < 64; m++)
    if (m >= 0 && m <= std::max(N - 2, 0)) W[N][m] = true;
  for (int k = N - 1; k >= 0; k--)
    for (int m = 0; m <= std::max(k - 2, 0); m++)
      for (int d = 0; d <= DCAP; d++)
        if (m + d < 64 && W[k + 1][m + d] && 3 * (m + d) <= d * (k + 1)) W[k][m] = true;
}

// ---------------------------------------------------------------- the step

struct Stats {
  long parents = 0, leaves = 0, tau_pass = 0, kept = 0;
  long audit = 0, audit_bad = 0, recheck_bad = 0, assert_bad = 0;
};

struct Step {
  int N, TAU, DCAP, k, tl;
  long audit_every;
  Stats st;
  std::vector<Form> out;
  // per parent
  Hg P;
  int deg[MAXV], dmax;
  uint32_t cov[MAXV];
  bool need;
  std::vector<uint32_t> T;  // (tl-1)-transversals of the parent when need
  int Wn = 0;                    // words per bitset over T
  std::vector<uint64_t> inT;     // inT[v]: the transversals containing vertex v
  std::vector<uint64_t> alive;   // alive[c]: transversals meeting each of the first c pairs
  uint32_t pr[16];
  int d;

  void leaf(int c) {
    st.leaves++;
    bool pass = true;  // no (tl-1)-transversal of the parent meets all c pairs
    if (need)
      for (int w = 0; w < Wn; w++)
        if (alive[c * Wn + w]) { pass = false; break; }
    Hg h = P;
    h.n = k;
    for (int i = 0; i < c; i++) h.e[h.m++] = pr[i] | 1u << (k - 1);
    if (!pass) {
      if (audit_every && st.leaves % audit_every == 0) {
        st.audit++;
        if (tau_exact(h) >= tl) st.audit_bad++;
      }
      return;
    }
    st.tau_pass++;
    if (!sdr(h) || contains_f7(h)) return;
    if (tau_exact(h) < tl) st.recheck_bad++;  // direct check of the transversal lemma
    bool ok = linear(h) && W[k][h.m];
    for (int v = 0; v < k; v++) ok &= degree_of(h, v) <= d;
    ok &= degree_of(h, k - 1) == d && d <= DCAP;
    if (!ok) { st.assert_bad++; return; }
    st.kept++;
    out.push_back(canon_form(h));
    if (out.size() > (1u << 20)) {
      std::sort(out.begin(), out.end());
      out.erase(std::unique(out.begin(), out.end()), out.end());
    }
  }

  // match: free = vertices still allowed; c pairs chosen; need d in total
  void match(uint32_t free, int c) {
    if (c == d) { leaf(c); return; }
    if (__builtin_popcount(free) < 2 * (d - c)) return;
    int u = __builtin_ctz(free);
    uint32_t rest = free & ~(1u << u);
    for (uint32_t x = rest & ~cov[u]; x; x &= x - 1) {
      int w = __builtin_ctz(x);
      pr[c] = 1u << u | 1u << w;
      if (need)
        for (int i = 0; i < Wn; i++)
          alive[(c + 1) * Wn + i] = alive[c * Wn + i] & (inT[u * Wn + i] | inT[w * Wn + i]);
      match(rest & ~(1u << w), c + 1);
    }
    match(rest, c);  // u stays unmatched
  }

  void parent(const Hg &g) {
    st.parents++;
    P = g;
    int n0 = g.n;
    dmax = 0;
    for (int v = 0; v < n0; v++) {
      deg[v] = degree_of(g, v);
      dmax = std::max(dmax, deg[v]);
      cov[v] = 1u << v;
    }
    for (int i = 0; i < g.m; i++)
      for (uint32_t x = g.e[i]; x; x &= x - 1) cov[__builtin_ctz(x)] |= g.e[i];
    int tp = tau_exact(g);
    need = tp < tl;
    T.clear();
    if (need) {
      if (tp < tl - 1) return;  // child tau <= tp + 1 < tl
      covers_eq(g.e, g.m, 0, 0, tl - 1, T);
      for (uint32_t t : T)
        if (t >> 31) { st.assert_bad++; return; }
      Wn = std::max<int>(1, (T.size() + 63) / 64);
      inT.assign(n0 * Wn, 0);
      for (size_t j = 0; j < T.size(); j++)
        for (uint32_t x = T[j]; x; x &= x - 1) inT[__builtin_ctz(x) * Wn + j / 64] |= 1ull << (j % 64);
      alive.assign((DCAP + 1) * Wn, 0);
      for (size_t j = 0; j < T.size(); j++) alive[j / 64] |= 1ull << (j % 64);
    }
    for (d = dmax; d <= DCAP; d++) {
      if (g.m + d >= 64 || !W[k][g.m + d]) continue;
      uint32_t allowed = 0;
      for (int v = 0; v < n0; v++)
        if (deg[v] + 1 <= d) allowed |= 1u << v;
      match(allowed, 0);
    }
  }
};

// ---------------------------------------------------------------- io

static std::vector<Hg> read_input(const char *path, int rec) {
  std::vector<Hg> v;
  if (!strcmp(path, "EMPTY")) { v.push_back(Hg{}); return v; }
  FILE *f = fopen(path, "rb");
  if (!f) { perror(path); exit(3); }
  if (rec == 0) {  // text: "k m tau a,b,c ..."
    char line[8192];
    while (fgets(line, sizeof line, f)) {
      Hg h;
      int k, m, t, off;
      char *p = line;
      if (sscanf(p, "%d %d %d%n", &k, &m, &t, &off) != 3) continue;
      p += off;
      h.n = k;
      int a, b, c;
      while (sscanf(p, " %d,%d,%d%n", &a, &b, &c, &off) == 3) h.e[h.m++] = 1u << a | 1u << b | 1u << c, p += off;
      if (h.m != m) { fprintf(stderr, "bad line\n"); exit(4); }
      v.push_back(h);
    }
  } else {
    std::vector<uint8_t> buf(rec);
    while (fread(buf.data(), rec, 1, f) == 1) {
      Hg h;
      h.n = buf[0], h.m = buf[1];
      int cap = (rec - 4) / 4;
      if (h.m > cap || h.m > MAXM) { fprintf(stderr, "record m=%d > %d\n", h.m, cap); exit(4); }
      memcpy(h.e, buf.data() + 4, 4 * h.m);
      for (int i = 0; i < h.m; i++)
        if (__builtin_popcount(h.e[i]) != 3 || (h.e[i] >> h.n)) { fprintf(stderr, "bad edge\n"); exit(4); }
      v.push_back(h);
    }
  }
  fclose(f);
  return v;
}

static void write_forms(const char *path, std::vector<Form> &forms, std::map<std::pair<int, int>, long> &by) {
  FILE *f = fopen(path, "w");
  for (auto &F : forms) {
    Hg h;
    h.n = F.n, h.m = F.m;
    memcpy(h.e, F.e, 4 * F.m);
    int t = tau_exact(h);
    by[{F.m, t}]++;
    fprintf(f, "%d %d %d", F.n, F.m, t);
    for (int i = 0; i < F.m; i++) {
      int c = 0;
      fprintf(f, " ");
      for (int v = 0; v < F.n; v++)
        if (F.e[i] >> v & 1) fprintf(f, c++ ? ",%d" : "%d", v);
    }
    fprintf(f, "\n");
  }
  fclose(f);
}

static void merge_unique(std::vector<std::vector<Form>> &parts, std::vector<Form> &all) {
  for (auto &p : parts) all.insert(all.end(), p.begin(), p.end()), std::vector<Form>().swap(p);
  std::sort(all.begin(), all.end());
  all.erase(std::unique(all.begin(), all.end()), all.end());
}

static void print_by(const std::map<std::pair<int, int>, long> &by) {
  for (auto &[key, c] : by) printf(" m%d/t%d:%ld", key.first, key.second, c);
  printf("\n");
}

// ---------------------------------------------------------------- selftest

static int selftest() {
  int bad = 0;
  auto mk = [](int n, std::vector<std::array<int, 3>> es) {
    Hg h;
    h.n = n;
    for (auto &x : es) h.e[h.m++] = 1u << x[0] | 1u << x[1] | 1u << x[2];
    return h;
  };
  Hg f7 = mk(7, {{0, 1, 2}, {0, 3, 4}, {0, 5, 6}, {1, 3, 5}, {2, 4, 6}});
  Hg fano = mk(7, {{0, 1, 2}, {0, 3, 4}, {0, 5, 6}, {1, 3, 5}, {1, 4, 6}, {2, 3, 6}, {2, 4, 5}});
  Hg pasch = mk(6, {{0, 1, 2}, {0, 3, 4}, {1, 3, 5}, {2, 4, 5}});
  // Fano: every two lines meet, so no two disjoint edges and no F7
  Hg f7m = mk(7, {{0, 1, 2}, {0, 3, 4}, {0, 5, 6}, {1, 3, 5}, {2, 4, 5}});  // not F7 (shares 5)
  bad += !contains_f7(f7) + contains_f7(fano) + contains_f7(pasch) + contains_f7(f7m);
  bad += (tau_exact(f7) != 3) + (tau_exact(fano) != 3) + (tau_exact(pasch) != 2);
  bad += !sdr(fano) + !sdr(pasch);
  Hg k4 = mk(4, {{0, 1, 2}, {0, 1, 3}, {0, 2, 3}, {1, 2, 3}});  // 4 edges on 4 points: SDR ok
  Hg k4p = mk(4, {{0, 1, 2}, {0, 1, 3}, {0, 2, 3}, {1, 2, 3}});
  k4p.e[k4p.m++] = 0x7;  // 5 edges on 4 points: no SDR
  bad += !sdr(k4) + sdr(k4p);
  // canonical form invariant under random relabelling
  std::mt19937 rng(7);
  for (const Hg &g : {f7, fano, pasch, f7m}) {
    Form a = canon_form(g);
    for (int r = 0; r < 200; r++) {
      int p[MAXV];
      for (int v = 0; v < 9; v++) p[v] = v;
      std::shuffle(p, p + 9, rng);
      Hg h = g;
      h.n = 9;
      for (int i = 0; i < h.m; i++) {
        uint32_t mk2 = 0;
        for (uint32_t x = g.e[i]; x; x &= x - 1) mk2 |= 1u << p[__builtin_ctz(x)];
        h.e[i] = mk2;
      }
      Hg g9 = g;
      g9.n = 9;
      if (!(canon_form(h) == canon_form(g9))) bad++;
    }
    (void)a;
  }
  bad += canon_form(f7) == canon_form(f7m);
  printf("selftest: %d failures\n", bad);
  return bad != 0;
}

// relabel test on real data: canon(random permutation of g) == canon(g)
static long relabel_check(const std::vector<Hg> &v, int samples) {
  std::mt19937 rng(11);
  long bad = 0;
  for (int s = 0; s < samples && !v.empty(); s++) {
    const Hg &g = v[rng() % v.size()];
    int p[MAXV];
    for (int i = 0; i < g.n; i++) p[i] = i;
    std::shuffle(p, p + g.n, rng);
    Hg h = g;
    for (int i = 0; i < g.m; i++) {
      uint32_t mk = 0;
      for (uint32_t x = g.e[i]; x; x &= x - 1) mk |= 1u << p[__builtin_ctz(x)];
      h.e[i] = mk;
    }
    std::shuffle(h.e, h.e + h.m, rng);
    if (!(canon_form(h) == canon_form(g))) bad++;
  }
  return bad;
}

int main(int argc, char **argv) {
  if (argc >= 2 && !strcmp(argv[1], "selftest")) return selftest();
  if (argc >= 6 && !strcmp(argv[1], "canon")) {
    auto in = read_input(argv[2], atoi(argv[3]));
    int TH = atoi(argv[5]);
    std::vector<std::vector<Form>> parts(TH);
    std::atomic<size_t> next{0};
    std::vector<std::thread> ths;
    for (int t = 0; t < TH; t++)
      ths.emplace_back([&, t] {
        for (size_t i; (i = next.fetch_add(1)) < in.size();) parts[t].push_back(canon_form(in[i]));
      });
    for (auto &t : ths) t.join();
    std::vector<Form> all;
    merge_unique(parts, all);
    std::map<std::pair<int, int>, long> by;
    write_forms(argv[4], all, by);
    long rb = relabel_check(in, 2000);
    printf("canon %s: %zu inputs, %zu classes, relabel-mismatch %ld, max-leaves %ld |", argv[2], in.size(),
           all.size(), rb, g_max_leaves.load());
    print_by(by);
    return all.size() == in.size() && rb == 0 ? 0 : 5;
  }
  if (argc >= 11 && !strcmp(argv[1], "step")) {
    int N = atoi(argv[2]), MMIN = atoi(argv[3]), MMAX = atoi(argv[4]), TAU = atoi(argv[5]), DCAP = atoi(argv[6]);
    auto in = read_input(argv[7], atoi(argv[8]));
    int TH = atoi(argv[10]);
    long audit_every = argc > 11 ? atol(argv[11]) : 997;
    if (DCAP > 15 || MMAX > Form::CAP) { fprintf(stderr, "cap too large\n"); return 2; }
    windows(N, MMIN, MMAX, DCAP);
    int k = getenv("K") ? atoi(getenv("K")) : in.empty() ? 1 : in[0].n + 1;  // K= for an empty parent level
    for (auto &g : in)
      if (g.n + 1 != k) { fprintf(stderr, "mixed levels\n"); return 4; }
    printf("window k=%d: m in {", k);
    for (int m = 0; m < 64; m++)
      if (W[k][m]) printf(" %d", m);
    printf(" }\n");
    std::vector<Step> S(TH);
    std::atomic<size_t> next{0};
    std::vector<std::thread> ths;
    for (int t = 0; t < TH; t++)
      ths.emplace_back([&, t] {
        Step &s = S[t];
        s.N = N, s.TAU = TAU, s.DCAP = DCAP, s.k = k, s.tl = TAU - (N - k), s.audit_every = audit_every;
        for (size_t i; (i = next.fetch_add(1)) < in.size();) {
          s.parent(in[i]);
          if (t == 0 && i % 100000 == 0 && i) fprintf(stderr, "  %zu/%zu parents\n", i, in.size());
        }
      });
    for (auto &t : ths) t.join();
    Stats tot;
    std::vector<std::vector<Form>> parts;
    for (auto &s : S) {
      tot.parents += s.st.parents, tot.leaves += s.st.leaves, tot.tau_pass += s.st.tau_pass;
      tot.kept += s.st.kept, tot.audit += s.st.audit, tot.audit_bad += s.st.audit_bad;
      tot.recheck_bad += s.st.recheck_bad, tot.assert_bad += s.st.assert_bad;
      parts.push_back(std::move(s.out));
    }
    std::vector<Form> all;
    merge_unique(parts, all);
    std::map<std::pair<int, int>, long> by;
    write_forms(argv[9], all, by);
    printf("step k=%d: %zu classes | parents %ld leaves %ld tau-pass %ld kept %ld | lemma-audit %ld bad %ld | "
           "recheck-bad %ld assert-bad %ld | max-leaves %ld |",
           k, all.size(), tot.parents, tot.leaves, tot.tau_pass, tot.kept, tot.audit, tot.audit_bad,
           tot.recheck_bad, tot.assert_bad, g_max_leaves.load());
    print_by(by);
    return tot.audit_bad || tot.recheck_bad || tot.assert_bad ? 6 : 0;
  }
  fprintf(stderr, "usage: see header\n");
  return 1;
}
