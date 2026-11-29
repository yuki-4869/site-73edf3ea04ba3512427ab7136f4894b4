# 符号付き floor_sum

## API

`floor_sum_signed(n,m,a,b)` は $\sum_{i=0}^{n-1}\lfloor(ai+b)/m\rfloor$ を `__int128` で返します。各引数は `long long`、$0\le n\le2^{32}$、$m>0$。負の $a,b$ に対応し、分子が負でも負の無限大方向に丸めます。$n=0$ の答えは0です。

## 計算量

$a,b$ を非負剰余に直して商の寄与を足し、残りをユークリッドの互除法のように縮めます。時間 $O(\log(m+1))$、領域 $O(1)$ です。

## 使用例

```cpp
auto ans=floor_sum_signed(4,5,-2,3);
if(ans!=-2)std::abort();
```

Library Checker の対応問題  [sum_of_floor_of_linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear)
