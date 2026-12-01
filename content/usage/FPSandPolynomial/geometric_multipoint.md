# 等比数列上の多点評価・補間

[C++コード](../../../FPSandPolynomial/geometric_multipoint.cpp)

点列 first・first×ratio・first×ratio²・… における多項式の値を一括評価し、値の列から係数を復元します。

## 前提条件

- 先に [形式的冪級数 FPS](fps.md) を貼り付けます。`mint` は法998244353、係数は次数の昇順です。`codecf` では `<atcoder/convolution>` を追加します。
- `ratio=0` の場合も最初の点は `first` です。評価は点の重複を許容します。補間は点が互いに異なる場合に限り、重複があれば `nullopt` です。
- NTTを使う場合は内部の畳み込みの出力長が $2^{23}$ 以下になるようにします。評価で高々 $2D+K-2$、補間で高々 $3K-2$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `geometric_multipoint_evaluation(f,first,ratio,K)` | `vmi`。 `FPS` を $K$ 個の点で評価 | $O((D+K)\log(D+K+2)+1)$ |
| `geometric_polynomial_interpolation(y,first,ratio)` | `optional<FPS>`。 $K$ 個の値から次数 $K-1$ 以下の多項式を復元。空入力なら空多項式 | $O(K\log(K+2)+1)$ |

## 計算方法

$D$ は係数列の長さです。評価では $r^{ij}$ を前後の係数と畳み込みの核に分解します。補間では点列の根を持つ多項式の係数と各点の微分値を計算し、Lagrange補間を同じ評価と畳み込みに帰着します。領域は評価 $O(D+K+1)$、補間 $O(K+1)$ です。

## 使用例

```cpp
FPS f={1,2,1};
auto y=geometric_multipoint_evaluation(f,1,2,3);
assert((y==vmi{4,9,25}));
auto restored=geometric_polynomial_interpolation(y,1,2);
assert(restored&&*restored==f);
```

## 関連問題

- [Library Checker — Multipoint Evaluation on Geometric Sequence](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence)
- [Library Checker — Polynomial Interpolation on Geometric Sequence](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence)
