# 任意の法での二項係数

[説明書の目次](../index.md) · [コード](../../../MathCombinatorics/binomial_mod.cpp)

法を固定して前計算し、素数・合成数どちらを法とする二項係数にも答えます。

## 準備

先に [拡張ユークリッド互除法](../MathNumberTheory/extended_euclid.md) を貼り付けます。

## 前提

正の `int` の法 $M$ を指定します。合成数と $M=1$ を扱えます。法はオブジェクトごとに保持します。

## API

### コンストラクタ / mod

```cpp
BinomialMod bc(int modulus);
int bc.mod() const;
```

法 `modulus` を素因数分解し、各素数冪の計算表を作ります。前計算の時間・領域はともに $O(M)$。`bc.mod()` は指定した法を $O(1)$ で返します。

### comb

```cpp
int bc.comb(ll n, ll k) const;
```

二項係数 $\binom{n}{k}$ の $M$ による剰余を `[0,M)` で返します。$n\ge0$。$k<0$ または $k>n$ なら0です。$M=1$ の答えも0です。

**計算量**　各素因数 $p$ について $n$ の $p$ 進桁数に比例するため、時間は $O(\sum_{p\mid M}\operatorname{digits}_{p}(n))$。$M=1$ や $k$ が範囲外の場合は $O(1)$。

法の素因数 $p$ の指数が1ならLucasの定理を使い、各桁の二項係数を掛けます。下側の桁が上側を超えた段で剰余0が確定します。指数が2以上の素数冪については階乗中の $p$ の指数と $p$ を除いた積を計算し、中国剰余定理で合成します。繰り返し使う法・素因数での商と剰余にはそれぞれの逆数を前計算します。

## 使用例

```cpp
BinomialMod bc(12);
assert(bc.comb(10,3)==0 && bc.comb(8,3)==8);
```

## 関連問題

- [Library Checker — Binomial Coefficient](https://judge.yosupo.jp/problem/binomial_coefficient)
- [Library Checker — Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod)
