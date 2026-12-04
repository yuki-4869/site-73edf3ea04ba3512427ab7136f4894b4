# 凸多角形の点位置判定

[説明書の目次](../index.md) · [コード](../../../Geometry/convex_polygon_location.cpp)

固定した凸多角形に対し、各点が内部・境界上・外部のどこにあるかを判定します。多角形を一度構築すれば、各クエリを頂点数について対数時間で処理できます。

## 型・前提

- 点は `pll`（`pair<ll,ll>`）で `(x,y)` を表し、点列には `vp`（`vector<pll>`）を使います。各座標は整数で、絶対値は $10^{18}$ 以下です。範囲外の座標を渡すとメッセージなしで停止します。
- 面積が正の多角形では、`border` に凸多角形の境界を時計回りか反時計回りに一周した順で渡します。辺の途中の点、連続した重複、末尾に繰り返した始点も受け付けます。任意の順の点集合から始めるときは、先に [凸包](convex_hull.md) で境界を求めます。
- すべての点が一直線上にある場合は順不同で渡せます。空、1点、退化した線分も扱います。入力列は0-indexedです。
- 外積は基本テンプレートの `LL = __int128` で計算します。2つの積の差の絶対値は高々 $8\times10^{36}$ で、符号付き128ビット整数に収まります。

## 構築方法

実装を基本テンプレートの共通定義の後、`main` の外に貼り付けます。使用する型エイリアスは `ll`、`LL`、`pll`、`vp` です。個別のincludeやACLの機能、ほかのライブラリの貼り付けは不要です。

## API

### コンストラクタ

```cpp
explicit ConvexPolygonLocation(vp border);
```

`border` を受け取り、固定した凸多角形の判定器を構築します。境界の重複や辺の途中の点を取り除き、内部で反時計回りの角だけを保持します。すべての点が一直線なら両端を保持します。引数は値渡しです。通常の変数をそのまま渡せば元の配列は変わりません。入力数を $N$ として、構築時間は $O(N)$、作業領域を含む領域は $O(N)$ です。

### locate

```cpp
enum class Location { Outside, Boundary, Inside };
Location locate(const pll& point) const;
```

点 `point` を判定し、`ConvexPolygonLocation::Location` のいずれかを返します。`Inside` は内部、`Boundary` は辺や頂点上、`Outside` は外部です。空なら常に `Outside` です。1点ならその点自身が、線分なら両端を含む線分上の点が `Boundary` です。

1クエリの時間は $O(\log(N+2))$、追加領域は $O(1)$ です。空・1点・線分では時間も $O(1)$ です。

## 使用例

```cpp
ConvexPolygonLocation polygon({{0,0},{2,0},{4,0},{4,4},{0,4},{0,0}});
using Location=ConvexPolygonLocation::Location;
assert(polygon.locate({2,2})==Location::Inside);
assert(polygon.locate({2,0})==Location::Boundary);
assert(polygon.locate({5,0})==Location::Outside);
```

点 `(5,0)` は底辺の延長上にあるので外部です。ABC296 G では、返り値をそれぞれ `IN`、`ON`、`OUT` に変換して出力します。

## アルゴリズム

隣接する3点の外積を見て、辺の途中にある点をまとめて除きます。残った角を反時計回りに並べ、先頭の角 $v_0$ から他の角へ線を引くと、多角形が扇状の三角形に分かれます。

まず点が辺 $v_0v_1$ と $v_0v_{M-1}$ の方向に挟まれているかを調べます。ここで $M$ は残った角の数です。二つの外側の方向のいずれかと一直線なら、辺の線分上かを別に調べます。厳密に挟まれていれば、角への方向が順に並ぶので、外積の符号を二分探索して隣り合う二つの角 $v_i,v_{i+1}$ を見つけます。最後に有向辺 $v_i\to v_{i+1}$ に対し、点が左なら内部、辺上なら境界、右なら外部です。扇を分ける内部の対角線上も内部に分類できます。

## 練習問題

[AtCoder ABC296 G — Polygon and Points](https://atcoder.jp/contests/abc296/tasks/abc296_g)
