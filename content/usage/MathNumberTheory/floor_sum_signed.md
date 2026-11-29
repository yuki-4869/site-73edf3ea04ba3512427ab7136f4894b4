# 符号付き floor_sum

傾きと切片が負の場合にも使える整数の床関数和です。

## API

### floor_sum_signed

```cpp
inline __int128 floor_sum_signed(ll n,ll m,ll a,ll b);
```

`n` は項数、`m` は分母、`a` は傾き、`b` は切片です。$\sum_{i=0}^{n-1}\lfloor(ai+b)/m\rfloor$ を `__int128` で返します。分子が負でも床関数は負の無限大へ丸めるので、たとえば $\lfloor -1/5\rfloor=-1$ です。$n=0$ は0です。

**制約**

- $0\le n\le 2^{32}$、$m>0$。`a,b` は `long long` の全範囲。

傾きと切片を法の範囲に正規化し、商を結果へ加えながら互除法で縮約します。積和には128ビットを使い、64ビットに収まるときは64ビット除算を使います。

**計算量**　時間 $O(\log(m+1))$、領域 $O(1)$。

## 使用例

```cpp
auto ans=floor_sum_signed(4,5,-2,3);
if(ans!=-2)std::abort();
```

Library Checker の対応問題  [sum_of_floor_of_linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear)
