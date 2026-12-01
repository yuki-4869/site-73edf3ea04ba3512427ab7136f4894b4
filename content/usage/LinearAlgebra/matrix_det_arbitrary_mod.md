# 任意の法の行列式

[C++コード](../../../LinearAlgebra/matrix_det_arbitrary_mod.cpp)

合成数も含む任意の正の法で、整数行列の行列式を求めます。

## 前提条件

入力は値渡しの正方行列 `vvl` です。成分は任意の `ll` で、法 `modulus` は正の `ll`。返り値は $[0,\mathrm{modulus})$ です。空行列は $1\bmod \mathrm{modulus}$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `matrix_det_arbitrary_mod(A,modulus)` | `ll`。行列式をmodulusで割った余り | $O(N^3\log(\mathrm{modulus}+1)+1)$ |

## 計算方法

各列をユークリッドの互除法と同じ商・剰余の消去で三角化します。逆元は使いません。法が大きい場合も、積を128ビット整数で処理します。領域は $O(N^2+1)$ です。

## 使用例

```cpp
vvl a={{2,3},{4,-5}};
assert(matrix_det_arbitrary_mod(a,12)==2);
assert(matrix_det_arbitrary_mod({},12)==1);
```

## 関連問題

- [Library Checker — Determinant of Matrix (Arbitrary Mod)](https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod)
