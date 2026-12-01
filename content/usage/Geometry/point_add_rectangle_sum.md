# 点加算・長方形和

[説明書の目次](../index.md) · [コード](../../../Geometry/point_add_rectangle_sum.cpp)

疎な二次元平面で、登録点への加算と、軸平行な長方形内の重みの和を処理します。

## 前提

構築時には将来加算する点をすべて指定します。重複点を指定でき、初期重みはすべて零です。
照会の長方形は `[xl,xr) × [yl,yr)` で、境界を登録する必要はありません。
`X` は座標の順序を持つ型、`W` は零と加減算を持つ型です。各途中値は `W` に収めます。
前計算では $x$ のFenwick木の各ノードに必要な $y$ 座標だけを保持します。登録点数 $P$ に対し領域は $O(P\log(P+2)+1)$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `PointAddRectangleSum<X,W> rs(points)` | `vector<pair<X,X>>` で点を登録。既定は両型 `ll` | $O(P\log^2(P+2)+1)$ |
| `rs.add(x,y,delta)` | 登録済みの点の重みに `delta` を加算 | $O(\log^2(P+2))$ |
| `rs.sum(xl,yl,xr,yr)` | `W` の長方形和 | $O(\log^2(P+2))$ |

## 使用例

```cpp
PointAddRectangleSum<> rs(vp{{1,3},{4,2}});
rs.add(1,3,8);rs.add(4,2,6);
assert(rs.sum(0,0,4,5)==8);
```

## 関連問題

- [Library Checker — Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum)
- [Library Checker — Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum)
