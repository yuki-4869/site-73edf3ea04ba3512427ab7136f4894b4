# 任意の法の行列式

[C++コード](../../../LinearAlgebra/matrix_det_arbitrary_mod.cpp)

合成数も含む任意の正の法で、整数行列の行列式を求めます。

## 前提条件

入力は `long long` の正方行列です。法は `1..LLONG_MAX`。負の成分と合成数の法を扱えます。

## API

### matrix_det_arbitrary_mod

```cpp
ll matrix_det_arbitrary_mod(vvl a, ll modulus);
```

$A$ の行列式を法 `modulus` で割った余りを `[0,modulus)` の整数で返します。サイズ0の行列の行列式は $1\bmod\mathit{modulus}$ です。法1の答えは0です。入力は値渡しです。

**計算量**　サイズ $N$、法 $P$ として時間 $O(N^3\log P)$、領域 $O(N^2)$。

## 計算方法

逆元の代わりにユークリッドの互除法と同じ商・剰余の行操作で三角化します。行の交換は行列式の符号を変えます。法が32ビット符号なし整数に収まるときは、積の剰余に事前計算した逆数を使います。大きい法では128ビット整数の剰余を使います。

## 使用例

```cpp
vvl a={{2,3},{4,-5}};
assert(matrix_det_arbitrary_mod(a,12)==2);
assert(matrix_det_arbitrary_mod({},12)==1);
```

## 関連問題

- [Library Checker — Determinant of Matrix (Arbitrary Mod)](https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod)
