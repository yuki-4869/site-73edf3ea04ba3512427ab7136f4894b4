# 一次式の剰余の最小値

[説明書の目次](../index.md) · [コード](../../../MathNumberTheory/min_mod_linear.cpp)

整数区間 $0\le x<N$ で、$(Ax+B)\bmod M$ の最小値を求めます。

## 前提

`n,m` は正の `long long` で、`a,b` は負値も指定できます。剰余を $[0,M)$ に揃えます。
剰余の列を必要なら逆順にし、折り返し直後の候補を次の小さい法の問題に移します。途中の積・和は128ビットで計算します。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `min_mod_linear(n,m,a,b)` | 最小値を `ll` で返す | $O(\log(M+1))$ 時間、$O(1)$ 領域 |

## 使用例

```cpp
assert(min_mod_linear(4,11,-3,7)==1);
```

## 関連問題

- [Library Checker — Min of Mod of Linear](https://judge.yosupo.jp/problem/min_of_mod_of_linear)
- 剰余最小化を応用する例 [ARC182 E](https://atcoder.jp/contests/arc182/editorial/10674)。
