# 二重頂点連結成分・Block-Cut Tree

[説明書の目次](../index.md) · [コード](../../../Graph/biconnected_components.cpp)

無向グラフを頂点二重連結成分に分解し、元の頂点と成分を結ぶ森を作れます。

## 前提

頂点・辺は0始まりの無向グラフです。自己ループは使えません。平行辺と孤立点を扱えます。橋は両端2頂点のブロック、孤立点は1頂点のブロックになります。

## API

### biconnected_components

```cpp
BiconnectedResult biconnected_components(int n, const std::vector<std::pair<int,int>>& edges);
BiconnectedResult biconnected_components(const graph& g);
BiconnectedResult biconnected_components(const Graph& g);
```

頂点二重連結成分を求めます。辺列は各無向辺を1回登録し、辺番号は入力順です。隣接リストは各辺を両方向に登録し、`u<v` の項目を頂点順・行内順に読んだ順で辺番号を付けます。`Graph` の重みは使いません。時間・領域 $O(N+M)$。

### BiconnectedResult / block_cut_tree

| メンバー・呼び出し | 内容 |
| --- | --- |
| `result.blocks[i]` | ブロック `i` に含まれる頂点番号の列 |
| `result.block_edges[i]` | ブロック `i` に含まれる辺番号の列。孤立点のブロックは空 |
| `result.edge_component[e]` | 辺 `e` が属するブロック番号 |
| `result.is_cut_vertex[v]` | 頂点 `v` が関節点なら真 |
| `result.block_cut_tree()` | `graph`。元の頂点とブロックを結ぶ無向森 |

関節点は複数のブロックに属します。木の表現では元の頂点が `0..N-1`、ブロック `i` の頂点が `N+i` です。含まれる頂点とブロックの間に無向辺を張ります。森の構築は時間・領域 $O(N+M)$。

無向辺の両方向の項目を頂点ごとの連続範囲に格納し、DFSで走査する順序に沿って読み出します。

## 使用例

```cpp
graph g={{1,2},{0,2},{0,1,3},{2}};
auto result=biconnected_components(g);
assert(result.blocks.size()==2 && result.is_cut_vertex[2]);
```

## 関連問題

- [Library Checker — Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components)
- Block-Cut Treeへの帰着例 [ARC153公式解説](https://atcoder.jp/contests/arc153/editorial/5524?lang=ja)。
