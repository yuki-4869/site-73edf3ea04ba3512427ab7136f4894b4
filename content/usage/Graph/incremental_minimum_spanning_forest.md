# 辺追加で更新する最小全域森

[説明書の目次](../index.md) · [コード](../../../Graph/incremental_minimum_spanning_forest.cpp)

辺を追加するたびに、採用辺の入れ替えと最小全域森の合計重みを求めます。

## 準備

先に [Link-Cut Tree](../Tree/link_cut_tree.md) を貼り付けます。

## 前提

頂点番号と追加辺の番号は0始まりです。無向辺を追加しながら、各連結成分の最小全域木を合わせた森を管理します。負の重み、平行辺、自己ループを追加できます。

## API

### コンストラクタ

| 呼び出し | 初期状態 | 計算量 |
| --- | --- | --- |
| `IncrementalMinimumSpanningForest msf(N)` | 孤立頂点 `N` 個 | $O(N)$ |
| `IncrementalMinimumSpanningForest msf(g)` | `graph` / `Graph` の初期辺を順に追加 | 償却 $O(N+M\log N)$ |

隣接リストでは辺を両方向に同じ重みで登録します。`graph` の各辺は重み1です。頂点順・行内順に `u<v` の項目だけを追加し、自己ループの項目は辺番号を持ちません。保持領域 $O(N)$。

### add_edge

```cpp
ll msf.add_edge(int u, int v, ll weight = 1);
```

追加順に新しい辺番号を付けます。戻り値は次のいずれかです。

| 場合 | 戻り値 |
| --- | --- |
| 別成分を結び、新しい辺を採用する | `-1` |
| 同じ成分内で、新しい辺が木上の最大重みより軽い | 森から外した既存辺の番号 |
| 自己ループ、または既存辺を残す方が軽いか同じ重み | 今回の辺番号 |

両端は有効な頂点とします。時間は償却 $O(\log N)$。同重みの場合は既存の辺を残します。

### total_weight / components / edge_ids

| 呼び出し | 返り値 | 計算量 |
| --- | --- | --- |
| `msf.total_weight()` | `__int128`。現在の最小全域森の重み | $O(1)$ |
| `msf.components()` | `int`。孤立頂点も含む連結成分数 | $O(1)$ |
| `msf.edge_ids()` | `vector<ll>`。採用中の辺番号。番号順は保証しない | $O(N)$ |

## 使用例

```cpp
IncrementalMinimumSpanningForest msf(3);
msf.add_edge(0,1,7);msf.add_edge(1,2,4);
assert(msf.add_edge(0,2,2)==0 && msf.total_weight()==6);
assert(msf.add_edge(0,1,9)==3 && msf.total_weight()==6);
assert(msf.components()==1 && msf.edge_ids().size()==2);
```

## 関連問題

- [Library Checker — Incremental Minimum Spanning Forest](https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest)
- 辺追加後のMSTの重みを出力する例 [ABC355 F](https://atcoder.jp/contests/abc355/tasks/abc355_f?lang=ja)。
