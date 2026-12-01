# 木上の距離範囲の頂点和

[説明書の目次](../index.md) · [コード](../../../Tree/tree_contour_sum.cpp)

木上で頂点値を加算し、指定頂点からの距離が指定範囲に入る頂点の合計を求めます。

## 準備

先に [重心分解](../Tree/centroid_decomposition.md) を貼り付けます。

## 前提

0始まりの無向木で、辺は両方向に同じ重みで登録します。`graph` は辺の長さ1、`Graph` は非負の辺重みです。
距離は `long long` に収めます。自身の距離は0で、照会の距離範囲は半開です。
初期値を省略または空にすると全頂点0、指定する場合は頂点数と同じ長さです。
重心分解の各祖先で全体と同じ枝の部分和を管理します。零と加減算を持つ `T` を選び、途中の値も型に収めます。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `TreeContourSum<T> cs(g,values={})` | `graph` / `Graph` の木を前計算 | $O(N\log^2(N+2)+1)$ 時間、$O(N\log(N+2)+1)$ 領域 |
| `cs.size()` | `int` の頂点数 | $O(1)$ |
| `cs.add(v,delta)` | 頂点 `v` の値を加算 | $O(\log^2(N+2))$ |
| `cs.sum(v,l,r)` | `T` の距離 $[l,r)$ の頂点値の和 | $O(\log^2(N+2))$ |

## 使用例

```cpp
graph g={{1},{0,2},{1}};
TreeContourSum<> cs(g,{3,5,7});
assert(cs.sum(0,1,3)==12);
cs.add(2,4);
assert(cs.sum(1,1,2)==14);
```

## 関連問題

- [Library Checker — Vertex Add Range Contour Sum on Tree](https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree)
