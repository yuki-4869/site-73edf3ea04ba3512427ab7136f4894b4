# 全域木の数え上げ（行列木定理）

[説明書の目次](../index.md) · [コード](../../../Graph/spanning_tree_count.cpp)

無向グラフの全域木や、根を指定した有向全域木を行列式で数えます。

## 準備

先に [行列式・逆行列](../LinearAlgebra/matrix_det_inverse.md) を貼り付けます。

## 前提

`Field` は素数法modintなどの厳密な体で、既定は `mint` です。頂点は0始まりです。自己ループの寄与はなく、平行辺は別々に数えます。重みがある場合は、各全域木に含まれる辺の重みの積を求め、それらの総和を返します。

## API

### spanning_tree_count

| 呼び出し | 入力と重み |
| --- | --- |
| `spanning_tree_count<Field>(N,edges,root,direction)` | `vp` の `{u,v}`。各辺の重み1 |
| `spanning_tree_count<Field>(N,edges,root,direction)` | `vector<tu>` の `{u,v,w}`。指定重み |
| `spanning_tree_count<Field>(g,root,direction)` | `graph`。各辺の重み1 |
| `spanning_tree_count<Field>(g,root,direction)` | `Graph`。`{行き先,重み}` |

戻り値は `Field` です。`root` の既定は0、`direction` の既定は `SpanningTreeDirection::undirected` です。$N>0$ のとき `root` は有効な頂点とします。全域木がない場合は0で、空グラフの答えは1です。

### SpanningTreeDirection

| 値 | 数える全域木 |
| --- | --- |
| `undirected` | 無向全域木。無向隣接リストは辺を両方向に登録する |
| `away_from_root` | 根から全頂点に有向辺をたどって到達できる木 |
| `toward_root` | 全頂点から有向辺をたどって根に到達できる木 |

**計算量**　辺数 $M$ として各入力形式で時間 $O(N^3+M)$、追加領域 $O(N^2)$。行列木定理に従い、方向に応じたラプラシアンから根の行・列を除いて行列式を求めます。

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
