# 辺追加で更新する最小全域森

[説明書の目次](../index.md) · [コード](../../../Graph/incremental_minimum_spanning_forest.cpp)

辺を追加するたびに、採用辺の入れ替えと最小全域森の合計重みを求めます。

## 準備

先に [Link-Cut Tree](../Tree/link_cut_tree.md) を貼り付けます。

## 前提

0始まりの無向グラフで、辺の追加を処理します。負重みや多重辺にも対応します。自己ループは採用せず、重みが等しい既存辺を優先します。
隣接リストは両方向に同じ重みで登録し、頂点昇順・行内順のうち `u<v` の項目に辺番号を振ります。
`graph` の各辺を重み1とし、`Graph` では指定された重みを使います。保持領域は $O(N+1)$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `IncrementalMinimumSpanningForest msf(N)` | 孤立頂点から構築 | $O(N+1)$ |
| `IncrementalMinimumSpanningForest msf(g)` | `graph` / `Graph` の全辺を順に追加 | 償却 $O(N+M\log(N+2)+1)$ |
| `msf.add_edge(u,v,w=1)` | `ll` の除いた辺番号。別成分を結ぶなら `-1`、新辺を採用しないならその新辺の番号 | 償却 $O(\log(N+2))$ |
| `msf.components()` / `msf.total_weight()` | `int` の連結成分数 / `__int128` の重み合計 | $O(1)$ |
| `msf.edge_ids()` | 採用辺の `vector<ll>`。列の順序は未規定 | $O(N+1)$ |

## 使用例

```cpp
IncrementalMinimumSpanningForest msf(3);
msf.add_edge(0,1,7);msf.add_edge(1,2,4);
assert(msf.add_edge(0,2,2)==0 && msf.total_weight()==6);
```

## 関連問題

- [Library Checker — Incremental Minimum Spanning Forest](https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest)
- 辺追加後のMSTの重みを出力する例 [ABC355 F](https://atcoder.jp/contests/abc355/tasks/abc355_f?lang=ja)。
