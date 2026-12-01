# 一次式の剰余の最小値

[説明書の目次](../index.md) · [コード](../../../MathNumberTheory/min_mod_linear.cpp)

整数区間 $0\le x<N$ で、$(Ax+B)\bmod M$ の最小値を求めます。

## 前提

$n,m$ は正の `long long` です。$a,b$ には負数も指定できます。剰余は `[0,m)` に正規化します。

## API

### min_mod_linear

```cpp
ll min_mod_linear(ll n, ll m, ll a, ll b);
```

整数 $0\le x<n$ に対する $(ax+b)\bmod m$ の最小値を返します。`n=1` の場合は $b\bmod m$、`m=1` の場合は0です。

**計算量**　時間 $O(\log m)$、領域 $O(1)$。進行方向を必要に応じて反転し、剰余が折り返す位置を法の小さい問題へ帰着します。中間計算は128ビットです。

## 使用例

```cpp
assert(min_mod_linear(4,11,-3,7)==1);
```

## 関連問題

- [Library Checker — Min of Mod of Linear](https://judge.yosupo.jp/problem/min_of_mod_of_linear)
- 剰余最小化を応用する例 [ARC182 E](https://atcoder.jp/contests/arc182/editorial/10674)。
