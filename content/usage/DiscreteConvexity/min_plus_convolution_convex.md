# 片側凸の min-plus 畳み込み

片方が離散凸な列で min-plus 畳み込みを求めます。

## API

### min_plus_convolution_convex

```cpp
inline vector<__int128> min_plus_convolution_convex(const vl& a,const vl& b);
```

長さ $N,M$ の列から $c_k=\min_{i+j=k}(a_i+b_j)$ を返します。結果は長さ $N+M-1$ で、加算は `__int128` に広げます。片方が空なら空配列です。

**制約**

- 第1引数 `a` は隣接差分が非減少。第2引数 `b` は任意。
- 非空時は `a.size()+b.size()-1 <= INT_MAX`。

**計算量**　時間 $O(N+M)$、出力を含む領域 $O(N+M)$。

## アルゴリズム

出力添字 $k$ を行、$b$ の添字 $j$ を列とし、行ごとに $a_{k-j}+b_j$ の最小値を求めます。$a$ の隣接差分が非減少なので、任意の2列では右の列が左の列より小さくなった後に比較結果が逆転しません。範囲外では、右側の範囲外なら小さい列、左側の範囲外なら大きい列を優先する比較を使い、最小値を持つ有効な列の順序を保ちます。この性質を利用し、SMAWK で行最小値を求めます。

両列が凸なら隣接差分を併合します。$a$ が等差数列なら、$b_j-j(a_1-a_0)$ の最小値をスライド最小値で管理します。どちらかが短い場合は、有効な列が各行64個以下なので従来の分割統治でも線形時間です。

[SMAWKの原論文](https://research.ibm.com/publications/geometric-applications-of-a-matrix-searching-algorithm)

## 使用例

```cpp
vl a={0,1,4},b={3,-1,2};
auto c=min_plus_convolution_convex(a,b);
if(c!=vector<__int128>{3,-1,0,3,6})std::abort();
vl convex(65),cost(66);
for(int i=0;i<65;++i)convex[i]=i*i;
for(int j=0;j<66;++j)cost[j]=(j%2)*5;
if(min_plus_convolution_convex(convex,cost)[65]!=1)std::abort();
```

Library Checker の対応問題  [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary)
