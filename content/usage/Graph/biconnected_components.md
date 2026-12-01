# 二重頂点連結成分・Block-Cut Tree

[説明書の目次](../index.md) · [コード](../../../Graph/biconnected_components.cpp)

無向グラフを頂点二重連結成分に分解し、元の頂点と成分を結ぶ森を作れます。

## 前提

頂点と辺は0始まりです。自己ループを除く多重辺を扱います。橋の両端は2頂点、孤立点は1頂点の成分になります。
隣接リストは無向辺を両方向に登録します。`Graph` の重みは使いません。辺番号は `u<v` の項目を頂点昇順、行内順で読んだ順です。
Block-Cut Treeは元の頂点 `0..N-1` と、成分ノード `N..N+K-1` を持ちます。関節点では同じ頂点が複数ブロックに接続します。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `biconnected_components(N,edges)` | `vector<pair<int,int>>` から `BiconnectedResult` | $O(N+M+1)$ |
| `biconnected_components(g)` | `graph` / `Graph` で分解 | $O(N+M+1)$ |
| `result.blocks` / `result.block_edges` | 成分順の頂点集合 / 辺番号集合 | 全走査 $O(N+M+1)$ |
| `result.edge_component` / `result.is_cut_vertex` | 辺番号ごとの成分番号 / 頂点ごとの関節点フラグ | 要素参照 $O(1)$ |
| `result.block_cut_tree()` | `graph` の成分接続森 | $O(N+M+1)$ |

## 使用例

```cpp
graph g={{1,2},{0,2},{0,1,3},{2}};
auto result=biconnected_components(g);
assert(result.blocks.size()==2 && result.is_cut_vertex[2]);
```

## 関連問題

- [Library Checker — Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components)
- Block-Cut Treeへの帰着例 [ARC153公式解説](https://atcoder.jp/contests/arc153/editorial/5524?lang=ja)。
