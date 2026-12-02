# 素数の個数

[説明書の目次](../index.md) · [コード](../../../MathNumberTheory/prime_counting.cpp)

整数 $N$ 以下の素数の個数を、$N$ 要素の篩を確保せずに求めます。

## 前提

引数は `long long` です。$n$ 以下の素数の個数を求めます。

## API

### prime_counting

```cpp
ll prime_counting(ll n);
```

$2\le p\le n$ の素数 $p$ の個数 $\pi(n)$ を返します。$n<2$ なら0です。

**計算量**　時間 $O(N^{3/4})$、領域 $O(\sqrt N)$。異なる $\lfloor N/i\rfloor$ をまとめて管理し、素数の倍数を順に除きます。小さい床商の表では、同じ除算結果になる連続した添字をまとめて更新します。

## 使用例

```cpp
assert(prime_counting(100)==25);
```

## 関連問題

- [Library Checker — Counting Primes](https://judge.yosupo.jp/problem/counting_primes)
- 素数の組を上限付きで数える関連例 [ABC250 D](https://atcoder.jp/contests/abc250/tasks/abc250_d)。
