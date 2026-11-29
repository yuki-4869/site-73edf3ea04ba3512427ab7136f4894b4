# 整数 k 乗根

## API

`kth_root_integer(n,k)` は $x^k\le n$ を満たす最大の非負整数 $x$ を `uint64_t` で返します。`n,k` は `uint64_t`、$k\ge1$。$n=0$ は0、$k=1$ は $n$ を返します。

## 計算量

ビット長から上限を絞って二分探索します。判定時は積を `unsigned __int128` に広げ、$n$ を超えた時点で打ち切ります。時間 $O(\log(n+2))$、領域 $O(1)$ です。

## 使用例

```cpp
auto x=kth_root_integer(1000,3);
auto y=kth_root_integer(UINT64_MAX,2);
if(x!=10||y!=4294967295ULL)std::abort();
```

Library Checker の対応問題  [kth_root_integer](https://judge.yosupo.jp/problem/kth_root_integer)
