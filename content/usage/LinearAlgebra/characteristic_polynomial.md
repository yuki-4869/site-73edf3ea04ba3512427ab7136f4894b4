# 特性多項式

[C++コード](../../../LinearAlgebra/characteristic_polynomial.cpp)

正方行列Aの特性多項式 det(xI−A) を求めます。

## 前提条件

`Field` は素数法modintなどの体です。入力は値渡しの `vector<vector<Field>>`。戻り値は次数の昇順で、$N\times N$ なら長さ $N+1$、最高次係数は1です。空行列の結果は `{1}` です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `characteristic_polynomial(A)` | `vector<Field>`。特性多項式の係数列 | $O(N^3+1)$ |

## 計算方法

相似変換で上Hessenberg行列にしてから、左上の各主部分行列の特性多項式を漸化式で求めます。領域は $O(N^2+1)$ です。

## 使用例

```cpp
vector<vmi> a={{1,2},{3,4}};
auto p=characteristic_polynomial(a);
assert((p==vmi{-2,-5,1}));
```

## 関連問題

- [Library Checker — Characteristic Polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial)
