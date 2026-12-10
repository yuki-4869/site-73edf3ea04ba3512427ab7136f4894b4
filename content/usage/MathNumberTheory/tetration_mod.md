# 冪塔の剰余

[説明書の目次](../index.md) · [コード](../../../MathNumberTheory/tetration_mod.cpp)

同じ底を積み重ねた冪塔の剰余を、底と法が互いに素でない場合も求めます。

## 準備

先に [素数判定・Pollard Rho](../MathNumberTheory/miller_rabin_pollard_rho.md) を貼り付けます。

## 前提

底・高さ・法は `uint64_t` です。法 $m$ は正です。高さ0を1とし、冪塔を $T_0=1$、$T_{j+1}=a^{T_j}$ で定めます。$0^0=1$ とします。

## API

### tetration_mod

```cpp
std::uint64_t tetration_mod(std::uint64_t a,
                           std::uint64_t height, std::uint64_t modulus);
```

$T_{\mathit{height}}\bmod m$ を `[0,m)` で返します。底と法が互いに素である必要はありません。底0では偶数の高さで1、奇数で0の塔になり、その値を法で割った余りが答えです。

**計算量**　オイラーの $\varphi$ で法を縮める各段の素因数分解時間の和に $O(\log^2 m)$ を加えます。追加領域 $O(\log m)$。

法が2の冪の場合はオイラーの関数 $\varphi(m)=m/2$ を直接使います。底と法が互いに素なら指数補正は不要です。補正する場合も、補正後の指数が `uint64_t` に収まるときは1回の冪乗で処理します。

底が2以上のとき、高さ2は底をそのまま指数とする剰余累乗で求めます。高さが正で底の剰余が0または1ならその値で確定します。いずれの場合もその段の法の素因数分解を省けます。

## 使用例

```cpp
assert(tetration_mod(2,4,1000)==536);
assert(tetration_mod(0,2,8)==1);
```

## 関連問題

- [Library Checker — Tetration Mod](https://judge.yosupo.jp/problem/tetration_mod)
- 指数が冪で与えられる関連例 [ABC228 E](https://atcoder.jp/contests/abc228/tasks/abc228_e)。同問は指数の底も別に指定します。
