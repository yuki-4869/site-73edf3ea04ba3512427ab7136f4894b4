# 片側凸の min-plus 畳み込み

## API

`min_plus_convolution_convex(a,b)` は `vl` の2列を受け取り、$c_k=\min_{i+j=k}(a_i+b_j)$ を `vector<__int128>` で返します。第1引数 `a` は隣接差分が非減少、つまり $a_{i+1}-a_i\le a_{i+2}-a_{i+1}$ を満たす必要があります。`b` は任意の列です。

どちらかが空なら空配列です。非空時は $N+M-1\le\mathrm{INT\_MAX}$ です。足し算は `__int128` に広げます。

## 計算量

各 $k$ について最小となる最左の $j$ が非減少なので、添字範囲を絞って分割統治します。時間 $O((N+M)\log(N+M+2))$、出力を含む領域 $O(N+M)$ です。

## 使用例

```cpp
vl a={0,1,4},b={3,-1,2};
auto c=min_plus_convolution_convex(a,b);
if(c!=vector<__int128>{3,-1,0,3,6})std::abort();
```

Library Checker の対応問題  [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary)
