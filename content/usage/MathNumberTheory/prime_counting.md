# 素数の個数

[説明書の目次](../index.md) · [コード](../../../MathNumberTheory/prime_counting.cpp)

整数 $N$ 以下の素数の個数を、$N$ 要素の篩を確保せずに求めます。

## 前提

`n` は `long long` で、2未満は0を返します。領域は $O(\sqrt{N+1})$ です。
異なる床商 $\lfloor N/i\rfloor$ をまとめ、素数 $p$ を最小の素因数とする数を順に取り除きます。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `prime_counting(n)` | `ll` の $N$ 以下の素数の個数 | $O(N^{3/4}+1)$ 時間、$O(\sqrt{N+1})$ 領域 |

## 使用例

```cpp
assert(prime_counting(100)==25);
```

## 関連問題

- [Library Checker — Counting Primes](https://judge.yosupo.jp/problem/counting_primes)
- 素数の組を上限付きで数える関連例 [ABC250 D](https://atcoder.jp/contests/abc250/tasks/abc250_d)。
