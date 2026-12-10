# Pickの定理・多角形内の格子点

[実装](../../../Geometry/pick_lattice_points.cpp)

格子多角形の面積の2倍、境界の格子点数、内部の格子点数を整数で求めます。

## 前提・制約

面積が正で、穴のない単純な格子多角形を扱います。非凸でも使用できます。頂点は vp に境界順で入れ、向きは時計回り・反時計回りのどちらでも構いません。始点を最後に繰り返しても使えます。座標の絶対値は $10^{14}$ 以下、頂点数は3以上 INT_MAX 以下。自己交差や穴の有無は検査しません。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `pick_lattice_points(poly)` | PickLatticePoints。LL 型の twice_area（面積の2倍）、interior、boundary を持つ。 | 時間 $O(N\log(C+2))$、追加領域 $O(1)$ |

## アルゴリズム

靴紐公式の絶対値で面積の2倍 $A_2$ を計算します。境界の格子点数 $B$ は各辺について $\gcd(|\Delta x|,|\Delta y|)$ を足した値です。端点の重複を避けるため、各辺で始点を含め終点を除きます。Pickの定理より内部点数は $(A_2-B+2)/2$。$C$ は座標の絶対値の最大です。

## 使用例

```cpp
vp rect={{0,0},{3,0},{3,2},{0,2}};
auto [twice_area,interior,boundary]=pick_lattice_points(rect);
assert(twice_area==12&&interior==2&&boundary==10);
```

## 練習問題

[CSES — Polygon Lattice Points](https://cses.fi/problemset/task/2193)

## 参考

- [maspypy/library — geo/pick_formula.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/geo/pick_formula.hpp)
