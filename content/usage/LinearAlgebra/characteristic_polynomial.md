# 特性多項式

[C++コード](../../../LinearAlgebra/characteristic_polynomial.cpp)

正方行列Aの特性多項式 det(xI−A) を求めます。

## 前提条件

入力は $N$ 行 $N$ 列の正方行列です。`Field` は素数法modintなどの体で、行列要素の加減乗算と非零要素による除算を使います。

## API

### characteristic_polynomial

```cpp
template<class Field>
std::vector<Field> characteristic_polynomial(std::vector<std::vector<Field>> a);
```

$p(x)=\det(xI-A)$ の係数を、定数項から次数 $N$ の項まで並べます。`p[i]` が $x^i$ の係数で、`p[N]` は1です。サイズ0の行列は `{1}` を返します。入力は値渡しです。

**計算量**　時間 $O(N^3)$、領域 $O(N^2)$。

## 計算方法

特性多項式を保つ相似変換で上Hessenberg行列に変換し、左上の主部分行列を1行ずつ広げながら多項式を計算します。相似変換では列の更新を行ごとにまとめ、ACLの `static_modint` では積の剰余もまとめて取ります。

先頭主小行列の多項式を合成するとき、Hessenberg行列で対応する列の係数が0なら、多項式への加算を省きます。副対角の積の更新は続けるため、さらに上にある非零係数も取り込めます。

## 使用例

```cpp
vector<vmi> a={{1,2},{3,4}};
auto p=characteristic_polynomial(a);
assert((p==vmi{-2,-5,1}));
```

## 関連問題

- [Library Checker — Characteristic Polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial)
