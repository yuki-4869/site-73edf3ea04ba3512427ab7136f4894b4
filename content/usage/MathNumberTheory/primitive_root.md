# 素数法の最小原始根

[C++コード](../../../MathNumberTheory/primitive_root.cpp)

素数法の乗法群を生成する最小の整数を求めます。

## 前提条件

[Miller–Rabin・Pollard Rho](miller_rabin_pollard_rho.md) を先に貼り付けます。引数は `uint64_t` です。

## API

### primitive_root_prime

```cpp
std::optional<std::uint64_t> primitive_root_prime(std::uint64_t prime);
```

素数 $p$ が与えられたとき、位数が $p-1$ である剰余のうち最小の正整数を返します。`prime=2` のときは1、素数以外では `nullopt`。

**計算量**　素数判定に $O(\log p)$、素数の場合は $p-1$ の素因数分解と候補検査を行います。検査した候補数を $G$、相異なる素因数の個数を $K$ とすると、候補検査は $O(GK\log p)$。追加領域は $O(\log p)$。

## 計算方法

$p-1$ の各相異なる素因数 $q$ に対し、$g^{(p-1)/q}\not\equiv1\pmod p$ となる最小の候補 $g$ を探します。Pollard Rhoによる素因数分解の実行時間は乱数に依存します。

## 使用例

```cpp
auto g=primitive_root_prime(17);
assert(g&&*g==3&&!primitive_root_prime(15));
```

## 関連問題

- [Library Checker — Primitive Root](https://judge.yosupo.jp/problem/primitive_root)
