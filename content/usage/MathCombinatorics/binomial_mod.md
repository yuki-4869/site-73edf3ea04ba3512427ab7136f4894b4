# 任意の法での二項係数

[説明書の目次](../index.md) · [コード](../../../MathCombinatorics/binomial_mod.cpp)

法を固定して前計算し、素数・合成数どちらを法とする二項係数にも答えます。

## 準備

先に [拡張ユークリッド互除法](../MathNumberTheory/extended_euclid.md) を貼り付けます。

## 前提

法 `M` は正の `int`、`n` は非負の `long long` です。`k<0` または `k>n` なら0を返します。法1のすべての答えも0です。
素数冪ごとに、素因数を除いた階乗と素因数の個数を別々に求め、中国剰余定理で答えを合成します。
前計算に法に比例する領域を使うので、法が小さく照会が多いときに使います。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `BinomialMod bc(M)` | 法を固定して前計算 | $O(M)$ 時間・領域 |
| `bc.mod()` | `int` の法 | $O(1)$ |
| `bc.comb(n,k)` | `int` の $\binom n k\bmod M$ | $O(1+\sum_{p\mid M}\log_p(n+2))$ |

## 使用例

```cpp
BinomialMod bc(12);
assert(bc.comb(10,3)==0 && bc.comb(8,3)==8);
```

## 関連問題

- [Library Checker — Binomial Coefficient](https://judge.yosupo.jp/problem/binomial_coefficient)
- [Library Checker — Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod)
