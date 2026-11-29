# 片側凸の min-plus 畳み込み

片方が離散凸な列で min-plus 畳み込みを求めます。

## API

### min_plus_convolution_convex

```cpp
inline vector<__int128> min_plus_convolution_convex(const vl& a,const vl& b);
```

長さ $N,M$ の列から $c_k=\min_{i+j=k}(a_i+b_j)$ を返します。結果は長さ $N+M-1$ で、加算は `__int128` に広げます。片方が空なら空配列です。最適な最小添字の単調性を使い、検索範囲を分割統治で狭めます。

**制約**

- 第1引数 `a` は隣接差分が非減少。第2引数 `b` は任意。
- 非空時は `a.size()+b.size()-1 <= INT_MAX`。

**計算量**　時間 $O((N+M)\log(N+M+2))$、出力を含む領域 $O(N+M)$。

## 使用例

```cpp
vl a={0,1,4},b={3,-1,2};
auto c=min_plus_convolution_convex(a,b);
if(c!=vector<__int128>{3,-1,0,3,6})std::abort();
```

Library Checker の対応問題  [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary)
