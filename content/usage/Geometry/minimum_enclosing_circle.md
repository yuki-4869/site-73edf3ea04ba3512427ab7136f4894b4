# 最小包含円

[説明書の目次](../index.md) · [コード](../../../Geometry/minimum_enclosing_circle.cpp)

整数座標の点列をすべて含む最小の円を求め、円周上の点も判定できます。

## 前提

入力点は整数座標の `vp` です。各座標の絶対値は $10^9$ 以下とします。重複点と共線な点を含められます。

## API

### minimum_enclosing_circle

```cpp
EnclosingCircle minimum_enclosing_circle(
    vp points, std::uint64_t seed = std::random_device{}());
```

全点を含む半径最小の円を返します。`seed` を固定すると同じ入力の処理順を再現できます。入力は値渡しです。空入力の中心は $(0,0)$、半径は0です。

**計算量**　点数 $N$ として期待時間 $O(N)$、最悪時間 $O(N^3)$。入力コピーを含め領域 $O(N)$。

### EnclosingCircle

| メンバー・呼び出し | 内容 |
| --- | --- |
| `circle.x`、`circle.y`、`circle.radius` | 中心座標と半径。型は `long double` |
| `circle.contains(point)` | `bool`。円周上を含め、点が円に含まれるか |
| `circle.on_boundary(point)` | `bool`。点が円周上にあるか |

両判定の座標制約は入力点と同じで、各 $O(1)$。判定には内部の整数表現を使います。空入力で作った結果の判定は両方とも偽です。

入力点の座標範囲は構築の初めに一括で確認します。構築中の包含判定では、座標差の二乗和を64ビットで、円周との比較を128ビットで計算します。

## 使用例

```cpp
auto circle=minimum_enclosing_circle(vp{{0,0},{0,2},{2,0},{2,2}},4869);
assert(std::abs(circle.radius-std::sqrt(2.L))<1e-12L);
assert(circle.on_boundary({0,2}) && !circle.on_boundary({1,1}));
```

## 関連問題

- [Library Checker — Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle)
- 最小半径を求める例 [ABC151 F](https://atcoder.jp/contests/abc151/tasks/abc151_f)。
