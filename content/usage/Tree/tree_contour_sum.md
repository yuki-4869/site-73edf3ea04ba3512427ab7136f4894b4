# 木上の距離範囲の頂点和

[説明書の目次](../index.md) · [コード](../../../Tree/tree_contour_sum.cpp)

木上で頂点値を加算し、指定頂点からの距離が指定範囲に入る頂点の合計を求めます。

## 準備

先に [重心分解](../Tree/centroid_decomposition.md) を貼り付けます。

## 前提

固定の無向木を使います。頂点は0始まりで、辺は両方向に登録します。`graph` の辺は長さ1、`Graph` の辺には両方向で同じ非負重みを指定します。距離は `long long` に収めます。`T` には零値と加減算が必要です。

## API

### コンストラクタ / size

```cpp
TreeContourSum<T> cs(const graph& g, const std::vector<T>& values = {});
TreeContourSum<T> cs(const Graph& g, const std::vector<T>& values = {});
int cs.size() const;
```

`values[v]` を各頂点の初期値とします。`values` が空なら全値0、空でなければ頂点数と長さを一致させます。構築時間は $O(N\log^2 N)$、領域は $O(N\log N)$。`size()` は頂点数を $O(1)$ で返します。

### add / sum

```cpp
void cs.add(int v, const T& delta);
T cs.sum(int v, ll l, ll r) const;
```

`add` は頂点 `v` の値へ `delta` を足します。`sum` は `v` からの距離が半開区間 `[l,r)` にある全頂点の値の総和を返します。`v` 自身の距離は0で、長さ0の辺で到達する頂点も距離0です。

**制約**　有効な頂点 `v` を指定し、$l\le r$。負の境界も使えます。$l=r$ なら和は0です。

**計算量**　各 $O(\log^2 N)$。重心分解上の祖先ごとに距離を保持し、重複寄与を引いて集計します。

各頂点が更新するFenwick木の位置を構築時に保存します。`add` では二分探索を省けますが、構築時に順位を求める時間と、頂点ごとに重心木の各祖先に対応する順位の保存領域が加わります。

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
