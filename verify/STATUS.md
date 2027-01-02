# 模版測試狀態

產生於 2026-09-16，最後更新 2026-12-31（數量見「總計」，變更紀錄見文末）。
資料來源：`content.tex`、`MAP.tsv`、`RESULT.md`、`stress/`。怎麼跑見 `verify/README.md`。

> **2026-09-16 修正**：`run.py` 原本用 `checker <in> <jury> <ours>` 呼叫官方 checker，
> 但 testlib 的順序是 `<in> <ours> <jury>`。對於只驗證選手輸出（不比對標準答案）的
> special judge，這等於每次都在驗證標準答案，**必然 AC**。修正後全部重跑：
> 只有 `sqrt_of_formal_power_series` 真的翻成 WA（見下），其餘 47 列維持 AC。

| 欄位 | 意思 |
|---|---|
| **用途** | 什麼情況該拿這份模版（一句話） |
| **Library Checker** | `run.py` 實測：跑完該題全部測資，用官方 checker 判定 |
| **本地對拍** | 沒有 LC 對應題、或 LC 測不到的介面，改用暴力窮舉／參考實作對拍 |
| **單檔編譯** | `g++ -std=c++20 -fsyntax-only`，只給六行 macro 契約（幾何章另給章節 prelude）。「需要外部 X」不是缺陷，是這份模版照設計由使用者或前面的模版提供 X |
| **書上標註** | `content.tex` 裡 `% test by` 的原始註記 |


## Basic

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `1_Basic/Readchar.cpp` | 輸入量極大（> 1e6 個數）時的快讀 | — 無對應題 | 400 萬 byte、跨 2^16 buffer 邊界 | ✅ | — |
| `1_Basic/BlackMagic.cpp` | pb_ds：可合併 heap、order statistics tree、rope | — 無對應題 | — | ✅ | — |
| `1_Basic/Pragma.cpp` | 卡常時開 O3 / avx2 | — 無對應題 | — | 片段，非獨立編譯單元 | — |
| `1_Basic/SanitizeFixer.cpp` | 本機 ASan 卡在 DEADLYSIGNAL 時關 ASLR 重跑 | — 無對應題 | — | ✅ | — |
| `1_Basic/SIMD.cpp` | 陣列暴力卡常：手寫向量化（vector extension / AVX2） | — 無對應題 | 2 萬組隨機陣列與區間（各種對齊與尾端）vs 純量迴圈；註解列出的 intrinsic 都實際呼叫，並在已知輸入上驗證註解寫的語意（set 順序、半邊內位移、alignr、前綴技巧等）；cnt_lt 約 3.5 倍快（-O2） | ✅ | 2026-11-17 加入（GCC vector extension + AVX2 intrinsic 速查） |

## Graph

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `2_Graph/EBCC.cpp` | 橋、邊雙連通分量、縮成橋樹 | `graph/two_edge_connected_components` **AC** 21 筆 · 0.116s/5s (2%) | 20 000 組多重圖（含重邊、自環）vs 刪邊暴力 | 需要外部 `adj` | test by caido, Lib-Checker Two-Edge-Connected Components |
| `2_Graph/VBCC.cpp` | 割點、點雙連通分量、圓方樹 | `graph/biconnected_components` **AC** 22 筆 · 0.518s/5s (10%) | 20 000 組多重圖（含重邊、自環）vs kactl `bicomps`；直接呼叫 `tarjan` == `work()` | 需要外部 `adj` | test by caido, Lib-Checker Biconnected Components |
| `2_Graph/SCC.cpp` | 強連通分量、縮點成 DAG（編號為反向拓撲序） | `graph/scc` **AC** 12 筆 · 0.316s/5s (6%)<br>`other/two_sat` **AC** 18 筆 · 0.317s/5s (6%) | 30 000 組隨機有向圖 vs 可達性閉包（含反向拓撲序編號、scc_adj） | 需要外部 `adj` | test by caido, Lib-Checker Strongly Connected Components |
| `2_Graph/2SAT.cpp` | 布林限制的可滿足性與一組解 | `other/two_sat` **AC** 18 筆 · 0.317s/5s (6%) | 20 000 組 n ≤ 10 vs 2^n 窮舉（either / set_value / at_most_one，14 101 組可滿足），並驗 `ans` | 需要外部 `adj` | needs SCC; test by Lib-Checker Two SAT, local brute force (either/set_value/at_most_one) |
| `2_Graph/EulerTrail.cpp` | 有向／無向圖的歐拉路徑、歐拉迴路 | `graph/eulerian_trail_directed` **AC** 27 筆 · 0.114s/5s (2%)<br>`graph/eulerian_trail_undirected` **AC** 27 筆 · 0.115s/5s (2%) | — | ✅ | 2026-11-17 加入（迭代版 Hierholzer；度數檢查與起點由呼叫端負責） |
| `2_Graph/MinimumMeanCycle.cpp` | 平均權重最小的環（Karp，O(nm)） | — 無對應題 | 20 200 組：n≤8 vs 枚舉簡單環，n ≤ 300、\|w\| ≤ 1e9 vs 恰 q 邊閉走最小值；一半含負權（**修 bug**：Karp 少算 k=n−1） | ✅ | test by local brute force (old version: TIOJ 1934) |
| `2_Graph/VirtualTree.cpp` | 多組關鍵點查詢，把樹壓成 O(k) 點再做 DP | — 無對應題 | 150 000 筆查詢 n≤40 vs 暴力（含重複 key、邊的順序與根） | ✅ | test by local brute force (old stack version: luogu P2495) |
| `2_Graph/MaximumClique.cpp` | 最大團／最大獨立集，n ≲ 100 | `graph/maximum_independent_set` **AC** 16 筆 · 0.004s/5s (0%) | 6 000 組 n≤60，答案 + `sol[]` 驗證 | 需要外部 `N` | driver 對補圖找最大團；舊版 test by TIOJ 1978, CF 101221 I (World Finals' problem) |
| `2_Graph/MinimumSteinerTree.cpp` | 連通 k ≲ 10 個指定點的最小權樹 | `graph/minimum_steiner_tree` **AC** 24 筆 · 0.114s/5s (2%) | 16 000 組多重圖 n ≤ 8、T ≤ 5 vs 枚舉點集 + Prim（8 047 組有 `vcst`、5 411 組 W=1e9、3 486 組不連通），並驗 `ans` 是連通所有 terminal 的樹 | 需要外部 `N`、`T`、`INF` | test by luogu P6192, Lib-Checker Minimum Steiner Tree, local brute force |
| `2_Graph/DominatorTree.cpp` | 有向圖中「從根出發必經的點」 | `graph/dominatortree` **AC** 13 筆 · 0.114s/5s (2%) | 60 000 張圖 n ≤ 9 vs 窮舉（刪點看可達性；含重邊、自環、走不到的點） | 需要全域 `adj` | 2026-12-31 改成 Milmon 的寫法（42 → 35 行；名字照舊，`pa`/`semi`/`best` 改以點編號索引，`find` 只壓縮已處理的祖先）；test by CF 100513 L（舊版）, Lib-Checker Dominator Tree |
| `2_Graph/MinimumArborescenceFast.cpp` | 有向圖最小樹形圖（O(m log n)） | `graph/directedmst` **AC** 12 筆 · 0.065s/5s (1%) | 3 萬張 n ≤ 6 隨機多重圖 vs 暴力（16 933 張無解、5 117 張 n = 1）+ 2 萬張 n ≤ 40 多重圖 vs O(nm) Chu–Liu/Edmonds：有解 iff 回傳 n − 1 條邊，且是以 root 為根的樹、權重最小；6 個植入錯誤都抓得到 | 需要外部 `DSU`（`Union(x, y)` 要讓 x 當根） | test by luogu P4716, Lib-Checker Directed MST |
| `2_Graph/ManhattanMST.cpp` | 平面點以曼哈頓距離的 MST（O(n log n)） | `geo/manhattanmst` **AC** 16 筆 · 0.314s/5s (6%) | 20 000 組 n ≤ 200（座標到 ±1e9、大量重點）+ Kruskal vs O(n²) Prim；每條邊權正確、至多 4n 條 | ✅ | 2026-11-17 加入（kactl 演算法；取代 `9_Else` 裡沒收錄、不能編譯的舊版） |
| `2_Graph/BipolarOrientation.cpp` | st-numbering：把點排序使每點前後都有鄰居 | — 無對應題 | 20 萬張隨機多重圖 n ≤ 60，其中 93 582 張加 (s, t) 後點雙連通：結果是排列、s 第一 t 最後、其他點前後都有鄰居 | ✅ | 2026-11-17 加入（ckiseki 的 linked-list st-numbering）, test by CF1916F |
| `2_Graph/Vizing.cpp` | 一般圖邊著色，用 ≤ Δ+1 色 | — 無對應題（二分圖改由 BipartiteEdgeColoring 測 LC） | 2 萬組一般圖 + 2 萬組二分圖 n ≤ 104，合法著色且 ≤ Δ+1 色 | ✅ | CF 101933 G、local brute force；2026-12-07 拿掉 `bip` |
| `2_Graph/VizingBipartite.cpp`（不在書中，備用） | Vizing 加二分模式（≤ Δ 色），空間不夠時一份抵兩份 | `graph/bipartite_edge_coloring#vizing` **AC** 26 筆 · 0.265s/10s (3%) | 2 萬組一般圖、2 萬組二分圖、2 萬組二分多重圖（`L` 給左側大小），合法著色、一般 ≤ Δ+1 色、二分 ≤ Δ 色 | ✅ | 2026-12-07：Vizing 加上打包後的二分模式，空間不夠時用它取代 Vizing + BipartiteEdgeColoring |
| `2_Graph/BipartiteEdgeColoring.cpp` | 二分（多重）圖邊著色，恰用 Δ 色 | `graph/bipartite_edge_coloring#dedicated` **AC** 26 筆 · 0.064s/10s (1%)（含 Vizing `bip` 過不了的 `worst` 三筆） | 20 萬組二分多重圖 L, R ≤ 7（16 萬組有重邊）：合法著色且顏色 < Δ；5 個變異都抓得到；另測 m = 1e5 的長路徑輸入（從中間往兩端長的路徑／環、DFS/BFS 序的樹、接起來的路徑、m²/8 的攻擊順序）都 ≤ 0.06s | ✅ | 2026-12-07 加入 |
| `2_Graph/PlanarFiveColoring.cpp` | 平面圖點著色，用 ≤ 5 色 | — 無對應題 | n ≤ 6 的所有圖 + 20 萬張 n ≤ 9 稠密圖（有回傳就要合法，n ≤ 6 只有 K6 卡住）；4 000 張三角剖分類 + 6 000 張隨機點直線平面圖（含度數 ≥ 12 的中心點、隨機刪邊、打亂編號），不可卡住且合法；另用 `.pre.sh` 產生插入檢查的版本，驗證佇列不變量（`deg` 正確、可刪的點都在佇列中）58 萬次。6 個植入錯誤都抓得到 | ✅ | 2026-12-05 加入, test by QOJ 23650 Homework Of Xenia（2025 ICPC Moscow Regional；隊友提交 3601720 AC）, local brute force (random planar graphs) |
| `2_Graph/ChromaticNumber.cpp` | 最少顏色點著色／最小團覆蓋，n ≲ 20 | `graph/chromatic_number` **AC** 28 筆 · 0.008s/10s (0%) | 3 000 組 n≤14 vs 子集 DP | 需要外部 `N`（`n ≤ N`） | 舊版 Minimum Clique Cover test by TIOJ 1472 |
| `2_Graph/NumberofMaximalClique.cpp` | 枚舉或計數極大團（Bron–Kerbosch） | — 無對應題 | 4 000 組 n≤15 精確 + Moon–Moser n≤45 精確 | 需要外部 `N`（`N % 64 == 0` 最快）；要 popcnt | test by local brute force (old version: POJ 2989) |
| `2_Graph/C3C4.cpp` | 枚舉三角形、數四元環（O(m√m)） | `graph/enumerate_triangles` **AC** 17 筆 · 0.164s/5s (3%) | 30 000 張隨機圖 vs 暴力（247 994 個三角形各回報恰一次、973 727 個四環）+ 星狀圖加團 n=2·10⁵ 的複雜度檢查 | 需要外部 `N`；先呼叫 `build(n)` | 2026-09-30 加入；`C3(n, f)` 對每個三角形呼叫 `f(a, b, c)`，`C4(n)` 回傳四環數 |

## Data Structure

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `3_Data_Structure/MinHeap.cpp` | 可合併 heap（左偏樹，含整堆加值） | `graph/directedmst` **AC** 12 筆 · 0.122s/5s (2%) | leftist tree：3 000 組共 42.7 萬次 push/pop/join/add_lazy vs `multiset`，並檢查左偏性質 | ✅ | 已從 content.tex 註解掉：唯一用途 Minimum Arborescence 改用內建 leftist heap（2026-12-06） |
| `3_Data_Structure/BITKth.cpp` | 值域 BIT 上找第 k 小（O(log n)） | `data_structure/ordered_set` **AC** 37 筆 · 0.268s/10s (3%) | — | 需要外部 `N` | test by CSES 1076, Lib-Checker Ordered Set |
| `3_Data_Structure/IntervalContainer.cpp`（不在書中） | 維護不相交區間集合（加入時合併、刪除時切開） | — 無對應題 | — | ✅ | test by kactl stress test |
| `3_Data_Structure/HeavyLightDecomposition.cpp`（不在書中） | 樹上路徑／子樹查詢與修改 | `tree/vertex_add_path_sum` **AC** 19 筆 · 0.468s/5s (9%) | — | 需要外部 `N` | test by CSES Path Queries II, Lib-Checker Vertex Add Path Sum |
| `3_Data_Structure/CentroidDecomposition.cpp` | 樹上距離類查詢（點分治、動態點分治） | `tree/frequency_table_of_tree_distance` 無法驅動 | 3 000 棵樹重用同一物件，28 萬次操作（**修 bug**：多測資沒清） | 需要外部 `N` | test by TIOJ 1171 |
| `3_Data_Structure/Treap.cpp` | 序列區間操作（split/merge，懶標記自己填進 `down()`）、名次樹 | `data_structure/ordered_set#treap` **AC** 37 筆 · 0.766s/10s (8%) | 3 000 組隨機操作（共 45 萬次 insert/erase/Rank/kth/interval）vs 排序 vector；`interval` 用 pre.sh 把 `// operate` 換成檢查區間內容，舊的 `split2(b, b, c, r)` 會被抓到 | ✅ | test by Lib-Checker Ordered Set；2026-11-22 `rand()` → `mt19937` |
| `3_Data_Structure/LiChaoST.cpp`（不在書中） | 加直線、查某個整數 x 的最大值 | `data_structure/line_add_get_min#lichao` 無法驅動 | 3 000 組共 976 772 次查詢 vs 窮舉 | 需要外部 `INF` | test by Library Checker Line Add Get Min |
| `3_Data_Structure/LinkCutTree.cpp` | 動態樹：link／cut 加路徑查詢 | `tree/dynamic_tree_vertex_add_path_sum` **AC** 15 筆 · 0.33s/5s (7%)（指標版 0.56s） | 3 000 個森林 n ≤ 40、88 萬次操作 vs 暴力：link / cut（含 10 萬次切非邊，須為 no-op）/ change / query / conn，chroot 後的 lca 與 get_root（**修 bug**：舊版 `cut` 判斷 `size != 5`，幾乎不切；切相連但不相鄰的點會切錯邊；切完沒 `pull`） | 需要外部 `N` | 2026-11-17 改成陣列版 `struct LCT`（1-base，0 是 nil） |
| `3_Data_Structure/IncrementalMST.cpp` | 邊一條條加入時維護最小生成森林 | `graph/incremental_minimum_spanning_forest` **AC** 17 筆 · 0.815s/10s (8%)（driver 傳 w − 1 使費用 < INF，自環由 driver 處理） | 30 000 組 n≤8（費用含大量相同）每次 `add_edge` 回傳值、每次 `query` vs 精確 minimax 矩陣，且每加一邊比對 Kruskal 總和；40 組 n≤120 全點對查詢；共 61 萬次 `add_edge`、63 萬次 `query`；3 個 n = 2^16 的慢速輸入（錯誤的 access 迴圈需 3～8 秒）限 2 秒；7 個變異抓到 4 個（其餘 3 個等價） | ✅ | 2026-12-07 加入：bicsi 的 BottleneckTree（CF blog 158509，O(log n) 均攤有證明） |
| `3_Data_Structure/KDTree.cpp` | 平面上離查詢點最近的另一點（距離 0 不算） | — 無對應題 | 3 000 組 n≤2000，座標 ±1e9（**修 bug**：初值 `LLONG_MAX`） | 需要外部 `maxn` | — |
| `3_Data_Structure/StaticTopTree.cpp` | 形狀固定的樹，單點修改後查整棵樹的樹 DP（O(log n)） | `tree/point_set_tree_path_composite_sum_fixed_root` **AC** 26 筆 · 0.465s/10s (5%) | 3 000 棵樹 n ≤ 5000（隨機、路徑、星、毛毛蟲）、55 萬次單點更新後 vs 暴力重算；高度 ≤ 6 log n + 6（實測最大 34） | 需要外部 `Path`、`Point` 與五個 DP 函式；`query_subtree`、`query_reroot` 另有 4 000 棵樹 n ≤ 400 各約 31 萬次 vs 暴力（含單點更新） | 2026-11-17 加入（ABC351G 解說的建法） |

## Flow/Matching

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `4_Flow_Matching/BipartiteMatching.cpp` | 二分圖最大匹配（O(m√n)）、最小點覆蓋、最大獨立集 | `graph/bipartitematching` **AC** 44 筆 · 0.516s/5s (10%) | 30 000 組 L, R ≤ 6（含重邊）：`matching()` vs bitmask DP；`cover()` vs 2^(L+R) 窮舉 | 需要外部 `N` | test by Lib-Checker Matching on Bipartite Graph; cover() by local brute force；2026-12-07 `cover()` 改用最後一次 `bfs()` 的 `dis` |
| `4_Flow_Matching/KuhnMunkres.cpp` | 二分圖最大／最小權匹配（指派問題，O(n²m)） | `graph/assignment` **AC** 14 筆 · 0.165s/5s (3%) | 20 000 組 n ≤ m ≤ 7 vs 窮舉（12 545 組矩形 n < m、6 666 組 perfect 模式含負權） | 需要外部 `N` | test by CF 101239 C (World Finals' problem), Lib-Checker Assignment Problem |
| `4_Flow_Matching/MincostMaxflow.cpp` | 最小費用最大流（可有負費用邊） | `graph/assignment#mcmf` **AC** 14 筆 · 1.417s/5s (28%) | 4 000 組 n ≤ 8、m ≤ 20 vs SPFA 最短路增廣（1 545 組負權、走 setpi；同一物件重複 `init`）（**修 bug**：`par[s]` 沒重設，重用物件會沿舊邊回溯）；負環：Flow Models 的「先把負邊流滿」歸約，20 000 組 vs 窮舉所有整數流（任意流量 / 最大流兩種） | 需要外部 `N` | test by Lib-Checker Assignment Problem, local stress vs SPFA reference |
| `4_Flow_Matching/MaximumSimpleGraphMatching.cpp` | 一般圖最大匹配（O(n³ + nm)） | `graph/general_matching` **AC** 12 筆 · 0.008s/5s (0%) | 30 000 組多重圖 n ≤ 14 vs 位元 DP，並驗 `match` 是對稱、走真實邊、大小正確的匹配；n = 500 稠密圖與「長路徑掛三角形」各 < 0.04s（ASan）；4 個變異都抓得到 | ✅ | 2026-12-31 改成 Milmon 的寫法（52 → 36 行，無 LCA／DSU；介面不變）；test by Library Checker Matching on General Graph |
| `4_Flow_Matching/MaximumSimpleGraphMatchingDSU.cpp`（不在書中，備用） | 一般圖最大匹配（O(nm α(n))），大的稀疏圖用 | `graph/general_matching#dsu` **AC** 12 筆 · 0.008s/5s (0%) | 同書中版本的對拍（30 000 組 n ≤ 14 vs 位元 DP）；4 個植入錯誤都抓得到（另 3 個變異等價） | ✅ | 2027-01-01 加入：書中版本加上 blossom 標籤的 DSU（42 行）；test by Library Checker Matching on General Graph |
| `4_Flow_Matching/MaximumWeightMatching.cpp` | 一般圖最大權匹配（O(n³)） | `graph/general_weighted_matching` **AC** 24 筆 · 0.315s/5s (6%) | 30 000 組 n ≤ 12 vs 位元 DP（權重 1–3 多平手、1–1000） | ✅ | 2026-12-31 改成 baluteshih gist 的寫法（144 → 93 行；名字沿用 `WeightGraph`/`edge`/`lab`/`match`/`g`/`st`/`flo`/`set_st`/`set_match`/`E`/`slk`；重邊取最大權）；test by Library Checker General Weighted Matching |
| `4_Flow_Matching/SWMincut.cpp` | 無向圖全域最小割（O(n³)） | — 無對應題 | 30 000 組 n≤11 vs 2^n 枚舉 | ✅ | — |
| `4_Flow_Matching/BoundedFlow.cpp` | Dinic 最大流；有上下界的可行流／最大流／最小流 | — 無對應題 | 30 000 組 vs 枚舉整數流（可行/最大/最小，流量可為負）（`init` 補清匯點只是清理，不影響答案） | 需要外部 `N`、`INF` | Maximum boundedflow test by LOJ 116; Minimum boundedflow test by LOJ 117; Dinic test by NTUJ 184; local brute force (flows of either sign)；2026-11-25 縮短（80 → 67 行，行為與速度不變） |
| `4_Flow_Matching/GomoryHuTree.cpp` | 無向圖所有點對的最小割（n − 1 次最大流） | — 無對應題 | 6 000 組 n≤8，全點對 min cut（**修越界**）；拿掉流量重設的變異會被抓到 | 需要 BoundedFlow | test by LOJ 2042；2026-12-07 改用 BoundedFlow |
| `4_Flow_Matching/MinCostCirculation.cpp` | 最小費用循環流（可有負環） | `graph/min_cost_b_flow` 無法驅動 | 23 000 組（含負環）vs 枚舉 / cycle-cancelling | 需要外部 `N` | test by uoj 487 |

## String

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `5_String/KMP.cpp` | 字串比對、border／週期 | — 無對應題 | 200 000 組 σ≤3，`match` 與 `kmp` 的 border 陣列 vs 窮舉，string 與 `vector<int>` 都測（空 pattern 不可） | ✅ | — |
| `5_String/ZValue.cpp` | 每個後綴和整串的 LCP | `string/zalgorithm` **AC** 29 筆 · 0.034s/5s (1%) | — | ✅ | test by Lib-Checker Z Algorithm |
| `5_String/RollingHash.cpp` | O(1) 比較兩個子字串是否相等 | — 無對應題 | 400 個字串（σ ≤ 3）的所有等長子字串對（220 萬對）：雜湊相等 ⇔ 子字串相等；`string` 與 `vector<int>` 一致 | ✅ | 2026-11-17 加入（mod 2^61−1、隨機底數） |
| `5_String/Manacher.cpp` | 每個中心的最長回文半徑 | `string/enumerate_palindromes` **AC** 24 筆 · 0.074s/5s (1%) | 20 000 組 n≤200 vs 暴力（字母含填充用的 `%`） | ✅ | test by Lib-Checker Enumerate Palindromes, local brute force |
| `5_String/SADoubling.cpp` | 後綴陣列（倍增，短、好抄） | `string/suffixarray#doubling` **AC** 50 筆 · 0.216s/5s (4%) | σ≤3 窮舉 + 隨機 n≤3000（含週期串、字元 1～127），共 30 252 組 vs 暴力排序 | ✅ | 2026-12-07 放回書中：`SA_LCP_becaido` 的 `suffix_array()`（LCP 已在 LCP Array） |
| `5_String/SAIS.cpp` | 後綴陣列（SA-IS，O(n)，最快；可不加 sentinel） | `string/suffixarray#sais` **AC** 50 筆 · 0.067s/5s (1%) | σ≤3 窮舉 + 隨機 n≤3000，共 30 252 組，加 sentinel 與不加各驗一次；3 個變異都抓得到 | ✅ | 2026-12-31 改成 Milmon 的寫法（49 → 32 行；型別存在字元最低位；名字盡量照舊，`id`/`pos` 意義改變）；速度與舊版相同 |
| `5_String/LCPArray.cpp` | 由 SA 求相鄰後綴的 LCP（Kasai） | `string/number_of_substrings#lcp` **AC** 24 筆 · 0.065s/5s (1%) | 30 000 組 n≤2000（含週期串）vs 直接比相鄰後綴 | ✅ | SA 由 SAIS 產生；2026-11-17 從 SA_LCP_becaido 拆出（倍增 SA 刪掉） |
| `5_String/AhoCorasickAutomaton.cpp` | 多模式字串比對、AC 自動機上 DP | `string/aho_corasick` **AC** 72 筆 · 0.369s/5s (7%) | `fail[]` vs 最長後綴節點、沿 `to[]` 累加 `cnt[]` vs 樸素出現次數、`count()` vs 每個節點字串的樸素出現次數，100 000 組（含 `reset()` 重用） | 需要外部 `N`、`C`；字元以 `'a'` 為基底；根是 0 | std_abs 原檔 + macro 契約（2026-09-30 取代舊版，檔名改正為 Automaton）；`cnt[]` 在 `build()` 後是「以該節點結尾的 pattern 數」；另加 `count(s)` 回傳每個節點字串在 `s` 裡的出現次數（取代舊版的 `ord[]`/`solve()`） |
| `5_String/MinimumRotation.cpp` | 字典序最小的循環位移 | — 無對應題 | 79 523 組（σ=3 n≤9 窮舉 + 週期串） | ✅ | test by CSES Minimal Rotation |
| `5_String/LyndonFactorization.cpp` | Lyndon 分解（Duval，O(n)） | `string/lyndon_factorization` **AC** 23 筆 · 0.032s/5s (1%) | 79 524 組（σ=3 n≤9 窮舉 + 週期串），依定義檢查：接起來是 s、每段嚴格小於自己的真後綴、各段不遞增 | ✅ | std_abs 原檔 + macro 契約（Duval，2026-09-30 加入） |
| `5_String/DeBruijnSequence.cpp` | 包含每個長 n 字恰一次的循環序列 | — 無對應題 | 423 組 (c,n,k)，每個長 n 字只出現一次，k = cⁿ 時前 cⁿ 個是循環序列；含 n = 3000、k ≤ 5；6 個變異抓到 5 個（剩下的等價） | ✅ | test by CF 102001 C；2026-12-06 改成回傳 `vector` |
| `5_String/ExSAM.cpp` | （多字串）後綴自動機：不同子串、出現次數 | `string/number_of_substrings` **AC** 24 筆 · 0.065s/5s (1%) | 20 000 組 1–4 個字串（長度 ≤ 8、字母 1–3 個）vs 暴力：每個不同子串的 `cnt` = 在所有字串的出現次數，沒有空狀態（`len[v] > len[link[v]]`）；另以 trie 依 BFS 序呼叫 `extend`，狀態數與 `cnt` 相同；`lcs(t)` 6 萬次 vs 暴力（t 的所有子串）。`extend` 4 個、`lcs` 3 個植入錯誤都抓得到 | 需要外部 `N`、`C` | test by CF 616 C, Lib-Checker Number of Substrings, local brute force |
| `5_String/PalTree.cpp` | 所有本質不同回文、回文分割 DP | `string/eertree` **AC** 24 筆 · 0.171s/5s (3%) | `process()`：3 000 組最小回文分割 vs O(n³) 暴力（另驗 `cnt`）、3 000 組 CF 906E（driver 直接走 `diff`/`slink`）vs 區間暴力（含套用反轉驗證）、n = 5e5 計時 | ✅ | test by APIO 2014 palindrome, Lib-Checker Eertree；2026-11-25 加 series link 與 `process()` |
| `5_String/MainLorentz.cpp` | 枚舉所有平方串（tandem repeat） | `string/runenumerate` **AC** 24 筆 · 0.164s/5s (3%) | 20 000 組 n≤120（字母 1–4 個、含週期字串）vs 暴力：每個平方串恰回報一次，`N` 取最緊的 n/2 + 1 | 需要外部 `N`（> \|s\| / 2）與 Z-value 的 `Zalgo` | test by Lib-Checker Run Enumerate, local brute force |

## Math

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `6_Math/Exgcd.cpp` | $ax + by = \gcd(a, b)$、模反元素 | — 無對應題 | 204 萬組含負數與 ±1e18；`a >= 0, b > 0` 時 `|x| <= b / g` | ✅ | test by NTUJ 110 (old version), local brute force |
| `6_Math/FloorCeil.cpp` | 負數也正確的整數除法取 floor／ceil | — 無對應題 | 101 萬組含 INT 邊界 | ✅ | — |
| `6_Math/FloorEnumeration.cpp` | 枚舉 ⌊n/i⌋ 的 O(√n) 個區段 | `number_theory/enumerate_quotients` **AC** 26 筆 · 0.121s/5s (2%) | — | 片段，非獨立編譯單元 | test by Lib-Checker Enumerate Quotients |
| `6_Math/ModMin.cpp` | 最小 k 使 ak mod m 落在 [l, r] | `number_theory/min_of_mod_of_linear` **AC** 17 筆 · 0.265s/10s (3%) | 1 734 355 組 vs 暴力（m ≤ 60 窮舉，88 406 組無解） | ✅ | test by Lib-Checker Min of Mod of Linear |
| `6_Math/GaussianGcd.cpp` | 高斯整數 gcd、把質數寫成兩平方和 | `number_theory/gcd_of_gaussian_integers` **AC** 12 筆 · 0.115s/5s (2%)<br>`number_theory/two_square_sum` **AC** 38 筆 · 0.065s/5s (1%) | 小座標 2 000 組：整除兩者且範數等於窮舉的最大公因數；大座標（到 1e18）2 萬組 $a = hx, b = hy$：$h \mid g$；兩平方：$p \equiv 1 \pmod 4$ 質數到 $4 \cdot 10^{18}$ 共 6 000 個，$N(\gcd(p, c+i)) = p$ | ✅ | test by Lib-Checker GCD of Gaussian Integers, Represent A Number As Two Square Sum |
| `6_Math/NimProduct.cpp` | Nim 積（二維以上 Nim 類遊戲的 SG 值） | `number_theory/nim_product_64` **AC** 10 筆 · 0.365s/10s (4%) | Turning Corners 32×32 的 SG 暴力表（Tartan）、2 萬組 64 位元隨機值的體公理（交換、結合、對 xor 分配、a^(2^64−1) = 1） | ✅ | 2026-11-17 加入 |
| `6_Math/Josephus.cpp` | 約瑟夫問題的倖存者（n 到 1e18） | — 無對應題 | n ≤ 300、k ≤ 400 vs 模擬；n ≤ 1e7 vs O(n) 遞迴；n 到 1e18（k ≤ 1000）vs 獨立實作與 k = 2 公式，共 123 300 組 | k > n 時遞迴深 n：n ≈ 3e5 會爆棧 | 2026-11-17 加入 |
| `6_Math/MillerRabin.cpp` | 64 位元質數判定 | `number_theory/factorize` **AC** 31 筆 · 1.167s/10s (12%)<br>`number_theory/primality_test` **AC** 13 筆 · 0.316s/5s (6%) | 經 Pollard_Rho 的對拍（每個因數都要通過 `prime()`） | ✅ | test by NTUJ 1237, Lib-Checker Primality Test |
| `6_Math/LinearEquations.cpp` | 解線性方程組（含通解的基底） | `linear_algebra/system_of_linear_equations` **AC** 27 筆 · 0.265s/5s (5%) | 有理數、modint 各 3 000 組，驗 A·sol = b 且 basis 在核空間（1 239 + 1 322 組無解） | 需要外部 `MAXN` 與域型別 `T` | test by Lib-Checker System of Linear Equations (modint), local brute force (fraction) |
| `6_Math/DeterminantAnyMod.cpp` | 任意模數（非質數）下的行列式 | `linear_algebra/matrix_det_arbitrary_mod` **AC** 20 筆 · 0.165s/5s (3%)<br>`linear_algebra/matrix_det` **AC** 25 筆 · 0.165s/5s (3%) | — | ✅ | 2026-11-17 收進書（原 `Determinant.cpp` 改寫：回傳行列式而非交換次數，m 任意） |
| `6_Math/CharPoly.cpp`（不在書中） | 矩陣特徵多項式（O(n³)） | `linear_algebra/characteristic_polynomial` **AC** 28 筆 · 0.265s/10s (3%) | — | ✅ | 2026-11-17 加入（Hessenberg，O(n³)）；2026-11-21 拿出書（ICPC 少用：$A^k$ 用 BM、$\det(A+xB)$ 用插值） |
| `6_Math/XorBasis.cpp` | 子集最大 xor、第 k 小 xor、區間 xor basis | — 無對應題 | 3 000 組、55 093 個區間查詢 vs 枚舉子集：每個前綴一份 basis 的區間最大 xor（含起始值 x）、整個 span 的第 k 小 | ✅ | 2026-11-17 加入（插入時間戳記版） |
| `6_Math/PollardRho.cpp` | 64 位元整數質因數分解 | `number_theory/factorize` **AC** 31 筆 · 0.069s/10s (1%)（2026-11-17 改 kactl 式批次 gcd，原本 1.167s） | 24 萬組：n ≤ 2·10⁵ 窮舉 vs 試除法、2ᵏ·p、隨機至 10¹⁸、兩個約 10⁹ 質數之積、質數平方與立方、Carmichael 數、連續呼叫累加 | 需要外部 `prime` | test by Lib-Checker Factorize |
| `6_Math/SimplexAlgorithm.cpp` | 線性規劃 | — 無對應題 | 12 000 組 vs 頂點枚舉（最佳/無界/不可行）+ 275 組對偶 + 120 組「等式拆成兩列」（檢查可行、cx = 回傳值 ≥ c·x0） | 需要外部 `MAXN`、`MAXM`、`INF` | 2026-12-31 pivot 後把 |a| < 1e-9 歸零（等式拆兩列時舊版約 6% 答錯）；2026-11-18 改寫（見最後一節） |
| `6_Math/ChineseRemainder.cpp` | 合併同餘式（模數可不互質） | — 無對應題 | 724 575 組含非互質、無解、lcm 到 4e18（大 gcd、單一模數近 4e18）（**修溢位**） | 需要外部 `exgcd` | — |
| `6_Math/FacNoP.cpp` | 模 p^k 的組合數（extended Lucas） | `enumerative_combinatorics/binomial_coefficient` 無法驅動 | 44 960 組 vs 直接計算 | ✅ | test by luogu P4720 |
| `6_Math/QuadraticResidue.cpp` | 質數模數下開根號 | `number_theory/sqrt_mod` **AC** 13 筆 · 0.065s/10s (1%) | 289 050 組（p < 2000 每個 a 窮舉 + 大質數植入解） | ✅ | test by Lib-Checker Sqrt Mod, local brute force |
| `6_Math/PiCount.cpp` | ≤ n 的質數個數（n 到 1e11） | `number_theory/counting_primes` **AC** 31 筆 · 0.033s/5s (1%) | — | ✅ | test by luogu P7884, Lib-Checker Counting Primes |
| `6_Math/DiscreteLog.cpp` | 離散對數 a^x ≡ b（mod m，可不互質） | `number_theory/discrete_logarithm_mod` **AC** 20 筆 · 0.264s/10s (3%) | 585 220 組（m ≤ 120 窮舉 + 植入解到 1e9；443 296 組無解） | ✅ | test by Lib-Checker Discrete Logarithm |
| `6_Math/BerlekampMassey.cpp` | 由前若干項找最短線性遞迴式 | `other/find_linear_recurrence` **AC** 18 筆 · 0.214s/5s (4%) | 經 FastLinearRecursion 的對拍（BM 的結果要能重播整段數列）；與舊版比 200 000 組任意數列（含大量 0）：長度相同、新版都能重播 | ✅ | 照 kactl 改成 `int` + `add`/`sub`/`mul`/`Pow`（2026-11-21）；test by Lib-Checker Find Linear Recurrence |

## Polynomial

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `7_Polynomial/FastFourierTransform.cpp` | 浮點卷積 | `convolution/convolution_mod_1000000007` **AC** 48 筆 · 0.369s/10s (4%) | `conv()`：500 組 vs 樸素卷積，最大誤差 1.5e-8（\|a_i\| ≤ 1e3）、1.1e-5（\|a_i\| ≤ 3e4） | ✅ | test by Lib-Checker Convolution mod 1e9+7 (through FFT Mod) |
| `7_Polynomial/FastFourierTransformMod.cpp` | 任意模數卷積（如 1e9+7） | `convolution/convolution_mod_1000000007` **AC** 48 筆 · 0.369s/10s (4%) | — | 需要外部 `cplx` | test by Lib-Checker Convolution mod 1e9+7 |
| `7_Polynomial/NumberTheoryTransform.cpp` | NTT 友善模數下的卷積 | `convolution/convolution_mod` **AC** 53 筆 · 0.326s/5s (7%)；另經 11 題多項式 LC（exp、pow、inv、log、sqrt、kth term、CompInv 等）全 AC | 經 Polynomial_Operation、FastLinearRecursion 的對拍（乘法 vs 暴力） | 需要外部 `MOD`/`G`/`N` 和 `add`/`sub`/`mul`/`Pow`；可用的 (mod, G, 2^k) 見下面的 NTT Primes 表 | std_abs 原檔 + macro 契約；test by Lib-Checker Convolution |
| `7_Polynomial/FastWalshTransform.cpp` | OR／AND／XOR 卷積、子集卷積 | — 無對應題 | 書上三行 OR/AND/XOR 各留一行產生三份（`.pre.sh`）：各驗封閉式、逆變換、卷積定理；`subset_convolution` 3 000 組 mod 1e9+9 vs 樸素 $O(4^L)$，L = 0..6、值到 MOD − 1；L = 18 抽查 | 需要外部 `MOD`、`add`、`sub`、`mul` | test by luogu P6097, local brute force |
| `7_Polynomial/PolynomialOperation.cpp` | 冪級數 inv／log／exp／pow／sqrt、多項式除法、多點求值 | `polynomial/inv_of_formal_power_series` **AC** 25 筆 · 0.418s/10s (4%)<br>`polynomial/exp_of_formal_power_series` **AC** 26 筆 · 1.619s/10s (16%)<br>`polynomial/log_of_formal_power_series` **AC** 25 筆 · 0.668s/10s (7%)<br>`polynomial/pow_of_formal_power_series` **AC** 37 筆 · 2.227s/10s (22%)<br>`polynomial/sqrt_of_formal_power_series` **AC** 35 筆 · 1.120s/10s (11%)<br>`polynomial/polynomial_taylor_shift` **AC** 38 筆 · 0.268s/5s (5%)<br>`polynomial/shift_of_sampling_points_of_polynomial` **AC** 32 筆 · 0.668s/5s (13%)<br>`polynomial/compositional_inverse_of_formal_power_series` **AC** 23 筆 · 0.215s/10s (2%)<br>`polynomial/compositional_inverse_of_formal_power_series_large` **AC** 28 筆 · 3.674s/10s (37%) | `Divide`（$bq+r=a$）500 組、`Evaluate` vs Horner 300 組、`Interpolate` 來回 300 組、`TaylorShift` vs 直接代入 300 組、`SamplingShift` vs Lagrange 200 組、`power_proj` vs $O(n^2m)$ 樸素 250 組、`PolyPow` vs 連乘 3 000 組（含 $k = 0$、$a_0 = 0$）、`Sqrt` 平方回去 1 073 組、`CompInv` $f(g(x)) = x$ 樸素合成 20 000 組（$n$ = 1..40） | 需要外部 NTT、`QuadraticResidue`；`PolyPow` 要 `Pow(int, ll)`；`TaylorShift`/`SamplingShift` 要 `fac[]`/`ifac[]` | 從 std_abs 改短（2026-11-20） |
| `7_Polynomial/FastLinearRecursion.cpp` | 線性遞迴第 k 項（Bostan–Mori） | `other/kth_term_of_linearly_recurrent_sequence` **AC** 20 筆 · 3.573s/10s (36%) | BM → BostanMori 重播整段前綴，290 組（d = 1..20）共 9 166 項 | 需要外部 `Mul`、`ntt`（`Polynomial_Operation`、`Number_Theory_Transform`） | Bostan–Mori（2026-09-28 取代 std_abs 的 Kitamasa，原本 TLE 19.442s）；`c` 是 **0-based**，BM 的輸出可直接餵入 |
| `7_Polynomial/LagrangeInterpolation.cpp` | 已知 f(0..d) 求 f(x)，如 Σ i^k | — 無對應題 | 500 000 次求值 vs Horner（$d \le 300$；$x$ 含 $0..d$、近 $p$、到 $10^{18}$、負數；平移起點 $y_i = f(a+i)$ 查 $x - a$）、62 031 個 $\sum i^k$ vs 直接累加；$d = 10^6$ 0.013s | 需要外部 `MOD`/`add`/`sub`/`mul`、`ifac[]` 到 $d$ | 2026-11-22 取代 Value Polynomial；test by CF 622F（使用者送出 AC） |
| `7_Polynomial/ValuePoly.cpp`（不在書中） | 以點值表示的多項式做前綴和、求值 | — 無對應題 | 431 189 組 vs 前綴和表 | 需要外部 `mint` | — |

## Geometry

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `8_Geometry/DefaultCode.cpp` | 幾何基本工具（點、內外積、方向、線段交） | — 無對應題 | projection/reflection/linearTransformation 30 萬組 vs complex | 片段，非獨立編譯單元 | — |
| `8_Geometry/PointSegDist.cpp` | 點到線段距離 | — 無對應題 | 400 000 組 vs long double 投影 | ✅ | test by aizu oj CGL_2_D |
| `8_Geometry/Heart.cpp` | 三角形外心、內心、重心、垂心 | `geo/minimum_enclosing_circle` **AC** 25 筆 · 0.033s/5s (1%) | 294 534 個三角形（外心/內心/重心/垂心性質） | ✅ | circenter test by Lib-Checker Minimum Enclosing Circle |
| `8_Geometry/PointInCircle.cpp` | 點是否在三點外接圓內（exact） | — 無對應題 | 686 947 組，exact `__int128` 參考，含 |coord| ≤ 1e9 與恰好共圓（p 須 CCW） | ✅ | — |
| `8_Geometry/ConvexHull.cpp` | 二維凸包 | `geo/static_convex_hull` **AC** 27 筆 · 0.118s/5s (2%) | — | ✅ | test by Zerojudge b398, Lib-Checker Static Convex Hull；2026-11-24 拿出書（版面），Minkowski Sum、minMaxEnclosingRectangle 仍呼叫 `hull()`；2026-12-06 改成回傳 `vector`；2026-12-07 放回書中 |
| `8_Geometry/FarthestPair.cpp` | 最遠點對（旋轉卡尺） | `geo/furthest_pair` **AC** 46 筆 · 0.366s/5s (7%) | 29 975 個凸包（座標到 1e9、含共線）vs O(n²) | 需要外部 `pll` primitives | 2026-11-17 加入（旋轉卡尺）；2026-12-06 起 `hull()` 對同一點回傳 `{p}`，driver 不再先去重 |
| `8_Geometry/PointInConvex.cpp` | 點是否在凸多邊形內（O(log n)） | — 無對應題 | 1 988 萬筆查詢（不可有共線頂點），含 |coord| ≤ 1e9、凸包到 95 786 點 | ✅ | test by CF 104114 B, CF 101242 J (World Finals' problem) |
| `8_Geometry/MinDistOfTwoConvex.cpp`（不在書中） | 兩凸多邊形的最近距離 | — 無對應題 | 40 000 組 vs exact 相交判斷 + long double 點到線段距離（17 927 組相交／相接、22 687 組有一邊是點或線段），含 |coord| ≤ 5e8；6 個變異抓到 5 個（剩下的等價） | 需要外部 `Minkowski`、`PointInConvex`；|coord| ≤ 5e8 | 2026-12-06 修：原本是 `pdd` 版，跟 `pll` 的 Minkowski 不相容，編譯不過 |
| `8_Geometry/PointInPolygon.cpp` | 點在簡單多邊形內／上／外 | — 無對應題 | 131 萬筆查詢，隨機星形簡單多邊形（兩種方向），含 |coord| ≤ 1e9、n 到 1e5，vs exact 繞數與邊上判斷 | 需要外部 `pll` primitives | 2026-11-17 加入（射線法，回傳 1 / 0 / −1） |
| `8_Geometry/TangentPointToHull.cpp` | 外部點到凸包的兩條切線（O(log n)） | — 無對應題 | 537 397 筆查詢，座標到 ±1e9；其中 21.5 萬筆 p 在頂點、8.9 萬筆在邊上（2026-11-17 起可在凸包上） | 需要外部 `cyc_tsearch` | test by CF 104114 B, CF 101242 J (World Finals' problem) |
| `8_Geometry/IntersectionOfLineAndConvex.cpp` | 直線與凸包的交點（O(log n)） | — 無對應題 | 558 997 條線，含過頂點/貼邊 | 需要外部 `cyc_tsearch`；`SZ(C) >= 3` | test by aizu CGL_4_C, probably not enough |
| `8_Geometry/MinMaxEnclosingRectangle.cpp` | 包住點集的最小／最大面積矩形 | — 無對應題 | 3 000 組，其中 856 組凸包是點或線段（**修 bug**：acos NaN 丟掉最大值，改封閉式；2026-12-06 單點越界） | 需要外部 `hull` | test by UVA 819 |
| `8_Geometry/VectorInPoly.cpp` | 從頂點出發的方向是否指向多邊形內部 | — 無對應題 | 1 832 940 組含凹角/180°，其中 904 740 組 |coord| ≤ 1e9 | ✅ | test by qoj 5479 |
| `8_Geometry/PolyUnion.cpp` | 多個簡單多邊形的聯集面積 | — 無對應題 | 20 000 組 vs 精確 slab 分解（含重複多邊形） | ✅ | test by CF 101673 A |
| `8_Geometry/PolarAngleSort.cpp` | 依極角排序 | `geo/sort_points_by_argument` **AC** 21 筆 · 0.117s/5s (2%) | 經 Half_plane_intersection、HPIGeneralLine、rotatingSweepLine、Triangulation_Vonoroi 的對拍（`cmp()`） | ✅ | test by NTUJ 2270, Lib-Checker Sort Points by Argument |
| `8_Geometry/HalfPlaneIntersection.cpp` | 半平面交 | — 無對應題 | 56 016 組 vs exact 有理數暴力（含空/零面積），n 到 1e5 | 需要外部 `cmp`；書中 double 前置只到 |coord| ≈ 3.3e7（1e9 會把近平行線當平行），整數前置到 1e9 | test by qoj 2162 (World Finals' problem) |
| `8_Geometry/HPIGeneralLine.cpp` | 半平面交（整數一般式直線，精確） | — 無對應題 | 56 012 組 vs exact 有理數暴力，格點直線到 1e9、n 到 1e5 | 需要外部 `cmp`；書中 double 前置只到 ≈ 3.3e7；`cov()` 直接比較 `__int128`（2026-11-22 修：原本 `sign(ll)` 會截斷） | — |
| `8_Geometry/RotatingSweepLine.cpp` | 對所有方向依投影排序點（O(n² log n)） | — 無對應題 | 2 173 組一般位置（前提：無三點共線） | 需要外部 `cmp` | — |
| `8_Geometry/MinimumEnclosingCircle.cpp` | 最小覆蓋圓（期望 O(n)） | `geo/minimum_enclosing_circle` **AC** 25 筆 · 0.033s/5s (1%) | 20 000 組 vs O(n⁴) 暴力（重複點、全部共線、單點、|coord| ≤ 1e9）（**修 bug**：重複點在大座標會 NaN） | 需要外部 `circenter` | test by TIOJ 1093, Lib-Checker Minimum Enclosing Circle |
| `8_Geometry/IntersectionOfTwoCircles.cpp` | 兩圓交點 | — 無對應題 | 398 738 組含精確相切（同圓回傳 NaN） | ✅ | test by TIOJ 1503；2026-11-25 函式 `CCinter` 改名 `circleInter` |
| `8_Geometry/IntersectionOfPolygonAndCircle.cpp` | 多邊形與圓的交集面積 | — 無對應題 | 6 252 組 vs 數值積分（含格點、頂點在圓上、圓心在頂點／邊的直線上、重複頂點、座標 1e6），每組再驗平移、繞 O 旋轉、換起點＋反向、縮放 2^e 不變；3 000 次切割（101 618 塊，含三角形、共線點、重複點、零面積尖刺、節點在 O 或圓上，座標到 1e9、r 小到 1e-6）總和 = πr²；20 000 次直線切圓 vs 精確弓形面積（含 h = r(1 ± 1e-16…1e-3)）；10 個變異抓到 5 個，其餘 2 個等價、3 個只把 u、v 沿邊稍微移動（面積對此只有二階變化） | ✅ | test by HDU 2892；2026-12-06 改 kactl `circlePoly` |
| `8_Geometry/IntersectionOfLineAndCircle.cpp` | 直線與圓的交點 | — 無對應題 | 299 352 組 | ✅ | test by kactl stress-tests |
| `8_Geometry/TangentLineOfTwoCircles.cpp` | 兩圓公切線 | — 無對應題 | 300 000 組 | ✅ | — |
| `8_Geometry/CircleCover.cpp` | 被至少 k 個圓覆蓋的面積 | — 無對應題 | 1 500 組 vs 數值積分（修未定義 `pi`） | 需要外部 `circleInter` | test by TIOJ 1503；2026-11-24 改寫成函式 `circleCover(vector<Cir>)` 回傳 `a[k]`（58 → 36 行） |
| `8_Geometry/3DPoint.cpp` | 三維幾何基本工具 | — 無對應題 | 200 000 組 | ✅ | test by HDU 3662 |
| `8_Geometry/Convexhull3D.cpp` | 三維凸包 | — 無對應題 | 8 693 個凸包：|coord| ≤ 65 000 vs O(n⁴) 暴力，n ≤ 2000 驗結構（**修編譯錯誤**） | 需要外部 `Point`；double、eps 1e-8，|coord| ≤ 6.5e4 才保證精確（1e6 會錯） | 2026-12-31 `flag` 矩陣改成可見邊的 `set`（59 → 53 行，記憶體 O(面數)，快 2–10 倍）；test by HDU 3662, Ptz. Summer 2023 olmrgcsi And His Friends' Contest K；2026-11-24 縮短（66 → 59 行，介面不變） |
| `8_Geometry/DelaunayTriangulationDq.cpp` | Delaunay 三角剖分（O(n log n)） | — 無對應題 | 5 012 組 exact 驗空圓性質，n 到 1e5、近共圓（需外部 `seg_strict_intersect`） | 需要外部 `N`；書中 double 前置只到 |coord| ≈ 3.3e7，整數前置到 1e9 | test by Zerojudge b370, TIOJ 1310 |
| `8_Geometry/TriangulationVonoroi.cpp` | 由 Delaunay 建 Voronoi 圖 | — 無對應題 | 1 902 組 / 239 202 個 cell vs 全部中垂線裁切，n 到 1e5 | 需要外部 `tool`；書中 double 前置只到 |coord| ≈ 3.3e7，整數前置到 1e9 | test by CF 104555 J, NPSC 2018 territory |
| `8_Geometry/MinkowskiSum.cpp` | 兩凸包的 Minkowski 和 | — 無對應題 | 12 000 組 vs 所有和的凸包（其中 5 188 組有一邊的凸包是點或線段，都 assert），含 101 組 |coord| ≤ 1e9、1e5 點；5 個變異都抓到（另 3 個拿掉指標走完的判斷，輸入合法時等價）；舊版在線段輸入會被抓到 | 需要外部 `hull`（嚴格凸、逆時針、p[0] 為最小點）；A、B 非空、|coord| ≤ 1e9 | test by Zerojudge b398；2026-12-06 平行邊同時前進，拿掉最後的 `hull(C)` |
| `8_Geometry/ClosestPair.cpp` | 最近點對 | `geo/closest_pair` **AC** 29 筆 · 0.467s/5s (9%) | — | ✅ | test by Lib-Checker Closest Pair |

## Else

| 模版 | 用途 | Library Checker | 本地對拍 | 單檔編譯 | 書上標註 |
|---|---|---|---|---|---|
| `9_Else/CycTsearch.cpp` | 循環單峰序列的三分搜（凸包切線等的工具） | — 無對應題 | 100 000 組 | ✅ | test by local brute force |
| `9_Else/MosAlgorithmWithModification.cpp` | 離線區間查詢加單點修改（帶修莫隊） | — 無對應題 | 3 000 組 6 萬筆查詢（**原本編不過** + `R = -1`） | 需要外部 `blk` | — |
| `9_Else/MosAlgorithmOnTree.cpp` | 離線樹上路徑查詢（樹上莫隊） | — 無對應題 | 3 000 棵樹 6 萬筆查詢（**原本編不過** + `R = -1`） | 需要外部 `LCA` | — |
| `9_Else/HilbertCurve.cpp` | 莫隊查詢排序（Hilbert 序） | — 無對應題 | n≤2^10 窮舉 + 2^30 隨機 | ✅ | — |
| `9_Else/DynamicConvexTrick.cpp` | 任意順序加直線、查最大值 | `data_structure/line_add_get_min` **AC** 15 筆 · 0.167s/5s (3%) | — | ✅ | test by TIOJ 1921, Lib-Checker Line Add Get Min |
| `9_Else/AllLCS.cpp` | t 的每個子字串與 s 的每個前綴的 LCS | `string/prefix_substring_lcs` **AC** 11 筆 · 0.115s/5s (2%) | — | ✅ | test by Lib-Checker Prefix-Substring LCS |
| `9_Else/DLX.cpp`（不在書中） | 精確覆蓋（數獨類搜尋） | — 無對應題 | — | 需要外部 `NN` | test by TIOJ 1333, 1381 |
| `9_Else/MatroidIntersection.cpp` | （帶權）擬陣交 | — 無對應題（NTU PK 2019 A Cool Problem 本地對拍：兩組範例 + 2 000 組 vs 窮舉，N = 50、M = 210 為 0.005s） | 4 000 組 × 每個大小 k（圖擬陣 ∩ 分割擬陣，n ≤ 7、m ≤ 12，權重全 0／小（大量平手）／±1e6）共 15 943 次 vs 2^m 窮舉 | ✅ | test by local brute force (graphic x colourful, weighted, every size k); NTU PK 2019 A (local only) |
| `9_Else/AdaptiveSimpson.cpp` | 數值積分 | — 無對應題 | 40 000 個積分 | ✅ | test by CF 101193J, 100553D |
| `9_Else/SimulatedAnnealing.cpp` | 模擬退火 | — 無對應題 | — | 片段，非獨立編譯單元 | — |
| `9_Else/TreeHash.cpp` | 有根樹同構 | `tree/rooted_tree_isomorphism_classification` **AC** 17 筆 · 0.166s/5s (3%) | — | 需要外部 `G`、`N` | test by CSES Tree Isomorphism I, Lib-Checker Rooted Tree Isomorphism Classification |
| `9_Else/BinarySearchOnFraction.cpp` | 分母 ≤ N 的分數上二分搜（Stern–Brocot） | `number_theory/rational_approximation` **AC** 28 筆 · 0.123s/5s (2%) | 4 680 組 N ≤ 30 窮舉 + 10 萬組 N ≤ 1e18（Farey 相鄰檢查） | ✅ | test by ABC 333 G after adjusted to int128, Lib-Checker Rational Approximation, local brute force |
| `9_Else/1D1D.cpp` | dp[i] = min dp[j] + w(j, i)，w 滿足四邊形不等式（O(n log n)） | — 無對應題 | 區段 deque 版：convex、concave 各 20 000 組 vs O(n²)，n ≤ 400、大量平手 | 需要外部 `N`、`w` | — |
| `9_Else/SMAWK.cpp` | 完全單調矩陣每列最小值（O(n + m)） | `convolution/min_plus_convolution_convex_arbitrary#smawk` **AC** 41 筆 | 30 000 組完全單調矩陣求每列最小值 vs 暴力（Monge 型 + min-plus 斜帶） | ✅ | test by Lib-Checker Min Plus Convolution (Convex and Arbitrary) |
| `9_Else/MinPlusConvolution.cpp` | 凸序列與任意序列的 min-plus 卷積 | `convolution/min_plus_convolution_convex_arbitrary` **AC** 41 筆 · 0.119s/5s (2%) | 15 000 組 vs 暴力與 SMAWK 交叉比對（在 SMAWK 的對拍裡） | 需要外部 `INF` | test by Library Checker Min Plus Convolution (Convex and Arbitrary) |
| `9_Else/BitsetLCS.cpp` | 大 n、m 的 LCS 長度（bitset，O(nm/64)） | — 無對應題 | 10 000 組 vs O(nm) DP（需自備 bitset 型別） | 需要外部 `cin` | — |

---

## 總計

- 收錄模版：**116**（上面各章主表中在書裡的列；不含 `typo_check.sh`、`stress.sh`、`Primes`、`misc.py`）
- `codebook/` 共 163 個檔案（2026-12-31 清理後 162；原 199）
- 有 Library Checker AC 的：**59**
- 有本地對拍的：**102**（書中模版被至少一個 `verify/stress/` 檔 `#include` 的，加上用 `.pre.sh`／prelude 測的 Fast_Walsh_Transform、Default_code；`verify/stress/` 共 111 個測試，其中 13 個只測書外模版）
- 兩種自動測試都沒有的：**4**（black_magic、Pragma、sanitize_fixer、simulated_annealing；都是片段或工具檔）

## 2026-09-27：stress test + 排版

- `verify/stress/`：kactl 式對拍（純 `main` + `assert`）。`stress/run.sh` 跑全部；預設 ASan+UBSan+`_GLIBCXX_DEBUG`。
- **harness 修正**：`geo_prelude.h` 原本寫死 master 的 `Default_code.cpp`，對其他 checkout 測試時幾何章只換了模版、沒換 prelude。harness 搬進 codebook repo 後路徑都是 repo 內相對路徑，這個問題不再存在。
- 後補的對拍：`Math/Pollard_Rho`（24 萬組）、`Basic/readchar`（400 萬 byte 跨 2^16 邊界）、`Geometry/Default_code`（projection/reflection/linearTransformation）；後兩者以植入錯誤確認會 FAIL。
- 對拍抓到 13 個 bug，已合併（PR #4）；上表標 **修** 的就是。
- PDF：listings 一行 58 欄，超過就折行。原本 123 行會折，現在 0 行；另外把放得下的「header + 單一敘述」接回一行（純空白、hash 不變，獨立 commit）。**26 → 25 頁，最後一頁是滿的。**
- 書裡仍缺、刻意沒補（不加新行）：`seg_strict_intersect`（Delaunay 要用）、`abs(pll)`（minMaxEnclosingRectangle）、BitsetLCS 需要的 bitset 型別。

## 2026-09-28：補回對拍檔

- 表中 15 個模版的「本地對拍」原本只有紀錄、沒有檔案，這次補成 `verify/stress/` 裡的測試，表中數字改成實際輸出：ModMin、Linear_Equations、DiscreteLog、LiChaoST、FFT、FWT、Operation_stdabs、FastLinearRecursion_stdabs、Polynomial_Operation、2SAT、MinimumSteinerTree、Bipartite_Matching、Kuhn_Munkres、MincostMaxflow、MatroidIntersection。
- **修 bug**：`MincostMaxflow` 的 `path()` 沒有重設 `par[s]`，同一物件 `init()` 後重用會沿舊邊回溯（算錯或無窮迴圈）。
- 補記先前已有檔案但表中沒寫的對拍（EBCC、VBCC、min_heap、Pollard_Rho、1d1d 等），`（不在書中）` 標註不在 `content.tex` 的列，總計重算。
- `FastLinearRecursion_stdabs.cpp` 換成 Bostan–Mori，改名 `FastLinearRecursion.cpp`、函式 `BostanMori`（參數不變）：kth_term 從 **TLE** 19.442s 變成 **AC** 3.573s；每步共用 Q 的 NTT，只做 4 次轉換。
- `Berlekamp-Massey.cpp` 改回傳 **0-based** 的 `c`（刪掉前面補的 `c[0]`），可以直接餵給 `FastLinearRecursion`；支線 `LinearRecursion` 仍是 1-based。

## 2026-09-30：AC 自動機換成 std_abs

- `Aho-Corasick_Automatan.cpp` 換成 std_abs 的 `AC`（套 macro 契約），檔名改正為 `Aho-Corasick_Automaton.cpp`：需要 `N`、`C`，根是 0，字元以 `'a'` 為基底，`insert` / `build_fail` / `reset`。Library Checker **AC** 0.369s，速度和舊版相同（同一批輸入逐一執行，最大測資兩者都約 0.16s）。
- `cnt[]` 在 `build_fail()` 後沿 fail 累加成「以該節點結尾的 pattern 數」，走 `to[]` 加總就是總出現次數（std_abs 註解掉的 `match` 縮成一行註解）。
- 在 std_abs 原檔之外加了 `ord`（BFS 順序）和 `count(s)`：回傳 `occ[v]` = 節點 `v` 的字串在 `s` 裡的出現次數，pattern 的 `v` 就是 `insert()` 的回傳值；對應舊版的 `ord[]` + `solve()`。
- 新增本地對拍 100 000 組（fail、match、count）。
- 之後依使用者修改：`reset()` 移到最前面並一併清空 `ord`（`build_fail()` 不再清），所以兩次 `build_fail()` 之間要 `reset()`（`cnt` 本來就不能重複累加）。

## 2026-09-30：加入 Lyndon Factorization

- 新增 `5_String/LyndonFactorization.cpp`（std_abs 的 `duval`，只把 `sz(s)` 換成 `s.size()`）。Library Checker **AC** 0.032s，本地對拍 79 524 組，PDF 仍是 25 頁。
- `Smallest_Rotation.cpp` 改名 `MinimumRotation.cpp`，函式 `mcp` 改名 `min_rotation`（只改名字）。

## 2026-09-30：數學章補充（依 review 的決定）

- **新增理論**（公式都先用暴力程式驗過小範圍）：`Theorem.tex` 加 BEST、Tutte–Berge、Dilworth/Mirsky、Graph facts（Hall、Gallai、Dirac/Ore）、Burnside（項鍊、手環）、Labeled graph counts、Hook length、Fibonacci、Generalized Euler、Landau、Misère Nim、Sum of squares；`numbers.tex` 加第一類 Stirling、Bell、Narayana。
- **新增程式**：`2_Graph/C3C4.cpp`（三角形列舉、四環計數，O(M√M)）；`1_Basic/stress.sh`（對拍迴圈）。
- **移除**：Cramer's rule、Spherical Coordinate、Rotation Matrix（幾何章已有對應程式）。
- **修正**：Erdős–Gallai 的求和下標、Du's sieve 的 `f(i)` 與 `N/i`、Tutte's matrix 的定義、Kirchhoff 的用詞、Spherical cap 的 θ 改成 `cos θ = (r−h)/r`、Lagrange multiplier 改寫成一般形式。Erdős–Gallai、Gale–Ryser、Fulkerson–Chen–Anstee、Landau 合併成 Degree sequences 一條。
- 備選四項（Narayana、Generalized Euler、Landau、Misère Nim）在拿掉 Pell 之後都放得下，全部加入。HPI Alternative Form 等隊伍確認後再決定，沒有動。
- Pell equation（定理條目和 `misc.py` 的 `pell(D)`）加了之後又拿掉。PDF 25 頁。

## 2026-10-01：數學章後續修改（PR #19 內，上一節沒記到的）

- **內容修正**：Min-Max inclusion–exclusion 的求和改成非空子集 $\emptyset \ne T \subseteq S$；Bernoulli 統一成 $B_1 = +\tfrac12$ 一種慣例（遞迴式改為 $\sum_{j\le m}\binom{m+1}{j}B_j = m+1$，對所有 $m \ge 0$ 成立；EGF 改為 $x/(1-e^{-x})$）。原本的遞迴式和 EGF 只在 $B_1=-\tfrac12$ 時成立，遞迴式在 $m=0$ 也不成立。
- **使用者改寫並補充**（都已查證或驗證）：BEST 加上「從 $s$ 出發的乘 $d(s)$」；Tutte matrix 註明錯誤率 $\le n/p$、只會低估；Dirac/Ore 加 Palmer $O(n^2)$ 構造；Pick 加 $B=\sum\gcd$ 與有洞版本；Hook length 加 $2\times n$ 為 Catalan；Pisano 註明純週期；Misère Nim 標題註明規則；導數表加 $\int x\sin ax$。
- **排版**：Degree sequences 有上下限的求和用 `\displaystyle`；skew lines 改成左右兩欄列點並保留在書中；Bell 的 EGF 寫成 $\exp(e^x-1)$；`numbers.tex` 各條公式改成列點，Eulerian、Narayana 改寫；為了放下列點，Newton's method 的 $F(x)$ 改成行內。PDF 仍是 25 頁且沒有餘裕。

## 2026-11-17：待辦清單

- **移出 PDF（檔案保留，content.tex 註解掉）**：`KDTree`、`BIT_kth`、`Heavy_light_Decomposition`、倍增 SA（`SA_LCP_becaido`）、`RollingHash`、`FarthestPair`；LCP 拆成 `5_String/LCP_Array.cpp`，SA 改由 SAIS 提供。
- **TangentPointToHull**：p 可以在凸包上（共線時當作 p 往凸包外移一點來決勝負）。
- **MincostMaxflow**：Flow Models 加「有負環的最小費用流」（先把負邊流滿），本地窮舉驗證。
- **Pollard rho**：kactl 式批次 gcd，Factorize 1.167s → 0.069s。
- **Link cut tree**：改陣列版（0.56s → 0.33s），順便修了 `cut` 的 bug（見表）。
- **新增程式**：Manhattan MST、Bipolar Orientation、Static Top Tree、SIMD、Nim Product、Determinant Any Mod、Characteristic Polynomial、Xor Basis（都有 LC 或本地對拍）。
- **對照 ckiseki 補的缺口**：Point In Polygon、Josephus（另寫了 Euler Trail、Rolling Hash、Farthest Pair，太基本，只留檔案；Xor Basis 同）。
- **理論部分**（Game Theory、Linear Algebra、Polynomial Facts、String and Automaton Facts、Theorem 圖論補充）不在這次合併，之後重寫再加。

## 2026-11-18：模板改寫與修 bug

- **QuadraticResidue**：Cipolla 重寫，拿掉 Jacobi（Euler 判別法），37 → 21 行。
- **PiCount**：只整理排版（early continue、合併宣告），演算法不變；n = 1e13 0.79s → 0.66s，與舊版逐一比對答案相同。
- **DiscreteLog**：BSGS 重寫成一個函式，用 gcd 判斷 y 在不在循環上，不再需要外部 `fpow`，27 → 19 行。
- **Simplex**：改成跟 System of Linear Equations 一樣的 struct；無解回傳 `-INF`、無界回傳 `INF`（原本都回 -1，跟最佳值 -1 撞），2000×200 隨機 LP 9.4s → 0.17s（Dantzig 規則，pivot 數 44 617 → 937；遇到退化 pivot 改用 Bland 規則防循環，Beale 的例子在對拍裡）。
- **BoundedFlow**（**修 bug**）：`solve(s, t)` 只加 t→s 的 INF 邊，所以只找得到流量 ≥ 0 的可行流；可行流全是負流量時（s 有入邊或 t 有出邊）誤報無解，最小流卻又可能回傳負數。改成 t→s、s→t 各一條 INF 邊；無解改回傳 `-INF`（-1 現在可能是答案）。
- **BoundedFlow** 的 `init` 補清匯點（09-27 那次）：重新檢查後只是清理，殘留的邊都從匯點出發，Dinic 不會走到，不影響答案。
- **BinarySearchOnFraction**：倍增改成標準寫法（原本減半階段失敗一次就停，少走的步數要多兩輪補）；lo 固定為 false 側、hi 為 true 側，輪流移動，拿掉 swap 和 L/H 旗標；每輪 k = 1 就是上一輪失敗的那個分數，不再呼叫 pred；加 pred 範例。N = 1e18 時 pred 次數（平均）：均勻 159 → 125、golden 174 → 172、X = 1 514 → 118。
- **ManhattanMST**：排序比較式改成直接比 x + y（原本是 kactl 的移項寫法，等價）。
- **StaticTopTree**：補一段用法註解（g 是子節點、要定義哪些函式、答案在哪、修改後呼叫 update）。
- 標題拿掉 `*`（程式已不是實際送過的版本）：QuadraticResidue、DiscreteLog、BoundedFlow（Dinic 保留）、BinarySearchOnFraction。

## 2026-11-18：頁首

- 隊名移到右上角（regional 規定），頁碼改到左上角。

## 2026-11-19

- **Fast_Walsh_Transform**：`FOR (j, i, j + (L >> 1) - 1)` 改成 `i + (L >> 1) - 1`。原本不是 bug（`FOR` 展開後 `j` 先初始化成 `i` 才算上界），只是容易看錯；FWT 與 Minimum_Clique_Cover 的對拍都過。
- **ManhattanMST**：「then Kruskal」從開頭註解移到 `return edges;` 那行，不重複。程式碼不變。
- **exgcd**：`ax+by=gcd.cpp` 改名 `exgcd.cpp`，遞迴改成 structured binding、拿掉 `pll` typedef 與「最小非負 x」的註解食譜（exgcd 屬太基礎）；註解只寫 CRT 依賴的條件與界 `|x| <= b / gcd`，對拍加驗這個界。標題去掉 `*`。exgcd、CRT 對拍都過。
- **exgcd / chineseRemainder**：exgcd 改成 `ll exgcd(a, b, &x, &y)` 回傳 gcd，CRT 不再另外呼叫 `gcd`、也不先除 g（兩組輸入的 Euclid 商序列相同，x 一樣，界仍是 `|x| <= m2 / g`）。未收錄的 `ax=b%n.cpp` 跟著改介面，輸出與舊版相同。對拍都過。
- **exgcd**：底部加一行解 `ax = c (mod m)` 的用法：`x * (c / g) + k * (m / g)`。
- **chineseRemainder**：函式名 `solve` 改 `crt`。
- **fac_no_p**：STATUS 補上外部需求 `mpow(a, e, m)`（模板沒定義，對拍自備）。
- **chineseRemainder**：對拍補上 lcm 接近宣稱上限 4e18 的情形（原本模數只到 1e9）；新舊版都過。
- **對拍加大輸入**：12 個只靠本地對拍的模板改測比賽規模（幾何 |coord| 到 1e9、Josephus n 到 1e18、MinimumMeanCycle 權重 1e9），暴力參考全改 exact。發現：Minkowski_Sum 輸入 |coord| > 759 250 124 會在內部 `hull(C)` 溢位（加註解）；HPI / Delaunay / Voronoi 在書中 double 前置下只到 ≈ 3.3e7；HPIGeneralLine 用整數前置時 `sign(ll)` 截斷 `__int128`；Convexhull3D 只到 6.5e4；Josephus 在 k > n 時遞迴深 n。模板程式碼未改。
- **content.tex**：chineseRemainder 移到 exgcd 正下方。
- **排版改橫式三欄**：A4 landscape、`multicols*{3}`、欄距 6pt、頁首距紙邊 15pt；目錄縮成第一欄裡的兩小欄（去掉 Contents 標題）；最後一頁不平衡分欄。Theorem 的微積分表改兩欄；Nim Product 移到 Berlekamp Massey 後（修 Theorem 的怪間距）；readchar 拿出書。`check_layout.py` 上限改 56 欄——目前 52 行超過，定稿前再重排（CI 的排版檢查會先失敗）。目前 26 頁。
- **listings 字寬**：`basewidth=0.55em`（listings 預設 0.6em 是給 Courier 的，Ubuntu Mono 本身 0.5em，原本字距被撐開）。每欄 56 → 61 字，原本 52 行折行全部消失，回到 25 頁；`check_layout.py` 上限改 61，CI 排版檢查恢復通過。

## 2026-11-19（二）

- **Convexhull3D 對拍**：`assert` 內 `edges[{e.S, e.F}]` 的逗號在 CI 的單參數 `assert` 巨集下被拆成兩個參數，編譯失敗；外層加括號。

## 2026-11-20

- **刪掉 NTT 支線**：`Number_Theory_Transform.cpp`、`Polynomial_Operation.cpp`（不在 `content.tex`，已由 `NTT_stdabs`／`Operation_stdabs`／`FastLinearRecursion` 取代），連同 `#ours` 驅動程式、MAP 六列和對拍。
- **Operation_stdabs 縮短**：225 → 203 行，30 000 組小輸入的輸出跟舊版逐位元組相同，LC 7 題 AC、時間不變；`Sqrt` 併掉 `SqrtImpl`、迭代改 $q \gets (q + a/q)/2$（每輪少一次 `Mul`，1.526s → 1.120s）；`Integral` 併進 `Ln`；`Inverse`/`Exp`/`Divide`/`Evaluate`/`Interpolate` 小幅合併；各函式結尾的 hash 重算（原本已經跟程式碼對不上）。
- **PolyPow 修 bug**：$k = 0$ 且 $a_0 = 0$ 時讀到 `b` 的範圍外（`b` 只有 $n - m$ 項），改成 $k = 0$ 直接回傳 1；對拍補上這個情形，舊版會失敗。
- **Evaluate**：結果改回放在新的 `y`，不覆寫輸入的 `x`（每個變數只有一個用途）。
- **SamplingShift 改回獨立版本**：`TaylorShift` 不再帶 `fall` 參數；只需要 SamplingShift 時不必連 TaylorShift 一起抄。
- **新增 CompositionalInverse**（`CompInv`，16 行）：Lagrange 反演，LC 兩題 AC（large 3.674s/10s）；仍是 25 頁。
- **`mod` 改名 `MOD`**（照隊上習慣）：`NTT_stdabs`、`Operation_stdabs`、`CompositionalInverse` 和 `verify/mod_helpers.h`、相關驅動程式與對拍；註解裡數學意義的 mod 不動。
- **檔名去掉 `_stdabs`**：`NTT_stdabs.cpp` → `Number_Theory_Transform.cpp`、`Operation_stdabs.cpp` → `Polynomial_Operation.cpp`（跟同章 `Fast_Fourier_Transform.cpp` 一致）；`CompInv` 併到 `Polynomial_Operation.cpp` 最後，不再單獨成檔，對拍也併進去。
- **註解搬家**：`Pow` 指數要 `ll` 的說明從 NTT 檔頭移到 `PolyPow` 那一行（只有它會傳 `ll`）；NTT 檔頭縮成一行。`fac[]`/`ifac[]` 的說明本來就在 `TaylorShift`。
- **`power_proj`／`CompInv` 註明 $N \ge 4|f|$**：`power_proj` 把 $|f|$ 補到 $2^k$ 後做長度 $2 \cdot 2^k$ 的乘法，NTT 長度到 $4 \cdot 2^k$；$N$ 是 2 的冪，所以 $N \ge 4|f|$ 剛好等價。其他函式只要 $N \ge 2|f|$。

## 2026-11-21

- **Berlekamp–Massey 改寫**：原本是 template `T`，要自己寫支援除法的 `mint`（書裡沒有），而傳 `vector<int>` 會靜靜算錯（整數除法、不取模）。改照 kactl，吃 `vector<int>`、用 NTT 那套 `MOD`/`add`/`sub`/`mul`/`Pow`，回傳 0-based `c` 可以直接餵 `BostanMori`。23 → 22 行；LC AC；對拍的 `mi` 結構拿掉。
- **DeterminantAnyMod**：註解補上 $m \le 3 \cdot 10^9$（`(m - q) * a[j][k]` 接近 $m^2$）。
- **Characteristic Polynomial 拿出書**（`content.tex` 註解掉，檔案與 LC 驗證保留）：ICPC 少用；$A^k$、$u^\mathsf{T}A^kv$ 用 Berlekamp–Massey + BostanMori，$\det(A + xB)$ 用 $n+1$ 個點的 `det` 再插值。

## 2026-11-22
- **HPIGeneralLine 修 bug**：`cov()` 把 `__int128` 傳給 `sign(ll)`，超過 $2^{63}$ 會截斷（|coord| 到 1e9 時近平行線判錯，該空的回傳 4 條）。改成直接比較 `__int128` 的正負，不多佔行。對拍拿掉原本補的 `sign(__int128)`（它把 bug 遮住了），舊版現在會失敗、新版 56 012 組通過。
- **DelaunayTriangulation_dq**：`while (gao(0) || gao(1));` 改成 `{}`，空迴圈主體看得出來是故意的。
- **Value Polynomial → Lagrange Interpolation**：舊版要自己寫支援比較與轉整數的 `mint`、外加 `inegfac[]`；換成 16 行的 `Lagrange(y, x)`（$f(0..d)$ 求 $f(x)$，$O(d)$，`int` + `add`/`sub`/`mul` + `ifac`，跟多項式章一致）。舊檔留著、從書中註解掉。
- **Lagrange**：`x %= MOD` 改成 `x = (x % MOD + MOD) % MOD`，負的 $x$ 也安全（平移起點時呼叫 `Lagrange(y, x - a)` 可能是負數）。
- **Lagrange Interpolation**：使用者在 CF 622F（$\sum_{i=1}^n i^k$，$k \le 10^6$）送出 AC，記進 content.tex 與 STATUS。
- **拿掉所有標題的 `*`**（72 個，含註解掉的）：`*` 原本表示「真的在 OJ 送過」，現在書裡每個模板都有 LC 或對拍，測試紀錄在 content.tex 的 `test by` 註解和這份表裡，`*` 只剩雜訊。
- **SAIS.cpp 改寫**：原本是全域陣列版（含 LCP，沒用到），換成教科書式 SA-IS：輸入尾端唯一最小 0、其餘在 $[1, K)$，回傳 `sa[0] = n - 1`，和 SAIS-C++20 介面相同。型別陣列命名 `ty`（`S` 是巨集）。LC AC 0.064s（C++20 版 0.066s），n = 5e6 兩者 0.448s 相同。還沒放進書。
- **SAIS.cpp**：`same()` 只比字元、不比 S/L 型（兩段都在同一個位移結束於 LMS 時，型別由字元和後一格的型別決定，字元相同就推得型別相同）。少一行；對拍與 LC 照樣通過。
- **書中 SAIS C++20 → SAIS**：SAIS-C++20 註解掉（檔案、driver、對拍保留）。LCP Array 的 LC 驅動（Number of Substrings，AC 0.064s）和對拍改用 SAIS.cpp。
- **Tips for Generating Functions** 移到 Polynomial 章（`7_Polynomial/Generating_function.tex`，接在 Newton's Method 後）。刪掉基本性質（和、OGF 乘積與 $A^k$、$A(rx)$、EGF $A^k$、$(1+x)^n$）；修 EGF 定義 $x_i \to x^i$、$xA(x) \Rightarrow na_{n-1}$（原寫 $na_n$ 是錯的）；加 $\ln(1\pm x)$ 展開、$-\ln(1-x)$ 的 $k$ 階導數、$(\ln A)' = A'/A$、$(-\ln(1-x))^k/k!$ 是第一類 Stirling 的 EGF。
- **Tips for Generating Functions**：加單位根濾波 $\sum_{m \mid n} a_nx^n = \frac1m\sum_j A(\omega^jx)$（取代 $A(rx)$ 的用途）。
- **Tips for Generating Functions**：單位根濾波註明 mod $p$ 需要 $m \mid p - 1$（998244353 下 $m = 3$ 不行）。
- **理論文字行距** 9.5pt → 10.5pt（字仍是 8pt；`codebook.tex` 的 `\footnotesize` 改成 `\fontsize{8}{10.5}`，程式碼列表自己設 `\footnotesize` 不受影響）。成本約 0.63 欄，第 25 頁用到 0.65/3 欄。比較過 `\small`（9pt，1.26 欄且 5 行溢出）。
- **Treap**：merge 的 `rand()` 換成 `mt19937`（Windows 的 `RAND_MAX` = 32767，子樹超過 32768 個節點時機率偏掉，樹會退化）。保留依大小隨機的 merge（不存 priority），複製節點（可持久化）時仍然平衡，加一行註解說明。LC AC 0.766s。
- **Adaptive Simpson**：`make_simpson`（4 行）換成 deduction guide（2 行），用 `Simpson S{f};` 建構；guide 是給 C++17 用的（C++20 不需要）。
- **EBCC / SCC / VBCC**：出棧的 `while (1)` 五行改成兩行 `for (int x = -1; x != u; st.pop_back())`。
- **Aho-Corasick**：fail link 直接取 `to[fail[v]][i]`，不再往上跳 `while`（少 2 行，LC 0.369 → 0.266s）。
- **Treap**：`up()` 寫成一行。
- **LCP Array**：`len = 0; continue;` 寫成一行。
- **Miller Rabin**：用 `__builtin_ctzll` 取 $n-1$ 的 2 的次方，取代 `(n-1) & (1-n)` 的寫法。
- **PalTree**：建構子改呼叫 `clear()`、拿掉多餘的 `inline`、`count()` 改用下標迴圈（少 4 行）；`St` 加註解說明 0、1 號節點是根（len 0、-1）。
- **NumberofMaximalClique**：pivot 改用 Tomita（在 `some ∪ none` 中選 `some` 鄰居最多的點），最壞 $O(3^{n/3})$；稠密隨機圖 n=80, p=0.9 從 10.5s 變 0.91s。拿掉 `cnt > 1000` 的剪枝（POJ 2989 專用，計數會被截斷）。加註解：時間與答案成正比（約 7e7 個/秒），Moon–Moser n=48 約 0.6s。
- **Miller Rabin**：拿掉 `prime()` 包裝（還原上面三筆）；Pollard Rho 照舊需要自己寫 `prime()`，測試的 driver 恢復自帶的版本。
- **Miller Rabin**：加一行註解：回傳 0 代表 n 一定是合數；n 是質數 ⇔ 表中每個 base a 都通過，且 n ≥ 2（`Miller_Rabin(a, 1)` 會回傳 1）。
- **Polar Angle Sort** 放回書中（HPI、HPI Alternative Form、rotatingSweepLine 要用 `cmp`）；`is_neg` 改寫成 `sign(k.Y) ? sign(k.Y) < 0 : sign(k.X) < 0` 才塞得進 61 欄。
- **Convexhull3D**：`n <= 2` 改 `n <= 3`（n = 3 時 `P[3]` 越界）；註解改成「需要 4 點不共面，否則 UB」（原本寫 WA，實際是 `*end()`）。
- **Black Magic**：`__float128_t` 不存在，改 `__float128`。
- **Pragma**：最後一行補 `;`，加註解「in main: flush denormals to 0」與「arch=skylake 在舊 CPU 會 RE」。
- **fac_no_p**：不再需要 `mpow`：`prod[pk]` ≡ ±1 (mod pk)，所以它的 n/pk 次方只看奇偶，改成 `if (n / pk % 2) rt = rt * prod[pk] % pk;`。
- **NTT、Vizing**：空迴圈 `for (...);` 改成 `for (...) {}`（跟 Delaunay 一致）；Vizing 的換行迴圈併成一行。
- **Linear Equations**：`solve()` 開頭清 `fixed[]`、`sol[]`、`basis`；原本同一個物件解第二個系統時 basis 與自由變數的 sol 會殘留舊值（已用兩次 solve 的例子確認）。
- **Minimum Arborescence**：`/* TODO` 改 `/* needs:`；無解回傳處註明 n = 1 也回傳 `{}`。
- **QuadraticResidue**：`rand()` 改 `mt19937 rng(random_device{}())`（Windows `RAND_MAX` = 32767）。
- **Minimum Clique Cover**：不再呼叫 `fwt`（書上沒寫這個相依），改成自己寫兩行的子集和（OR 正變換）。對拍也拿掉自備的 `fwt`。
- **Fast Walsh Transform**：`subset_convolution` 原本整個在 `int` 上做、沒有取模，值一大就溢位（luogu P6097 要 mod 1e9+9）。`fwt` 改用 `add`/`mul`（跟 NTT 同一套），逆變換傳 `MOD - 1`；迴圈改用半長 `L`；函式行註明 OR only。對拍改成 mod 1e9+9、值到 MOD − 1，另加 L = 18 抽查。
- **Fast Walsh Transform**：`fwt(a, n, op)` 改成 KACTL 式：OR/AND/XOR 三行 butterfly 都寫出來、留一行，`inv` 直接當參數（XOR 逆變換另乘 1/n）；拿掉原本要自己翻譯的公式表頭。新增 **Tips for FWT**（`7_Polynomial/FWT_tips.tex`）：三種變換的封閉式與逆變換。
- **stress/run.sh**：測試旁邊若有 `<name>.pre.sh`，編譯前先跑它在 `build/` 產生模板的變體（FWT 用來產生三份各留一行的版本）。
- **SIMD、Static Top Tree**（becaido 的修改）：超過 61 欄的 10 行改寫或換行，只動排版不動邏輯；SIMD 缺結尾換行補上。SIMD 對拍跟上改名（`count_less` → `cnt_lt`）並定義速查表用的 `N`（原本編譯失敗）。
- **Black Magic**：`join` 後的註解跟著 push 改成 `h1 = {1, 2}`。
- **SIMD**：改回 becaido 原本的註解文字（先前為了 61 欄縮寫過），只把超寬的 5 行換行。
- **Vizing**：註解說明 becaido 新增的 `bip`：`bip=1: bipartite, Delta colors suffice`；對拍加二分圖情形。
- **Static Top Tree**：新對拍 `StaticTopTree_queries.cpp` 測 `query_subtree`、`query_reroot`（非交換 DP vs 暴力），並用 6 個植入錯誤確認測得出來。
- **SIMD**：對拍檢查速查表上每個 intrinsic 的語意，不只是能編譯；確認 prefix max 技巧只在值 ≥ 0 時對（左移補 0）。
- **Minimum Arborescence**：註解改成「有解 iff `size() == n - 1`」（n = 1 的 `{}` 也符合），取代原本含糊的寫法；新增本地對拍（含無解與 n = 1）。
- **fac_no_p**：複雜度註解跟著拿掉 `mpow` 改成 `O(p^k + log_p n)`。
- **Segment Tree Beats**：新增純文字筆記（節點要維護什麼、chmin 三種情況、合併、tag 順序、複雜度），程式碼不放進書。
- **Centroid Decomposition**：移出書（comment out）。

## 2026-12-31
- **檔名統一成 CamelCase、刪掉久未使用的模版**（參考 kactl、ckiseki、std_abs 等七個隊伍的 codebook，都以 CamelCase 為主、縮寫保留）。
  - 改名 84 個：底線、連字號去掉、每個字首大寫，縮寫保留（`Maximum_Weight_Matching.cpp` → `MaximumWeightMatching.cpp`、`link_cut_tree.cpp` → `LinkCutTree.cpp`、`Aho-Corasick_Automaton.cpp` → `AhoCorasickAutomaton.cpp`、`BIT_kth.cpp` → `BITKth.cpp`）；`.sh`／`.py` 不改。對拍檔跟著改名，`content.tex`、`MAP.tsv`、driver、prelude、`make_note.py` 與上表一併更新；本節以前的紀錄與 `docs/` 保留舊檔名。
  - 刪除 31 個：沒有測試、且 2025 年以前就不在 PDF 裡（或從未收錄）的檔案（如 `Dinic`、`isap`、`Segment_Tree`、`SAIS-old`、`Minimum_Weight_Matching_wrong`、`floor_sum`）。依 `content.tex` 的 264 個版本判斷每個檔案最後一次在書中的日期。同條件的 `SchreierSims`、`Trapezoidalization` 保留（書中沒有替代品）。
  - 另刪 6 個已被書中模版取代的：`SA_LCP_becaido`（→ `SAIS` + `LCPArray`、`SADoubling`）、`SAIS-C++20`（→ `SAIS`）、`9_Else/ManhattanMST`（→ `2_Graph/ManhattanMST`）、`SAM`（→ `ExSAM`）、`Maximum_Clique_Dyn`（→ `MaximumClique`）、`Minimum_Clique_Cover`（→ `ChromaticNumber`），連同 2 個 driver、3 個對拍與 MAP 列。
  - 驗證：110 個對拍全過，66 個 driver 都能編譯，PDF 仍 25 頁，內容只差 `SanitizeFixer.cpp` 註解裡的自身檔名。
- **Simplex 修正確性**：等式寫成兩列（a·x ≤ s、−a·x ≤ −s）時，pivot 後留下的 1e-8 級雜訊會被當成 pivot，tableau 爆掉。與 scipy HiGHS 比 300 組這類 LP：舊版答錯 20 組（約 6%，多數回傳 −1e9 以下的垃圾），pivot 後把 |a| < 1e-9 歸零後 0 組（改一行）。門檻 1e-11～1e-9 都過，1e-12、1e-7 會錯。其他九類 LP（稠密、稀疏、流、指派、覆蓋、高、寬、大量小題）答案與 HiGHS 相同、速度不變。對拍新增 120 組等式 LP（`MAXN`/`MAXM` 加大到 700/300），舊版第一組就抓到。
- **Simplex 壓縮**（59 → 53 行，邏輯不變）：消去重複的 `if (j != s)`、`min_element` 找最負的 b、幾個短敘述合併成一行。九類 LP 27 組的目標值與 pivot 數與壓縮前完全相同。曾試 UOJ 式初始化（b < 0 時直接在該列挑負數 pivot，46 行）：沒有終止保證，實測 cover、混號（不可行）與大量小題都卡死，不採用。
- **Maximum Weight Matching 改成 baluteshih（gist f6b16294）的寫法**，取代原檔：144 → 93 行，O(n³)。介面不變（1-based、`add_edge(u, v, w)`、`solve()` 回傳 {weight, size}、`match[u]` 為 0 表示沒配）；重邊現在取最大權，`solve()` 可重複呼叫。名字盡量沿用舊的（`edge`、`st`、`flo`、`lab`、`slk`、`set_st`、`set_match`、`E`），點 0 當「不配」的虛擬點。和 gist 的差別：(1) gist 的平手規則實測多餘，已刪；(2) `g` 改存舊版的 `edge {u, v, w}`，`E` 只讀一格（gist 讀 `g[x][y]`、`g[y][x]`、`w[u][v]` 三處，cache miss 多）；(3) 建花時改成逐列掃 `g`。曾試「所有自由點同時長樹」（舊版做法）：LC complete_mandist 變快，但自己生成的 20 組（稠密小權、稀疏、三角形鏈、小團塊等）多數慢 5–17 倍，不採用。速度：LC 最慢 0.315s（complete_mandist，舊版 0.19s，唯一較慢的一組）；自生成 20 組 n = 500／1000 全部比舊版快（geo n = 1000：2.39 → 1.83s；sparse：0.25 → 0.02s）。LC AC、對拍 30 000 組、5 個變異全抓到。
- **Convexhull3D**：拿掉 n×n 的 `flag`，改成每加一點時把「可見面」的有向邊放進 `set`，反向邊不在 set 裡的就是地平線（59 → 53 行）。記憶體 O(n²) → O(面數)；n = 8000 時舊版要 248 MB、新版 11 MB（行程本身大小），n = 10⁵ 的立方體點 0.2s（舊版無法配置）。時間：球面 n = 8000 1.57 → 0.56s，其餘四種分布（圓柱、點在六個面上、立方體、重複點格子）快 2–10 倍。凸包（面數、合併後的面數、體積）與舊版在 45 組上完全相同，只有面的順序不同；8 693 個凸包對拍（含 sanitizer）通過，3/4 個變異抓到（沒抓到的是把共面視為可見，屬另一種一致的處理方式）。
- **三個黑盒模版改成 Milmon（QOJ blog 9836）的寫法**，直接取代原檔：Maximum Simple Graph Matching 52 → 36 行、Dominator Tree 42 → 35 行、SAIS 49 → 32 行。對外介面不變（`Matching(n)`／`add_edge`／`solve()`／`match[x] == n`；`DominatorTree()`、`DominatorTree(n)`／`work(root)`／`n`／`dfn`／`idom`；`sais(s, K)`，現在也可以不加 sentinel）。內部名字盡量沿用舊的（Dominator：`dfs`/`find`/`id`/`pa`/`semi`/`best`/`rG`/`bkt`/`dfcnt`；SAIS：`cnt`/`id`/`pos`/`ns`/`nsa`/`m`/`last`/`ty`；Matching：`Bfs`/`match`/`G`）。LC 全 AC、本地對拍全過，10 個變異全抓到；一般圖匹配新增對拍。速度：SAIS 與舊版相同；Dominator `work()` 在 gen_tree_2 上約慢 10–13%（25.6 → 28.6 ms；多讀 `dfn[pa[x]]`、陣列以點編號索引），gen_tree_00、random 反而較快。PDF 仍 25 頁，最後一欄空約 300pt。

## 2026-12-11
- **本地對拍移出 Build Codebook**：新的 `stress-tests.yml`，PR 只跑 include（遞迴，含 `.pre.sh` 讀的模版）到改動檔案的測試（`verify/stress_select.py`），每週日與手動跑全部；push 到 master 只建 PDF、發 release。
- **STATUS.md 加「用途」欄**：每份模版一句話說明什麼情況該用它（只改這份文件）。
- **`make_note.py`**：依書中順序產生 codebook note（`pdf/note.pdf`，NTU ICPC 2026 自我審查用）：用途取自「用途」欄，測試狀態取自本表與 content.tex 的 test by；腳本、筆記、定理另寫在腳本裡。
- **開頭與「總計」更新**：開頭那行停在 2026-10-01（77 個對拍、14 個 bug），改成指向「總計」；總計重數（以 content.tex 沒註解掉的為準）：收錄 114 → 116、LC AC 54 → 59、本地對拍 92 → 102、stress 檔 98 → 112。

## 2026-12-08
- **QuadraticResidue：`mt19937` 改成 `static`**（行數不變）：每次呼叫都 `mt19937 rng(random_device{}())`（一次 syscall + 624 個字的初始化），10⁵ 次詢問時佔掉幾乎全部時間。這是 2026-11-22 `d3a5107`（`rand()` → `mt19937`）引入的退化，當時沒重量時間，表上一直是舊的 0.064s。`sqrt_mod` 最慢 2.069s → 0.065s（`-j 1`），單一測資 1.56s → 0.035s。對拍、`sqrt_mod`、`sqrt_of_formal_power_series` 都 AC。
- **Library Checker 更新到上游最新**（submodule `04c8de37` 2026-07-07 → `6a94d97d` 2026-12-01，58 個 commit）：我們測的題目中有 4 題變動——`static_convex_hull` 加 near-collinear、small-determinant 測資（25 → 27 筆）、`chromatic_number` 加 `line`、`matching_issue1431`（26 → 28）、`primality_test` 加 `many_liars`（12 → 13）、`two_edge_connected_components` 只修 generator。全部 76 題重跑 AC（4 列無 driver 照舊 BLOCKED）；這 3 題的時間以 `-j 1` 重量。
- **Library Checker 進 CI**（`.github/workflows/library-checker.yml`、`verify/ci_select.py`）：PR 只跑「driver 或它 include（遞迴）的檔案有改動、或 MAP.tsv 該列有改」的題目；改到 `run.py`、`ci_select.py`、LC submodule 或這個 workflow 時跑全部。每週日 02:00（台灣時間）與 Actions 頁手動執行跑全部 76 題。只有 WA／RE／CE／測資生成失敗／超過 run.py 硬上限（3 倍 TL）會讓 job 失敗，時間只列出不判定（共用 runner 不穩）。改到的模板若沒有任何 LC driver include，在 job summary 列出，不顯示成全綠。測資不快取（約 5 GB）。stress job 不變。本地測過挑選：改 PalTree + SCC → `eertree`、`scc`、`two_sat` 3 題（3/3 AC）；改 SW-mincut → 0 題並列為無 LC 覆蓋；改 `mod_helpers.h` → 12 題；改 `run.py` → 全部；只改 MAP.tsv 一列 → 該題。

## 2026-12-07
- **Minimum Enclosing Circle 註明精度**：結尾註解加上 `|coord| <= 1e9: error ~1e-7`（不多佔行）。量測：點集中在 (OFF, OFF) 附近、範圍 1～1000，各 3 000 組對 long double 暴力：OFF = 1e9 時半徑誤差最多 7.4e-8、點在圓外最多 1.5e-7，仍在一般 1e-6 容許內；OFF = 1e11 時達 1e-5。先減 p[0] 再加回可讓半徑幾乎精確，但圓心加回絕對座標後在 1e9 仍只有約 1e-7 的精度，且 `circenter` 本來就以 a 為原點計算，故程式不改。
- **頁首左右對調**（比賽規定）：隊名移到左邊、頁碼移到右邊。仍為 25 頁。
- **Convex hull 放回書中**（15 行）：2026-11-24 為了版面拿出，現在回傳嚴格 CCW 凸包、從字典序最小點開始，Minkowski Sum、minMaxEnclosingRectangle 直接呼叫。LC `geo/static_convex_hull` 重跑 **AC**。
- **倍增 SA 放回書中**（`5_String/SA_Doubling.cpp`，25 行）：`SA_LCP_becaido` 的 `suffix_array()` 原樣是 39 行（只比 SAIS 的 49 行少 10 行），精簡成 25 行，保留它的變數名（`sa`、`rnk`、`nrnk`、`cnt`、`lp`、`len`）和結構（循環位移 `lp`、依 `rnk` 計數排序、重新編號 `nrnk`）：拿掉 `n == 1` 特例；第一輪改成依字元 `sort`，`rnk` 直接用字元（`cnt` 開 `max(n, 256)`）；每輪不再新開 vector；前綴和用 `partial_sum`；位移用 `% n`。LCP 沿用 LCP Array。新增 LC driver `string/suffixarray#doubling` 與對拍（30 252 組 vs 暴力排序）。註解寫明字元須在 [1, 127]（`char` 有號，≥ 128 會變負數使 `cnt` 越界，且 `sort` 會排到 `'\0'` 前面；不修，比賽幾乎都是可見字元）。`SA_LCP_becaido.cpp` 保留、仍註解掉。
- 兩者加入後仍為 25 頁；再加 Bottleneck Tree（29 行）也是 25 頁，之後約剩 32 行。
- **新增 Incremental MST**（`3_Data_Structure/IncrementalMST.cpp`，29 行，放在 Link cut tree 後）：bicsi 的 BottleneckTree（CF blog 158509）。線上加邊維護 MST：`add_edge(x, y, c)` 回傳被移出 MST 的邊權（新邊沒進 MST 時回傳 c，原本不連通時回傳 INF），`query(x, y)` 回傳 MST 路徑上的最大邊（不連通為 INF），O(log n) 均攤、有證明，在 LC 實測比 link-cut tree（書中 LCT 改成路徑最大值、連通性用並查集）快：N = 5·10⁵、M = 10⁶ 演算法時間約 0.5s vs 2.4s（約 4.5 倍），N = 1000 約 3 倍，N = 10 相同。程式與原文相同，只把 `Query`/`AddEdge` 改成 `query`/`add_edge`、合併幾行、註解改寫成前提與回傳值。對拍見表格；變異測試發現「只對答案」抓不到慢的錯誤 access 迴圈（naive、少 (C) 答案都對），所以加了三個慢速輸入（遞減路徑、遞增路徑由遠端查、依序存取的星形），錯誤版本需 3～8 秒，正確版 1 ms。我自己重建的 bicsi 壞輸入沒有讓它們變慢，已拿掉。之後加上 LC Incremental Minimum Spanning Forest：`add_edge` 回傳被移出的邊權，driver 用權重 → 邊號對應輸出（權重皆相異），17 筆 AC、最慢 0.815s（M = 10⁶，含 `hack_decreasing`）。
- **新增 Bipartite Edge Coloring**（`2_Graph/BipartiteEdgeColoring.cpp`，34 行，放在 Vizing 後）：`bipartiteEdgeColoring(L, R, E)` 回傳每條邊的顏色，[0, Δ)，可有重邊。Kőnig 的交錯路徑法（和 Vizing 的 `bip` 相同），加兩點：(1) 先把同一側的點依序打包成度數和 ≤ Δ 的群組（快速演算法的 regularization 前處理），群組數 ≤ 4m/Δ + 2，表 `adj[群組][顏色]` 存邊號，記憶體 O(m)，LC `worst`（一點度數 65535）也能過；(2) u 的空色 c 若在 v 也空就直接用 c，不翻路徑：沒有這行時「從中間往兩端長」的路徑 m = 1e5 要 14.5s（Vizing `bip` 7.2s），加了之後 0.02s。另外**邊依隨機順序處理**（`random_device` 種子）：找到一個攻擊輸入——一條路徑 Δ = 2，每回合另外接一段 3 條邊的小段（依 S 端點顏色選加邊順序，讓兩端顏色相反）再接上 S，每次都翻整條 S，共約 m²/8 步，m = 1e5 時 7.2s（Vizing 兩版 3.6s）；隨機順序後 0.03s。隨機順序下路徑、環、隨機 3～300 正則、K_{316,316}、方格等 m = 1e5 每條邊平均翻 2～7 步、≤ 0.035s。**顏色也隨機選**：c、d 改成在 u、v 的空色中隨機抽（`do c = rng() % k; while (adj[u][c] >= 0);`），拿掉 `mex` 指標與更新迴圈（37 → 34 行）。可證期望 O(m√m)：λ = 未著色邊數，(1) 抽色期望次數 ≤ nk/λ ≤ 6m/λ（打包使 nk ≤ 6m）；(2) 翻的路徑 ≤ n ≤ 4m/Δ + 2；(3) Sinnamon（arXiv 1907.03201）Lemma 10：c 在 M(u) 中均勻隨機時路徑期望 ≤ 4Δm/λ；每步 ≤ 12m/λ + min(4m/Δ + 2, 4Δm/λ)，加總 O(m√m)。原本的指標版只能證 O(m²)；另派 agent 嘗試 hack 指標版（路徑、方格、超立方、粗路徑、模擬退火等），最壞為隨機 5～10 正則約每邊 12 步、m = 1e5 0.034s，成長為 log m。兩版實測同速（LC 26 筆 best-of-7 總和 465 vs 478 ms）。比較 std_abs 的 BipartiteEdgeColoring：同一演算法，但表開 (L+R)×max(L,R) 且輸出 (L+R)² 矩陣，LC 規模需上百 GB；不支援重邊；翻路徑用遞迴。CF 600F 規模下快 3～14 倍，與 Vizing `bip` 同速。加入後仍 25 頁，最後一欄只剩幾行。
- **Vizing 拿掉 `bip`**（43 → 38 行，**介面改變**：`vizing(n, E)`，只用於簡單圖，Δ+1 色）：二分圖改用 Bipartite Edge Coloring。拿掉 `bip` 參數與 `+ !bip`、`!bip &&`，最後對應顏色不再需要處理重邊的 `nx` 串列（簡單圖每對點只有一個顏色）。對拍拿掉 bip 部分，通過。備用版 `2_Graph/Vizing_bipartite.cpp`（58 行，content.tex 註解掉，同樣隨機順序）：`vizing(n, E, L)`，`L > 0` 為二分圖（兩側 [0, L)、[L, n)，可重邊，Δ 色），同樣先打包成度數和 ≤ Δ 的群組並加上「c 在兩端都空就直接用」；LC 26/26 AC（最慢 0.265s）、長路徑輸入 ≤ 0.06s、原 Vizing 對拍改傳 `L` 後通過。書不夠放時用它取代 Vizing + Bipartite Edge Coloring（58 vs 38 + 34 行）。二分模式仍用 `mex` 指標（不是隨機選色），註解寫可證的 O(m (n + Δ))：路徑 ≤ 打包後點數 ≤ n，指標每次掃 ≤ Δ。
- **GraphMat 加速**（`MatroidIntersection.cpp`，18 → 30 行）：舊版每次 `ind` 都重建 DSU（O(m)），總共 O(r·m³)。改成 `build` 每輪 DFS 一次選中的森林，記下每點所在樹的根 `root` 與 `dfn`/`out`；`ind(x, y)`：y 兩端不同連通塊 → 可以；否則 x 必須在 y 兩端的樹上路徑上（x 的子端點子樹恰好含 y 的一端），O(1)。總共 O(r·m²)。V = 200、m = 2000：0.61s → 0.01s；V = 1000、m = 5000：54.6s → 0.68s，答案相同。對拍 3 000 組通過；拿掉「取 x 較深端點」的 `swap` 的變異會被抓到。仍 25 頁。
- **matroid_isect 的 BFS 改寫**（只改寫法，演算法不變）：佇列改成 `queue<int>`（原本 `vector` + 頭指標 `h` 是 Claude 寫的，不是本書習慣）；起點與終點在同一個迴圈算好（`sink[]`，每輪多 n 次 oracle 呼叫）；「只在 S 內外之間連邊」拆成一個 `continue`；拿掉 `break`；兩行註解寫出交換圖的邊與「取最短路」。對拍 3 000 組通過，V = 1000、m = 5000 答案相同。仍 25 頁。
- **擬陣介面 `ind(x, y)` 改名 `can_add(y, x = -1)`**（**介面改變**，行數不變）：「加入 y、移除 x 後是否獨立」；只加入 y 寫成 `can_add(y)`，不必再傳 -1。邊的規則兩種方向參數順序一致（`x -> y` 問 `m1.can_add(y, x)`，`y -> x` 問 `m2.can_add(y, x)`）。`ColorMat`、`GraphMat` 一起改；`matroid_isect` 的 `sel` 改名 `taken`、`pre` 改名 `from`；交換圖的邊抽成 `edge(u, v)` lambda（只判斷邊，不含 BFS 的「未拜訪」），改寫成帶權版時 Bellman-Ford 可直接沿用；`10_Theorem/Matroid.tex` 拿掉重複的介面說明（程式碼開頭已有），只留「xor basis 與連通性沒有現成 struct，自己寫 `build` 和 `can_add`」。對拍 3 000 組通過，仍 25 頁。
- **Matroid Intersection 改成帶權版**（**介面改變**：`matroid_isect(n, m1, m2, w, k = INT_MAX)`）：回傳大小 k（預設最大）中權重最大的共同獨立集；不帶權傳 `w = 0`。BFS 換成 SPFA，`d = (cost, #edges)`，元素成本 `taken ? w : -w`，取 `d` 最小的終點；`edge`、`from`、`sink`、`taken`、`can_add` 不變。平手時取邊數少的路徑是必要的：拿掉這個平手規則，對拍會得到不合法的集合。動機：NTU PK 2019 A（Cool Problem，恰好 k0、k1 條顏色 0、1 的最小生成樹）需要帶權，手改 BFS 容易漏掉平手規則。代價：不帶權時不能在第一個終點停下，V = 200、m = 2000 由 0.01s 變 1.4s，V = 1000、m = 5000 由 0.8s 變 43s（題目的 n 通常是數百）；函式後加兩行註解說明怎麼改回 BFS（只推未拜訪的點、取出第一個終點就停、不需要 `d`／`cost`）。對拍改成帶權、每個 k 都檢查；拿掉平手規則、改取最差終點、成本正負對調三種變異都會被抓到。仍 25 頁。
- **Bipartite Matching `cover()` 改用 `dis`**（51 → 45 行，介面不變）：不再另外 BFS，直接用 `matching()` 最後一次失敗的 `bfs()` 留下的 `dis`：覆蓋 = `dis[i] == -1` 的左點 + `mq[e] != l && dis[mq[e]] != -1` 的右點（未匹配右點明寫排除，不靠 `dis[l] = -1`）。2026-11-26 曾因依賴 `bfs()` 走完全部可達點而撤回，這次採用；以後改 `bfs()`（例如提早停）要一起改 `cover()`。對拍 30 000 組通過。
- **版面：BoundedFlow 移到 SW-mincut 前**（只改 `content.tex` 順序）：原本有三個標題落在欄底、程式從下一欄開始（4.8 Gomory Hu tree、PiCount、8.14 Half plane intersection）；這一個交換讓三個都消失，仍 25 頁。Gomory Hu 仍在 BoundedFlow（Dinic）之後。在 `\inputcode` 加 `\needspace` 一律避免會變 26 頁，不採用。
- **Gomory Hu tree 改用書上的 BoundedFlow**（11 → 11 行，**介面改變**）：舊版用 `MaxFlow Dinic`、`Dinic.reset()`、外部 `add_edge(u, v, w)` 與 `g[MAXN]`，都只在書外的 `Dinic.cpp`（content.tex 已註解掉）或要使用者自備。新版 `GomoryHu(BoundedFlow &f, int n)` 回傳 n − 1 條樹邊 `{u, v, cut}`；每次 maxflow 前把所有 `e.flow` 歸零（取代 `reset()`，所以不能有 lcap）；`g` 改成區域 vector，不需要 `MAXN`。無向邊要 `add_edge` 兩個方向。對拍改用 BoundedFlow（`N = 8 + 3`，BoundedFlow 用到 [0, n + 2]），6 000 組通過；拿掉歸零那行的變異會被抓到。多一行會變 26 頁，所以兩個宣告併成一行、回傳格式寫進開頭註解。
- **Bipartite Matching、Gomory Hu tree：`~x` / `!~x` 改成 `x != -1` / `x == -1`**：抄寫時漏掉 `~` 仍可編譯、答案悄悄錯；`g++ -O2` 兩種寫法產生相同指令（`cmp $-1`），沒有速度差。只改這次分支動到的兩個模板；其他模板（BoundedFlow、KM、ModMin、HPI 兩個、Mo's On Tree 等）維持原寫法。對拍通過，仍 25 頁。

## 2026-12-06
- **MinimumMeanCycle 註解**（20 → 23 行）：開頭註解改寫，`{p, q}` 為最小平均 p/q、gcd = 1、無環時 q = 0；權重可正可負；複雜度移到參數行。新增兩行「如何找出環」的提示：記錄每個 `d[k][v]` 的來源邊，從達到答案的 v（標 `// best v`）往回走 n 步，路徑上任一個環都是最佳（扣掉 μ 後無負環、該 n 步路徑是最短路，拿掉環不會更短，故環權重為 0）。DP 那行改成三行，不再把條件斷在中間。程式邏輯不變，對拍通過。完整可構造版本（另存 `par` 表）在 review 資料夾測過：20 200 組對拍、回傳的環都檢查過；稠密 n = 1000 約與原版同速，因題目少見只放提示。
- **sanitize_fixer 加說明**（6 → 10 行）：註明用途（新版 Linux ASLR 熵較高時，舊版 ASan 會一直印 `AddressSanitizer:DEADLYSIGNAL`）與用法 `./fix ./a.out [args]`（`execv` 不查 PATH，要寫 `./`），以及同效果的 `setarch -R ./a.out`。`<bits/stdc++.h>` 改成 `<unistd.h>`。本地測過：參數照傳、ASLR 關閉（每次位址相同）。
- **MinimumSteinerTree：Floyd 換成 Dijkstra**（63 → 51 行）：每個 mask 做完子集合併後，以所有 `dp[msk][j]` 為起點跑一次 Dijkstra（鄰接表 `g[N]`，邊 `(to, w, id)`），取代 Floyd 的 `dst`/`mid`/`eid` 三個 N×N 矩陣、`shortest_path()` 與 `path()`；鬆弛時直接記邊號 `eid[msk][i]`，`walk` 直接 push。介面不變（`init`、單向 `add_edge(u, v, w, id)`、`vcst`、`solve(ter)`、`ans`），`from` 的編碼不變（0 基底、`s > 0` 合併、`-j - 1` 從 j 來）。改名：`fr` → `from`；合併與 Dijkstra 都用 `if (ll v = …; v < d[i])` 的寫法。複雜度 O(V³ + V·3^T + V²·2^T)（舊註解漏了 Floyd 的 V³）→ O(V·3^T + 2^T (V + E) log(V + E))。速度：LC（n ≤ 100）0.092–0.105s → 0.111–0.115s；完全圖 n = 100、T = 12：105 → 154 ms；稀疏圖 n = 1000、m = 3000、T = 8：685 → 52 ms，T = 10：1306 → 239 ms；n = 2000、m = 6000、T = 8：7465 → 109 ms。對拍不用改，通過；Library Checker 24 筆 AC。
- **C3C4**：`template <class F>` 改成 `template <class Func>`（`F` 是巨集 `first`，原本因為兩處一致都被換掉才能編譯，但違反不用 `F`/`S`/`I` 當名字的規則）。對拍與 Library Checker Enumerate Triangles 重跑都過。
- **Vizing**：新版重交 CF 101933 G（Game Scheduling，K_{n,…,n} 的邊著色，≤ (m−1)n + 1 輪）AC；送出前本地檢查全部 241 組合法輸入（每輪無重複選手、同隊不對戰、每對恰一次、輪數上限）。`test by` 註記改成新版。這題輸入都是完全多部圖，對模板只算健全性檢查，主要依據仍是對拍與 Library Checker。
- **fac_no_p 改用區域 vector**（14 → 12 行）：全域 `prod[MAXP]` 每次呼叫都從頭重建，沒有跨呼叫重用，卻要使用者給 `MAXP` 且必須 `MAXP > p^k`（表填到 `prod[pk]`，`MAXP = p^k` 會越界一格）；改成 `vector<ll> prod(pk + 1, 1)`，不需要 `MAXP`。填表的 if/else 併成一行三元運算。「算什麼」的註解在最上面，複雜度在結尾。速度：每次呼叫約 1.3–4 ms（p^k ≈ 5e5–1e6）；三元運算對 p 的倍數也做一次 `% pk`，p = 2 時比 if/else 慢約 40%（1.5 → 2.0 ms），vector 本身與全域陣列差 ±15%，exLucas 每個質數冪只呼叫 3 次，可忽略。對拍拿掉 `MAXP` 後通過。
- **FWT 改成 vector 介面**（28 → 27 行，**介面改變**）：`fwt(vector<int> &a, bool inv)`（長度取 `a.size()`，同 `ntt(a, inv)`），`vector<int> subset_convolution(const vector<int> &a, const vector<int> &b)` 回傳結果，|a| = |b| = 2^L。拿掉全域 `const int N = 18`（會和選手自己的 `N` 衝突，且 L 上限 18）與 `f/g/h/ct` 全域陣列，改成區域 `vector f(L + 1, vector<int>(n))`，`ct` 改 `__builtin_popcount`；「需要 OR 版 fwt」寫在 `subset_convolution` 參數行的註解（原本是呼叫行尾的 `// OR`，容易和三選一的那行混淆），c 的定義以集合寫法放在 `return c;` 後（`c[S] = sum_{T subset S} a[T] * b[S \ T]`；書的字型沒有 ⊆，會印成方框）。速度相同（mod 998244353，L = 16/18/20：0.058/0.289/1.386s → 0.056/0.277/1.366s，單次呼叫也在雜訊內）；巢狀 vector 不慢，因為內層迴圈沿同一列走，每次呼叫只配置 3(L + 1) 次。對拍改成 vector 介面，檢查項目不變，通過。
- **KMP 改成 ckiseki 的形式**（16 → 19 行）：舊版全域 `fail[MAXN]` 因為 `// optimize` 那行其實是 Knuth 的 strong failure function，不是 border 陣列（`aaaa` 得到 `-1 -1 -1 -1 3`，border 應為 `-1 0 1 2 3`），`match` 雖然對，但陣列不能拿來算週期、KMP 自動機等。新版 `vector<int> kmp(const auto &s)` 回傳 0-base border 陣列 `fail[i]`（`s[0..i]` 的最長真 border，週期 `i + 1 - fail[i]`，同 KACTL `pi`、ckiseki `kmp`），`match(A, B)` 介面不變；不需要 `MAXN`；`const auto &` 所以 `vector<int>` 也能用；`while (k > 0 && …)` 明寫 0-base。名稱 `fail` 與 AC、PalTree 一致（多一行）。速度相同（|A| = 1e7：0.032/0.041/0.019s → 0.036/0.044/0.013s）。對拍加測 border 陣列與 `vector<int>`，5 個變異都會被抓到。
- **Dominator Tree 改成 SCC 風格**（52 → 42 行，**介面改變**）：`DominatorTree dt(n); dt.work(r);`，讀全域 `adj`（同 SCC／EBCC／VBCC），建構子配置所有陣列，不需要 `init`、`add_edge`、外部 `N`。對外只有 `idom[v]`（點編號；根與走不到的點為 0，用 `dfn[v] == 0` 區分走不到的點）；舊版公開的 `idom[]` 是 DFS 序、答案在 `tree[]`。DFS 序的 idom 改成 `work()` 內的區域變數 `dom`，最後一次轉成點編號；`tree` 拿掉，註解附建子節點列表的一行寫法。反向圖 `rG` 與 bucket `bkt` 也改成 `work()` 內的區域變數，`rG` 直接建在 DFS 序上（可達點的出邊一定指向可達點），去掉 `if (v = dfn[v])`；bucket 不再借用 `tree[]`。改名：`dominator_tree` → `DominatorTree`、`Time` → `dfcnt`、`tarjan` → `work`。演算法不變（`find(y, x)` 以 y ≤ x 停止、取代 LINK，與 ckiseki、ei1333 的顯式 LINK 等價）。新增對拍 `verify/stress/Graph/Dominator_Tree.cpp`（60 000 張圖 vs 窮舉），5 個變異都會被抓到；LC driver 改成填 `adj`、輸出 `idom[v] - 1`，AC。
- **Kuhn–Munkres 縮短**（52 → 44 行）：演算法不變（保留 bfs 版的提前結束，權重大量相同時遠快於 e-maxx Hungarian，所以不換成 Hungarian）。`add_edge` 改兩行寫法；`fill_n` 併行；求 `d` 用 `min`；更新 `hr`/`slk` 改成一行三元運算；n ≤ m 時每列一定配到，拿掉 `fl[i] != -1` 的檢查。對拍 20 000 組與 Library Checker 都過。
- **NTT 單位根表改成逐層連續**（33 → 29 行）：舊表 `w[i]` 是同一個 N 次單位根的冪，長度 L 的那層以步長 `N / L` 讀，小變換（Newton、Bostan–Mori 裡很多）每次都橫跨 4 MB 的表、cache miss。改成 `k = 2^u` 時 `w[k..2k)` 放 2k 次單位根的冪，每層讀連續一段。表大小、`N`、`struct NTT`、`ntt(a)`／`ntt(a, true)` 和輸出都不變（`Mul` 預設 `bound = N` 照舊）；butterfly 直接以半長 `k` 迴圈，`if (!inv) return;`。LC 單跑最大時間：exp 1.61 → 0.71s、pow 2.22 → 1.01s、kth term 3.22 → 1.39s、CompInv large 3.92 → 1.50s、inv 0.40 → 0.20s、convolution 0.26 → 0.19s。kactl 式重寫（lazy `static` 表、去掉 `N`）速度相同，但 `N` 仍是 `Mul` 的預設上限，不採用。N 的大小：令 P = 不小於最長多項式的 2 的冪，一般運算要 N ≥ 2P，`power_proj`／`CompInv` 要 N ≥ 4P。
- **Treap `interval` 修正**：第二次 `split2(b, b, c, r)` 取的是從 l 開始的 r 個元素（位置 [l, l + r − 1]），只有 l = 1 時正確；改成 `r - l + 1`。原本沒有測到：LC 只用 ordered set 的函式。新增本地對拍（含 `interval`）。
- **Vizing 改單表寫法**（55 → 43 行，kactl `EdgeColoring` 的演算法）：只留 `adj[u][c]`（u 用顏色 c 連到誰），不再同時維護 `G[u][v]`；不快取再特判 `X`，每條邊處理完只更新 3 個點（`fan[0]`、`u`、路徑終點）的空閒色 `mex`：從原本的值往後找、模 k 繞回（演算法只需要任一空閒色，不需要最小），最多 k 步（`bip` 時度數 Δ 的點沒有空閒色，不設上限會無窮迴圈）；不需要失敗重試（`--t`、`vst`）。`bip` 保留：二分圖時不建 fan，直接翻轉從 u 出發的 c/d 路徑（二分圖上不會走到 v），然後塗 d，只用 Δ 色。`bip` 支援重邊：Library Checker Bipartite Edge Coloring 有重邊，演算法本身在二分多重圖上仍正確，只有最後反查顏色要改成把邊歸到較小端點、每個鄰居一串顏色（`pos`/`nx`），速度不變。記憶體 O(nΔ)：LC 的 `worst`（一點度數 65535）會 MLE，舊版 `N = 105` 也跑不了。**介面改變**：`vizing(n, E, bip)` 回傳每條邊的顏色，0-base，顏色在 `[0, Δ]`（`bip`：`[0, Δ)`）；不再有 `N = 105` 上限，記憶體 O(nΔ)。最後反查顏色用每點一次 `pos[adj[u][c]] = c`，O(nΔ + m)（逐邊掃 `adj[u]` 是 O(mΔ)，n = 1000 時單這段 0.13s）；`loc` 移出迴圈只 `assign`。n = 104、密度 80% 的 300 張圖：一般圖舊 0.091s／新 0.065s，二分圖舊 0.034s／新 0.025s；n = 1000、密度 80%：一般圖舊 0.371s／新 0.111s，二分圖舊 0.134s／新 0.040s。若每次從 0 重掃 `mex`，n = 1000 一般圖要 386M 步（舊版 `X` 維護 290M），繞回寫法只要 2.3M 步；改成一維陣列沒有幫助。
- **exSAM 改線上版**（57 → 43 行）：不再先建 trie 再 BFS（`insert` + `build`），改成插入時直接處理「轉移已存在」：`extend(p, c)` 開頭 `if (next[p][c]) return split(p, c);`。`split(p, c)` 回傳 `next[p][c]` 或其 clone，兩種情況（轉移已存在、沿 suffix link 找到 q）共用；舊版 clone 時 `len[next[q][i]] ? next[q][i] : 0` 的特判跟著消失。root = 1、`link[root] = 0` 當哨兵，迴圈寫 `p &&`，不用 `link = -1`。**介面改變**：節點為 `[1, tot]`，沒有 `build()`，`CNUM` → `C`、`lenSorted` → `ord`（clone 的狀態仍叫 `clone`）、`init()` → `reset()`（建構子會呼叫）、`solve()` → `count()`；用法：對每個字串 `insert(s)`，再 `count()`，`cnt` 意義不變，`ord` 是依 `len` 排序（`count()` 後）。輸入是 trie 時依 BFS 序 `sam[v] = extend(sam[par], c)`，`cnt` 自己加。狀態數與舊版相同；5·10⁵ 字元 0.07s。比較過 std_abs 的 `SAM.cpp`：單字串 SAM，多個字串各呼叫一次 `build` 時 20 000 組中 9 546 組 `cnt` 錯、18 924 組有空狀態，不採用。新增本地對拍。
- **exSAM 加 `lcs(t)`**（43 → 54 行，隊友要求）：t 的子串中，出現在某個插入字串裡的最長長度（不是所有字串的公共子串）；沿 `next` 走，失配時沿 `link` 退並令 `l = len[v]`。量過頁數：加入前後都是 25 頁，剩餘空間從 100 行降到 90 行。
- **多邊形 ∩ 圓改 kactl `circlePoly`**（32 → 21 行）：`area_poly_circle` 改名 `polyCircleInter`（與 `circleInter`、`polyUnion` 一致），參數不變。舊版在格點／頂點恰在圓上的退化情況誤差約 1e-7（相對），新版約 1e-14（與 long double 比）；不用 `asin`／`acos`、全域 `PI`、`eps`。重複頂點時 `abs2(d) = 0` 產生 NaN，但 `max`／`min` 讓該邊貢獻 0。對拍改成與數值積分比（舊的參考解就是 kactl 本身）。
- **Minimum Enclosing Circle 加容許誤差**（行數不變）：三個 `abs(p - c) > r` 改成 `> r * E`，`E = 1 + 1e-8`（同 kactl）。舊版沒有容許誤差：座標到 1e9 且有重複點時，和 `p[i]` 相同的點會因捨入被判在圓外，接著 `circenter` 拿到兩個相同的點、`cross` 為 0，回傳 NaN。Library Checker 只有 |coord| ≤ 1e4 的整數，測不到。新增本地對拍（舊版會被抓到）。同一輪檢查：CircleCover 的對拍本來就含相同的圓；ClosestPair 有 Library Checker（|coord| ≤ 1e9、可重複點）。
- **minDistOfTwoConvex 修好**（不在書中，11 → 15 行）：`ConvexHullDist(A, B)` 用 Minkowski 差 A + (−B) 求兩凸包距離（原點在裡面就是 0，否則是原點到各邊的最短距離）。原本吃 `vector<pdd>`，但 Minkowski、`hull`、`PointInConvex` 都是 `pll`，編譯不過，也沒有任何測試。改成 `pll`，點到線段距離直接寫在迴圈裡（`PointSegDist` 只有 `pdd` 版）；Minkowski 的和會到 2 倍座標、`PointInConvex` 再取差相乘，所以 |coord| ≤ 5e8。新增對拍。
- **Convex hull 改成標準介面**（10 → 15 行，不在書中）：`void hull(vector<pll> &p)` 原地修改 → `vector<pll> hull(vector<pll> p)` 回傳凸包（kactl、ckiseki、std_abs、PCkomachi 都是這樣）。先 `sort` + `unique`，一個點直接回傳：舊版一個點回傳 `{}`、同一點重複回傳 `{p, p}`，現在都是 `{p}`，線段是 `{a, b}`，輸出一定是嚴格凸、逆時針、從最小點開始。改用索引堆疊 `h[s++] = q`／`s--`，每一輪記 `t = s + 2`（這一輪至少兩個點才彈），彈出條件 `s >= t && ori(...) <= 0` 寫得下一行；輪與輪之間的 `s--`、`reverse` 放在迴圈本體，不放在 `for` 的遞增部分。呼叫端：Minkowski `A = hull(A), B = hull(B)`；minMaxEnclosingRectangle 改成傳值、`dots = hull(dots)`（不再改到呼叫者的點）；兩個 Library Checker 的程式拿掉去重與特判；五個對拍拿掉「一個點時 hull 是空的」的補丁。七個對拍與 static_convex_hull、furthest_pair 都過。連帶修正：minMaxEnclosingRectangle 的凸包只有一個點時，迴圈從 `u = 1` 讀到 `dots[2]` 越界，`Min` 也因 0/0 留在 1e18，加 `if (n == 1) return pdd(0, 0);`（線段原本就對）；對拍改成含點、線段的輸入。lineHull 註明 `SZ(C) >= 3`：兩點時線沿著線段會回傳 `(0, -1)` 而不是 `(0, 0)`。
- **Minkowski Sum 不再重跑凸包**（13 → 15 行）：兩條邊平行（`c == 0`）時兩個指標一起前進，輸出本身就沒有三點共線，拿掉最後的 `hull(C)`（也去掉逗號運算式的 `return`）；不再另存邊向量 `s1`／`s2`。座標上限從 759 250 124 放寬到 1e9：舊版 `hull(C)` 的 cross 是和的差相乘（約 1.6e19，溢位），新版只算 A、B 各一條邊的 cross（≤ 4e18）。前進條件寫成對稱的 `di`／`dj` 兩行再一起加。`hull()` 的註解補上 p[0] 是最小點（兩個凸包要從同一個方向的極端點開始；`hull` 不在書中，比賽時自己寫）。**退化情況**：舊註解「凸包不可退化」其實是舊版的限制（線段輸入時約 15% 錯）；新版對線段、重複的點都正確，`hull()` 改成一個點回傳 `{p}` 之後（見上一條），前提只剩 A、B 非空；點 + 點回傳一個點。對拍改成 assert 退化情況（含只有一個點的輸入），參考解對單點回傳該點。指標走完的判斷（`j == m`、`i < n` 等）在凸包不退化時多餘，但保留以便閱讀。
- **De Bruijn 改成回傳 `vector`**（22 → 18 行）：`dbs.solve(C, N, K, out)` → `de_bruijn(c, n, k)`，不再有全域 `buf`、`MAXC`／`MAXN`。演算法相同（FKM），輸出長 n + k − 1、不足處補 0，k = cⁿ 時前 cⁿ 個是循環 de Bruijn 序列。時間 O(k + nc)：實測 c ≤ 26、n ≤ 40 時 dfs 呼叫數不超過 n + k − 1 + nc（輸出滿了之後每層仍跑完 c 個立即返回的呼叫）。**介面改變**。
- **字串自動機統一命名**（AC、PalTree、exSAM）：AC 的 trie 子節點 `ch`，PalTree 與 SAM 的轉移沿用 `next`；字母數 `C`（PalTree 仍固定 26，不需外部常數）、節點數 `tot`、`reset()` 由建構子呼叫、沿 link 累加 `cnt` 的函式叫 `count()`。連結沿用各自的課本名稱：AC 與 PalTree 是 `fail`，SAM 是 suffix link `link`。AC：`_id` → `tot`、`build_fail()` → `build()`，`insert`／`count` 改收 `const string &`。PalTree：`clear()` → `reset()`。行數不變；三題 Library Checker 與三個對拍重跑都過。
- `Maximum_Clique.cpp` 註解 `relabel: larger degree, smaller index` 改成 `relabel by degree, largest first`：`sort` 不穩定，同度數的點不保證小編號在前（只改註解）。
- `Minimum_Arborescence_fast.cpp`：`v[i] == -1` 改成 `v[i] < 0`，與下一行 `v[p] < 0` 一致（`v` 的負值只有 -1，行為不變；寫成 `== -1` 下一行會超過 61 欄）。
- **polyCircleInter 對拍加強**（模板不變）：數值積分只能驗到 1e-4，加上三種不需要積分的精確檢查：(1) 把蓋住圓的正方形切成 k×k 塊（隨機抖動，部分切成三角形、加共線點／重複點／零面積尖刺），各塊答案總和必須是 πr²（誤差 1e-9 r²，含座標 1e9、r = 1e-6 在座標 1e6 旁）；(2) 一條直線切圓，和精確弓形面積比（含幾乎相切）；(3) 平移、旋轉、換起點、反向、縮放 2^e 結果不變。相對誤差 1e-8 的變異（扇形或三角形面積乘 1 + 1e-8）舊測試抓不到、新測試抓得到。參考解的弓形公式要寫成 2 asin(√((r−h)/2r)) 與 (r−h)(r+h)，`acos(h / r)` 和 `r * r - h * h` 在幾乎相切時會失去所有精度（第一版就是參考解錯，模板對到 16 位）。

## 2026-12-05
- **Virtual Tree 改介面**（25 → 21 行）：舊版用全域 stack 建 `vG`，題目的程式要寫進 `solve()` 裡（`// do something`），之後還要 `reset`。改成 `virtual_tree(vs)` 回傳邊 `ed = {parent, child}`，演算法仍是單調 stack（每點一次 LCA、一次排序），沒有全域狀態、不需要外部 `N`；需要 `dfn[]`、`dep[]`、`LCA()`。邊的順序是子先於父（順著跑就是由下往上），根是 `ed.back().F`，`vs` 可以有重複。曾試過較短的「相鄰 LCA + 再排序」寫法（14 行，約 3k 次 LCA、兩次排序），n = 1e6、Σk = 2e6 實測：倍增 LCA 下最慢 3.04s vs stack 1.77s，樹剖 LCA 下 0.69s vs 0.47s，各種情況都慢 1.2–3 倍，所以留 stack 版。對拍改測回傳的邊（含重複點）、子先於父的順序與根；拿掉 `ed.pb(p, st.back())` 的變異會被抓到。新舊對比（n = 1e6、Σk = 2e6、去重的 key）：新版在 18 種情況都較快（倍增 LCA 為舊版的 0.37–0.97 倍時間，樹剖 0.26–0.74 倍），舊版 `vG` 的 `push_back` 與遞迴 `reset` 較慢；舊版在預設 8 MB stack 下深樹會因遞迴 `reset` 爆 stack，且 key 重複時會加自環 `vG[u] → u`、`reset` 無窮遞迴（路徑 1-2-3、key {3, 3, 1} 重現）。可測的 OJ：luogu P4103（n 1e6）、P2495、P3233，CF 613D。
- **PolyUnion 縮短**（37 → 30 行）：`rat()` 拿掉，改成邊內 lambda `t(P) = dot(P - A, B - A) / abs2(B - A)`（共線同向時等價，註解 `P = A + t (B - A)`）；開頭註解改成「area of union; polygons ccw, simple」；`continue` 併進 `for` 的條件；兩個 `emplace_back` 併成一行 `pb`；clamp 改用 `0.`；計數迴圈把 `cnt` 的累加併進 `if`。對拍 20 000 組通過；把重疊邊的 ±1 對調的變異會被抓到。速度與舊版相同（100–400 個多邊形、座標到 1e9，面積完全一致）。仍 25 頁。
- **NumberofMaximalClique 改 bitset**（39 → 21 行）：同樣是 Tomita pivot 的 Bron–Kerbosch，`some`/`none` 陣列改成 `bitset<N> P, X`；`init` 改建構子 `BronKerbosch bk(n)`。遞迴呼叫數與舊版完全相同（Moon–Moser n=48 都是 64 570 081 次）。開 popcnt 時：Moon–Moser n=48 舊 0.85s → 新 0.25s（N = 64）／0.43s（N = 128）；隨機 n=80 p=0.9 舊 0.87s → 0.38s；n=100 p=0.75 舊 0.13s → 0.05s。注意兩點，寫進註解：沒開 popcnt 時 `count()` 變成 `__popcountdi2` 函式呼叫；`N` 不是 64 的倍數（如 130，3 個 word）時最壞情況變 0.97s，比舊版慢。試過「X 中有點與 P 全相鄰就剪枝」：呼叫數完全不變（pivot 已經會選到它，C 為空）；在父節點略過葉子只快約 5%，沒採用。舊註解「n = 48 約 0.6s」重現不出來（今天 -O2 0.83–0.87s、-O3 0.74s）。
- **MinimumMeanCycle 改邊表**（30 → 20 行）：同樣是 Karp，改成 `minMeanCycle(n, E)`，`E` 為 `tuple<int, int, ll>` 邊表，O(nm) 時間、O(n²) 記憶體；權重可為任意正負（舊版因 `ta = 0` 起始與跳過 `ta == 0` 必須為正）；不需要全域 `road[N][N]`、`INF`、`init`。**介面改變**：無環回傳 `{0, 0}`（舊版 `{-1, -1}`）。n = 1000 稠密（m ≈ 63 萬）舊 0.47s／新 0.49s，稀疏（m ≈ 5000）舊 0.47s／新 0.007s。邊原本用 `array<ll, 3>`（24 bytes）稠密時 0.56–0.64s，改成 16 bytes 的 tuple 後與矩陣版相同（每輪都要讀過整個邊表，受記憶體頻寬限制）。不用具名 `struct E`，以免和 Minimum Arborescence 的 `struct E` 衝突。對拍加入負權；把內層 max 改成 min 的變異會被抓到。
- **Minimum Clique Cover → Chromatic Number**（30 → 28 行）：改成直接算色數（clique cover 對補圖呼叫）。**修 bug**：舊版 mod 2³²，n = 25 的 K13 + K6 + K6 回傳 14（應為 13）；改 mod 1e9+7。獨立集數改用 I(S) = I(S∖{v}) + I(S∖N[v]) 一次 O(2ⁿ)，並依 I(S) 的值合併後才做 k 次方（ei1333 的寫法）；n = 25 舊 0.49–0.77s → 新約 0.07s，記憶體 259 → 133 MB。新增 Library Checker `graph/chromatic_number`。Theorem 著色那條公式移進模板註解。
- **Maximum Clique Dyn → Maximum Clique**（53 → 36 行）：換成 BBMC（San Segundo）：顏色類整批用 bitset 求（取最小點、刪掉它與鄰居，重複），從最大顏色往回分支，`目前大小 + 顏色 ≤ 最佳` 就剪枝；開始時把點依度數由大到小重新編號（不重編號最多慢 12 倍，由小到大慢百倍以上），`sol` 會換回原編號。`init` 改建構子 `MaxClique mc(n)`。隨機圖：n = 150 密度 80%／90% 舊 0.14／0.34s → 新 0.04／0.11s，n = 200 密度 80% 1.5 → 0.42s、90% >30s → 14s，n = 250 密度 60% 0.15 → 0.04s；註解改成 fast when n <= 150。原本沒收進書的舊 `Maximum_Clique.cpp`（Bron–Kerbosch 版）被覆蓋。新增 Library Checker `graph/maximum_independent_set` driver（對補圖找最大團）。
- **Linear Equations 合併消去與正規化**（37 → 35 行）：主元列先除以主元，消去時倍數直接是 `-M[j][p]`，最後不必再正規化；`M[j][p]` 為 0 的列跳過，`k` 從主元行開始。一列輪到它時係數全為 0 就當場判斷無解（之後消去它的倍數都是 0，右邊不會再變）。`rank` 改名 `dim`（原本存的就是 m − 秩）；沒有主元的列不再寫進 `basis[k][m]`（原本值剛好是 0、陣列也夠大，所以沒出錯）。對 T 的要求不變（`+`、一元 `-`、`*`、`/`、`==`）。500×500 modint：滿秩 0.44 → 0.22s，秩 250 0.22 → 0.15s，秩 100 0.10 → 0.08s，90% 為 0 0.47 → 0.21s；Library Checker 0.515 → 0.265s。拿掉提前無解判斷的變異會被對拍抓到。
- **MainLorentz 改寫可讀性**（32 → 23 行）：演算法不變。改成對 `s` 的區間 `[L, R)` 遞迴，`main_lorentz(s, 0, |s|)` 呼叫，位置直接是全域的，不必傳位移 `sft`。Z 函數從 4 次減成 2 次：`Zalgo(v + '%' + u)`、`Zalgo(ru + '%' + rv)` 的第 `l` 與第 `n + 1 - l` 項就是兩種情況要的最長共同前綴／後綴，邊界剛好落在 `%` 上得 0，不需要原本防越界的 `get()`（因此要求 `%` 不在 `s` 中）。兩種情況（中點 `p + l` 在 `M` 之前或之後）共用 `add(l, c, x, y)`（對所有 i ∈ [c − x, c + y) 有 s[i] = s[i + l]）：起點範圍是 `[max(c - x, c - l, M - 2l + 1), min(c + y - l, c - 1)]`，`M - 2l + 1` 表示平方串跨過 `M`，取代原本的 `left` 旗標；原本的 `cntr` 迴圈與 `nu + 1 + nv - 1 - (cntr - nu)` 這類索引拿掉。外部陣列大小 `kN` 改名 `N`，和其他模版一致（一般的 `N` ≥ \|s\| 一定夠，所以註解不再寫大小）。`n == 1` 改 `n < 2`（空字串原本會無限遞迴）。新增本地對拍（每個平方串恰回報一次）。
- **Z-value 改回傳 vector**（9 → 9 行）：`make_z(s)` 填全域 `z[SIZE]` 改成 `vector<int> Zalgo(s)`（`z[0] = 0`），不再需要外部 `SIZE`。MainLorentz 呼叫的 `Zalgo(s)` 原本書上沒有、只靠 driver 補上，現在由 Z-value 提供；兩個 driver 與 MainLorentz 對拍都改成直接 include `Z-value.cpp`。
- **Manacher 改回傳 vector**（16 → 15 行）：全域 `z[SIZE]` 改成回傳 `z`（仿 ckiseki）：`z[i] - 1` 是以填充字串 `t = %s[0]%s[1]%...%` 的 `t[i]` 為中心的最長回文長度（`s[j]` 為 `i = 2j + 1`，`s[j]`、`s[j + 1]` 之間為 `i = 2j + 2`），取代原本 `z[2i + 1] / 2` 的「半徑」（`aba`、`abba` 都是 2）。不再需要外部 `SIZE`，也不再和 Z-value 的全域 `z` 撞名；字串可以含 `%`（填充字元只會和填充字元比較）。試過在函式內換成長度 2n − 1 的陣列：用 `pb` 慢約 4 ms，原地換又要處理空字串，所以直接回傳 `z`。新增本地對拍；拿掉 `r - i` 上限的變異會被抓到。
- **新增 Planar Five Coloring**（50 行；紙本只留介面註解，演算法說明在這裡）：反覆刪除度數 ≤ 4 的點，或度數 5 且有兩個不相鄰、度數都 ≤ 11 的鄰居的點（刪掉後把這兩個鄰居合併，倒序著色時共用顏色），O(n)。平面圖必有這種點（放電法：度數 ≥ 12 的點分 1/2 給每個度數 5 的鄰居）；卡住就回傳 `{}`，代表不是平面圖。不需要平面嵌入。鄰接表用 lazy deletion：讀取時才清掉死點。比較過另外三版（n = 3·10⁵ 的隨機堆疊三角剖分，最佳 5 次）：Kempe chain 版 0.315s（最壞 O(n²)）、隊友的任意合併 + `set` 版 0.654s、限制度數 ≤ 11 但用 `set` 的版本 0.388s，這版 0.096s。「不會卡住」靠佇列不變量，單看最後有沒有卡住抓不到漏推（刪掉 `touch` 推鄰居那行仍通過），所以對拍另外直接檢查不變量。另有 OJ 題：QOJ 23650 Homework Of Xenia（2025 ICPC Moscow Regional，把平面圖嵌入 ℝ¹⁰ 使每條邊等長，核心是 5 著色），隊友提交 3601720 AC。
- **Minimum Arborescence 內建 leftist heap，Mergeable Heap 移除**（dmst 45 行 + min_heap 40 行 → 54 行）：演算法不變，函式改名 `directedMST`。`min_heap` 只為這裡存在（`c0aca78`），所以把精簡的 leftist heap 收進模板，Mergeable Heap 從 content.tex 註解掉（檔案保留）。每條邊只推入一次，所以 heap 節點 i 就是邊 i：不需要 `push`/`top`/`empty`、不需要 info 欄位，`r[p] = h[p]` 直接是選中的邊。節點放在一個 `vector<Node>`（試過每欄位一個陣列：密集圖 n = 10³、m = 10⁶ 慢一倍，0.15s vs 0.07s，cache miss）。對 n = 2·10⁵、m = 10⁶：舊 0.15s、新 0.05s；n = 10³、m = 10⁶：舊 0.10s、新 0.08s；Library Checker 0.115s → 0.065s。其他簡化：開頭 7 行介面清單縮成一行，註明唯一隱含要求 `Union(x, y)` 讓 x 當根；縮環改成 ckiseki 的 `for (int q = pc++; p != q; p = src(r[p]))`；`v[root] = n` 省去還原時的 `i == root` 判斷；`src(i) = dsu.boss(e[i].s)`（不叫 `S`：會和 `#define S second` 撞）。選中的入邊陣列 `r` 改名 `in`（避免和 heap 節點的右子 `r` 混淆）；判空一律寫 `< 0`／`>= 0`，不混用 `~x`。試過用內建 path halving 陣列取代 DSU，可讀性較差，撤回。對拍新增 2 萬張 n ≤ 40 多重圖對 O(nm) Chu–Liu/Edmonds。注意：`directedMST` 裡 pop 前的 pushdown 其實多餘（剩下的整堆差同一個常數，縮環時 `add(h[p], -top)` 會抵消），但 struct 的 `pop` 保留它，維持獨立正確。

## 2026-11-26
- **Bipartite Matching `cover()`**：試過改用最後一次 `bfs()` 的 `dis`（−7 行，測試都過），撤回：會依賴 `bfs()` 的內部行為。記在 `docs/SPACE.md`。
- 新增 `docs/SPACE.md`：量過但還沒採用的省行方法與可拿出書的模板，下次超頁時用。
- **Sum of squares（兩平方）**：個數改寫成 $4\prod_{p \equiv 1}(e_p+1)$（舊的 $d_1 - d_3$ 註解保留）；加構造法：$c = r^{(p-1)/4}$ 找 $c^2 \equiv -1$，$a + bi = \gcd(p, c + i)$ 用 Gaussian gcd，$n$ 的所有解由質因數乘出。`gaussian_gcd` 原本用 `complex<ll>`，$p > 1.75 \cdot 10^9$ 時 `rnd` 的 $2c + r \approx 3p^2$ 溢位（不會結束）；改成檔內 `typedef complex<__int128_t> cpx;`、中間值用 `auto`，$p$ 到 $4 \cdot 10^{18}$ 都對，Lib-Checker 仍 AC。新增 `two_square_sum` driver（照理論那條做：Pollard–Rho 分解、`gaussian_gcd` 拆 $p \equiv 1$、乘出所有解），**AC** 38 筆。OGF／EGF 的子清單改成標題一行、規則一行，維持 25 頁。
- **Maximum Weight Matching 壓縮**（170 → 144 行；內部可讀性讓步，介面寫清楚）：開頭兩行註解寫介面（1-based、`add_edge` 需要 w > 0、`solve()` 只能呼叫一次、回傳 {weight, size}、`match[u]` 為 0 表示沒配）。`st`、`flo_from` 初值移到建構子；`add_edge` 順便記最大權重 `wm`；`E(e)` 直接用 `e.w`；`update_slk` 改 `upd(u, x)`（第三個參數一定是 `slk[x]`）；`q_push` 改 `push`、`split_flo` 改 `split`；`augment` 改成一個 for；`ALL` 巨集拿掉，改 `ranges::fill`／`ranges::find`；兩個逗號回傳改一般寫法；刪掉到不了的 `return false;`。`INF` 改 `INT_MAX`，UBSan 抓到原本 d 沒被限制時 `lab[u] += d` 溢位（driver 的 `INF = INT_MAX`），加一行用偶點的 `lab` 限制 d，回傳 false 的時機不變。Lib-Checker AC；新增對拍 `stress/Flow/Maximum_Weight_Matching.cpp`（30 000 組 n ≤ 12 vs 位元 DP；另在本機跑過 20 萬組 ASan + UBSan）。
- **Josephus** 從 Else 移到 Math（`6_Math/Josephus.cpp`，放在 Nim Product 後；對拍檔移到 `stress/Math/`）。加上 Matching 省的行，回到 25 頁。
- **Trigonometry**（Geometry and Calculus，放在 Derivatives/Integrals 前）：從 ideograph_advantage 的筆記挑容易記錯的：和差化積、積化和差、$\tan(\alpha+\beta)$、$a\cos x + b\sin x = r\cos(x-\phi)$、正切定理（原筆記括號有歧義，改寫成分式）、trig(atrig x) 的 3×3 表（使用者實際遇過、推導花時間；分式寫成 $x/\sqrt{\cdot}$ 讓每列一行高）。和角、倍角、sinh/cosh 太基本沒收。每條都用隨機數值驗過。維持 25 頁。
- `MAP.tsv` 的 fac_no_p 備註拿掉「需要 `mpow()`」（模板早已不用 `mpow`）。
- **對拍總數對帳**：「有本地對拍」改成從 `#include` 算（書中模版被至少一個 stress 檔用到），89 → 92。新增 `stress/Math/Gaussian_gcd.cpp`（之前表上寫的兩平方驗證只在本機跑過）；NTT、Polar_Angle_Sort 的列補上是經哪些測試驗的。寫測試時發現 `Gaussian_gcd.cpp` 的 `#define rnd` 沒 `#undef`，會蓋掉之後同名的兩參數函式（stress.h 的 `rnd()`；比賽中常見的隨機 `rnd(l, r)` 也會，而且照樣編得過、靜靜算錯），巨集改名 `GRND`（不加行）。

## 2026-11-25
- **PalTree 加 series link**：節點多 `diff`、`slink`，新增 `best(dp)` 回傳 $\min(dp[j] + 1, j)$（$s[j, n)$ 是回文），每次 `add()` 後都要呼叫，$O(\log n)$。最小回文分割（ICPC 2024 Seoul G）一行；CF 906E 在外面加偶數位置與免費步驟。新增 `stress/String/PalTree.cpp`（最小分割與 906E 都對暴力）。Library Checker Eertree 重跑 AC。`clear()`、`size()` 與註解壓短。
- **Theorems 拿掉 Palindromic suffixes 敘述**：程式已實作，改看 PalTree。
- **BoundedFlow 縮短**（80 → 67 行）：三參數 `add_edge` 改呼叫四參數版（下界 0 本來就一樣）、`dfs` 合併、`solve()` 清輔助點改成整個清空。對拍 30 000 組通過；20 000 點、20 萬邊計時與舊版相同。
- **`CCinter` 改名 `circleInter`**（和 `circleLine` 一致，也是 kactl 的名字）；CircleCover 註解寫明需要它、在哪個模板。
- 仍是 25 頁。
- **PalTree 改用隊友的寫法**：`best(dp)` 換成 `process(t)`（直接算最小回文分割），series link 在 `add()` 裡照定義算。修掉原稿三個問題：全形空白編譯失敗、`diff`/`slink` 未初始化（根 0 的 `diff` 會被比較）、用到契約外的 `INF`；dp 改成以前綴長度為索引，拿掉 `>= 0` 特判。節點改用預設成員初始化（56 行）。906E 等變形照 `process()` 的迴圈自己寫。Lib-Checker Eertree 重跑 AC。
- **BoundedFlow `dfs`**：拿掉 `return a, b;` 逗號回傳的寫法，改回 `dis[u] = -1; return 0;`；保留 `if (int df = dfs(...))`。
- **PalTree `add()`**：拿掉 `node &v` 參考，回到直接寫 `St[now]` 的五行版本（少 1 行）。

## 2026-11-24
- **新章 Theorems（第 10 章，放最後）**：所有純敘述的理論集中在一處，用粗體分組標籤（Graph、Combinatorics、Number Theory、Game Theory、String、Polynomial、Geometry and Calculus），不進目錄。檔案搬到 `10_Theorem/`：`6_Math/Theorem.tex` 拆成 `Graph`、`Combinatorics`、`NumberTheory`、`Geometry`（內容不變；Misère Nim 改放 Game）；`numbers.tex`、`Estimation.tex`、`Generating_function.tex`、`FWT_tips.tex`、`Newton.tex` 原樣搬過來。Euclidean Algorithms（floor sum 遞迴）、Flow Models、Simplex Construction、Mo's、Matroid、Segment Tree Beats 筆記留在程式碼旁。
- **新增敘述**（math-drafts 勾選的）：König、Tournaments、Colouring（$\chi \le k$ 的排容、弦圖 MCS）、Random walks；Game：Staircase、Moore's Nim$_k$、Wythoff、SJ 定理、Undirected vertex geography、Colon principle；String：borders、回文後綴的等差數列、DFA 接受字數是線性遞迴；Polynomial：power sums、Lagrange inversion、falling factorials、linear recurrences。
- **Newton's Method**：拿掉 inv/ln/exp/sqrt 表（Polynomial Operation 已實作），只留一般迭代式並加 $P = 1 + xP^2$ 例子。
- PDF 25 頁、最後一頁全滿；分組標籤原本 8 個會變 26 頁，Estimation 併入 Combinatorics 不另標。
- **hash.sh**：拿掉 `echo` 說明行；標題 Hash.sh 改成 Typo Check Hash。
- **typo_check.sh**：`1_Basic/hash.sh` 改名 `typo_check.sh`；刪掉沒用到的舊副本 `9_Else/hash.sh`。
- **Python**（`misc.py`）：加 `sys.stdin.readline`、`setrecursionlimit`、`set_int_max_str_digits(0)`（3.11+ 超過 4300 位的 int 轉字串會錯）、`pow(a, -1, m)`/`isqrt`/`comb`（3.8+）、Decimal 一般精度的 sqrt；註明 `MAX_PREC` 只能做精確的 `+ - *`，除法和 sqrt 會 `MemoryError`（已實測）。
- **Matroid Intersection**：演算法說明文字移出書（comment out，檔案保留），程式碼已涵蓋；之後換成擬陣定義與常見模型（待寫）。
- **Matroid**：`9_Else/Matroid.tex` 搬到 `10_Theorem/Matroid.tex`（Theorems 新增 Matroid 標籤），內容改寫成給沒學過的人看：三條公理、常見的擬陣（顏色上限、森林、線性獨立、刪邊後仍連通）、Matroid Intersection 的 `build`/`ind` 介面與兩個用法。
- **敘述修訂**（review-items.md 逐條確認）：Tournaments 拆三點（二分插入、Camion、king）；Landau 補「等號處即 SCC 切點」；Random walks 拿掉 commute time；Game 統一成「名稱（規則）⇒ 何時先手輸」；Periods、回文 series link 定義、DFA 的 DP 與 Aho–Corasick 避開 pattern 改寫；falling factorial 補定義；linear recurrences 拆兩點。
- **新增 Probability bounds**（Combinatorics）：Chernoff、reverse Markov、Paley–Zygmund。
- **Derivatives/Integrals**：拿掉 $\int \tan ax$、$\int x \sin ax$、erf、$\int x e^{ax}$。
- **Python**：`set_int_max_str_digits` 加 `hasattr` 保護（舊版直譯器沒有）、Decimal context 補 `Emin=MIN_EMIN`、加 Fraction 精確運算範例。
- **版面回到 25 頁**：CircleCover 改寫成函式（58 → 36 行，對拍 1 500 組通過）、Convexhull3D 縮短（66 → 59 行，介面不變，8 693 個凸包通過）、2D Convex hull 拿出書（10 行；Minkowski Sum、minMaxEnclosingRectangle 仍呼叫 `hull()`，比賽時要自己寫 Andrew）。
- **hull() 需求寫在呼叫端**：Minkowski Sum、minMaxEnclosingRectangle、TangentPointToHull 註明輸入／輸出是「凸包、逆時針、無三點共線」，2D Convex hull 不在書中也看得懂要寫什麼。
- **CircleCover**：註解補上複雜度 $O(n^2 \log n)$。

## 2027-01-01
- **新增書外備用 `MaximumSimpleGraphMatchingDSU.cpp`**（42 行，不進 PDF）：書中版本（36 行）每次縮 blossom 都用 `replace` 掃整個 `bl`，O(n)；這版把標籤合併改成標籤上的 DSU（`f[k] = B(ex[u])`，讀 `bl[v]` 一律經過 `B(v)`，`f` 跟著 `q` 長）。與書中版、舊 DSU 版（2026-12-30 以前，52 行）比較（答案皆相同）：
  - 稀疏隨機圖 n = 1e5、m = 3e5：舊 1.08s、書中 10.4s、這版 0.31s；完全圖 n = 1501：0.088s／0.277s／0.086s；三角形鏈 n = 6e4：0.465s／0.645s／0.087s。
  - 很多點必定沒配到時（不平衡二分圖，n = 3e4）：1.59s／2.00s／2.69s，這版最慢。三版都是每個沒配到的點重做一次 BFS，n = 1e5 時舊版 22s、書中版 27s。
  - Library Checker（n ≤ 500）三版都在 7ms 內。
