# 冪塔の剰余

[説明書の目次](../index.md) · [コード](../../../MathNumberTheory/tetration_mod.cpp)

同じ底を積み重ねた冪塔の剰余を、底と法が互いに素でない場合も求めます。

## 準備

先に [素数判定・Pollard Rho](../MathNumberTheory/miller_rabin_pollard_rho.md) を貼り付けます。

## 前提

引数・返り値は `uint64_t`、法 `m` は正です。高さ0の冪塔は1とします。
$0^0=1$ で、底0は偶数の高さで1、奇数の高さで0です。
Eulerの $\varphi$ で法を小さくし、指数が $\varphi(m)$ 以上になったかを別に判定します。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `tetration_mod(a,h,m)` | 底 `a`、高さ `h` の冪塔の法 `m` での剰余 | 各段の素因数分解時間の和と $O(\log^2(m+1))$。追加領域 $O(\log(m+1))$ |

## 使用例

```cpp
assert(tetration_mod(2,4,1000)==536);
assert(tetration_mod(0,2,8)==1);
```

## 関連問題

- [Library Checker — Tetration Mod](https://judge.yosupo.jp/problem/tetration_mod)
- 指数が冪で与えられる関連例 [ABC228 E](https://atcoder.jp/contests/abc228/tasks/abc228_e)。同問は指数の底も別に指定します。
