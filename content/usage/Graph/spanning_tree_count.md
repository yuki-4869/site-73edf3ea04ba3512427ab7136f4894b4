# 全域木の数え上げ（行列木定理）

[説明書の目次](../index.md) · [コード](../../../Graph/spanning_tree_count.cpp)

無向グラフの全域木や、根を指定した有向全域木を行列式で数えます。

## 準備

先に [行列式・逆行列](../LinearAlgebra/matrix_det_inverse.md) を貼り付けます。

## 前提

頂点は0始まりです。多重辺を区別し、自己ループは省きます。空グラフは1を返します。
`SpanningTreeDirection` は `undirected`、根から全頂点への `away_from_root`、全頂点から根への `toward_root` の3通りです。
重み付き入力では各全域木について辺重みの積を取り、全体の和を返します。重みなしの各辺は1です。
無向の隣接リストは両方向の辺を登録します。有向では各項目をその向きの辺として扱います。
`Field` は逆元を持つ厳密な体です。既定は `mint` で、`codecf` では既存の `<atcoder/modint>` を使います。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `spanning_tree_count<Field>(N,edges,root=0,direction=undirected)` | `vp` の辺、または `vector<tu>` の重み付き辺から `Field` の答え | $O(N^3+M+1)$ |
| `spanning_tree_count<Field>(g,root=0,direction=undirected)` | `graph` / `Graph` で同じ操作 | $O(N^3+M+1)$ 時間、どちらも追加領域 $O(N^2+1)$ |

## 使用例

```cpp
graph g={{1,2},{0,2},{0,1}};
assert(spanning_tree_count(g)==3);
vp directed={{0,1},{0,2},{1,2}};
assert(spanning_tree_count(3,directed,0,SpanningTreeDirection::away_from_root)==2);
```

## 関連問題

- [Library Checker — Counting Spanning Trees (Undirected)](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected)
- [Library Checker — Counting Spanning Trees (Directed)](https://judge.yosupo.jp/problem/counting_spanning_tree_directed)
- 有向の行列木定理を使う関連例 [ABC336の解説](https://atcoder.jp/contests/abc336/editorial/9283)。
