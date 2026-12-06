# Builds of the two n = 25 runs (paper, Theorem 3; `results/n25/`)

Copied verbatim from the working repository (`research/chain757/` of discovery-lab) at the commits
named in the file names, so that a reader can check that the two n = 25 runs share the extension step.
`code/maxchain.cpp` / `code/chain.cpp` at the top level are the later versions (n = 29, n = 27).

| run | levels | build (commit, date) | evidence |
|---|---|---|---|
| 1 | 1–21 | `b4679d2` (21 Oct 2026; round-robin split, no NP) | `n25.log` |
| 1 | 22–25, resumed from level 21 | `53baa39` or `5ad108c` (4 Dec 2026; the log does not say which wrote which level) | `n25b.log` ("resume from level 21") |
| 2 | 1–25 | `1f61ada` (4 Dec 2026; adds the worker exit-status and missing-shard aborts) | `r25.log`, `r25.sha` |

sha256:

```
a1c0f65b5da749a3ee7ba06c57758d145165b026a62be68284c16c95b5a7b3f1  maxchain-b4679d2.cpp
a19505ea2e90f71f4f3b08c113d6802977a69461dfe016eb2cafa5b71f7df6b3  maxchain-53baa39.cpp
b09646d96764244712ae80375d8f72603d8a29828a9eff9f6d2d843aa2aeb190  maxchain-5ad108c.cpp
6d8e3705568ca16972b1a326cc72282ec49569a6d80366f38b4997070cea6599  maxchain-1f61ada.cpp
0eda57fea6127bfc30644b0ded145b5866f5067c08436a4cd7be18023731486b  chain-b4679d2.cpp
b3f4c4fce34953d97876d06403a19fa62bd3cb0eb59e7b19da605a493d4318e9  chain-53baa39.cpp (= chain-5ad108c.cpp)
dee2a0960c5f19d403ef0a377af40151fdb4e021554fe0a6bb73212a1dcb8a4b  chain-1f61ada.cpp (= code/chain.cpp at HEAD)
```

What differs (checked 6 Dec 2026 with `diff`):

- The extension step (`build_windows`, `pick`, `extend_max` in maxchain, comments stripped) is identical in
  all four builds except one line added in `53baa39`: the NP split of a parent's first pair
  (`if (c == 0 && g_np > 1 && i % g_np != g_part) continue;`), which partitions the children among tasks and
  does not change their union. `code/maxchain.cpp` at `747b0db` (the n = 25 release) adds a dedup inside
  `pick` (sort + unique), which does not change the set either.
- `main` differs: task scheduling, k-way merge of sorted shards (`5ad108c`), `START_K` resume, and in
  `1f61ada` the abort on a failed worker or a missing shard.
- `chain.cpp` (filters, canonical form, `read_level`) differs only in `write_level`: an abort on a missing
  output directory (`53baa39`) and checked `fwrite`/`fclose` (`1f61ada`).
