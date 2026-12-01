# 素数法の最小原始根

[C++コード](../../../MathNumberTheory/primitive_root.cpp)

素数法の乗法群を生成する最小の整数を求めます。

## 前提条件

先に [Miller–Rabin・Pollard Rho](miller_rabin_pollard_rho.md) を貼ります。入力は `uint64_t`。2では1を返し、素数でない入力は `nullopt` です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `primitive_root_prime(p)` | `optional<uint64_t>`。素数 $p$ の最小原始根、または `nullopt` | 下記 |

## 計算方法

$p-1$ を素因数分解し、候補 $g$ について相異なる素因数 $q$ それぞれで $g^{(p-1)/q}\ne1\pmod p$ を確認します。素因数分解は乱択で、候補数 $G$、相異なる素因数数 $K$ に対して分解後は $O(GK\log p)$ 時間です。追加領域は $O(\log p+1)$ です。

## 使用例

```cpp
auto g=primitive_root_prime(17);
assert(g&&*g==3&&!primitive_root_prime(15));
```

## 関連問題

- [Library Checker — Primitive Root](https://judge.yosupo.jp/problem/primitive_root)
