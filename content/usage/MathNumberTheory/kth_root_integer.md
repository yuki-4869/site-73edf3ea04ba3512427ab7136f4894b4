# 整数 k 乗根

64ビット符号なし整数の $k$ 乗根を、整数判定で正確に切り捨てます。

## API

### kth_root_integer

```cpp
inline uint64_t kth_root_integer(uint64_t n,uint64_t k);
```

$x^k\le n$ を満たす最大の非負整数 $x$ を返します。`n=0` なら0、`k=1` なら `n`。小さい指数では浮動小数点で候補を得て、候補と隣の整数を128ビット整数で判定します。候補で答えが確定しないときや指数が大きいときは二分探索し、繰り返し二乗法で $x^k\le n$ を判定します。積が $n$ を超えた時点で打ち切ります。

**制約**

- `k >= 1`。両引数は `uint64_t`。

**計算量**　時間 $O(\log(n+2))$、領域 $O(1)$。

## 使用例

```cpp
auto x=kth_root_integer(1000,3);
auto y=kth_root_integer(UINT64_MAX,2);
if(x!=10||y!=4294967295ULL)std::abort();
```

Library Checker の対応問題  [kth_root_integer](https://judge.yosupo.jp/problem/kth_root_integer)
