# 最小包含円

[説明書の目次](../index.md) · [コード](../../../Geometry/minimum_enclosing_circle.cpp)

整数座標の点列をすべて含む最小の円を求め、円周上の点も判定できます。

## 前提

入力と照会の座標は整数で、各成分の絶対値を $10^9$ 以下にします。点の重複や共線を扱えます。
円の内部・円周判定は整数で厳密に行い、中心と半径は `long double` の近似値で返します。
空入力では中心 $(0,0)$、半径 $0$ を返し、二つの判定はともに偽になります。
入力順を乱択で混ぜます。`seed` を渡すと同じ順序を再現できます。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `minimum_enclosing_circle(points,seed=random_device{}())` | `vp` を受け取り `EnclosingCircle` を返す | 期待 $O(N+1)$、最悪 $O(N^3+1)$、入力コピー含め $O(N+1)$ 領域 |
| `circle.x` / `circle.y` / `circle.radius` | `long double` の中心座標と半径 | $O(1)$ |
| `circle.contains(point)` | 円周を含んだ包含判定を `bool` で返す | $O(1)$ |
| `circle.on_boundary(point)` | 円周上かを `bool` で返す | $O(1)$ |

## 使用例

```cpp
auto circle=minimum_enclosing_circle(vp{{0,0},{0,2},{2,0},{2,2}},4869);
assert(std::abs(circle.radius-std::sqrt(2.L))<1e-12L);
assert(circle.on_boundary({0,2}) && !circle.on_boundary({1,1}));
```

## 関連問題

- [Library Checker — Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle)
- 最小半径を求める例 [ABC151 F](https://atcoder.jp/contests/abc151/tasks/abc151_f)。
