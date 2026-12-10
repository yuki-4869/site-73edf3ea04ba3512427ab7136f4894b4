# 点加算・長方形和

[説明書の目次](../index.md) · [コード](../../../Geometry/point_add_rectangle_sum.cpp)

疎な二次元平面で、登録点への加算と、軸平行な長方形内の重みの和を処理します。

## 前提

`X` は順序比較と等値比較ができる座標型、`W` は零値・加減算を持つ重み型です。既定はともに `ll`。将来加算する座標はすべて構築時に渡します。

## API

### コンストラクタ

```cpp
PointAddRectangleSum<X,W> rs(const std::vector<std::pair<X,X>>& points);
```

各登録点の初期重みは0です。同じ座標が登録列に複数あっても、1つの点に対する加算として管理します。登録長 $P$ に対し時間 $O(P\log P)$、領域 $O(P\log P)$。

### add

```cpp
void rs.add(const X& x, const X& y, const W& delta);
```

登録済みの $(x,y)$ の重みに `delta` を足します。同じ座標への複数回の加算は累積します。時間 $O(\log^2 P)$。

### sum

```cpp
W rs.sum(const X& xl, const X& yl, const X& xr, const X& yr) const;
```

半開矩形 `[xl,xr)×[yl,yr)` 中の総和を返します。境界自体が登録済みである必要はありません。$xl\le xr$、$yl\le yr$ とします。同じ端点で幅または高さが0なら0です。時間 $O(\log^2 P)$。

構築時に登録点を $y$ 座標順に処理し、各Fenwick木で使う圧縮座標を保存します。`add` は保存した位置を直接使います。

`sum` は左右の境界からFenwick木を同時にさかのぼり、共通のノードに達したら打ち切ります。各ノード内の上下の境界にも同じ処理を使い、とくに狭い矩形で共通部分の集計を減らします。

## 使用例

```cpp
PointAddRectangleSum<> rs(vp{{1,3},{4,2}});
rs.add(1,3,8);rs.add(4,2,6);
assert(rs.sum(0,0,4,5)==8);
```

## 関連問題

- [Library Checker — Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum)
- [Library Checker — Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum)
