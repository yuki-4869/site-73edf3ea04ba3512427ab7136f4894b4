# 部分集合畳み込み（Subset Convolution）

部分集合を互いに素な2つに分けたときの寄与を、全ての集合について求めます。

## API

### subset_convolution

```cpp
template<class T> std::vector<T> subset_convolution(const std::vector<T>& f, const std::vector<T>& g);
```

長さ $2^N$ の `f,g` をビット集合で添字付けし、$h[S]=\sum_{A\subseteq S} f[A]g[S\setminus A]$ を返します。空集合は添字0で、$N=0$ なら `{f[0]*g[0]}` です。要素数別のゼータ変換・積・メビウス変換で、重複しない組を取り出します。

**制約**

- 両配列の長さは同じ正の2冪。
- `T` は0から構築でき、加算・減算・乗算が可能。整数型は変換中の中間値も表現できること。

**計算量**　時間 $O((N+1)^2 2^N)$、追加領域 $O((N+1)2^N)$。

ACLの `static_modint` では、要素数ごとの積を符号なし64ビット整数に加算し、法に応じてオーバーフローしない個数ごとに剰余を取ります。

ACLの `static_modint` で一方の非零項が少ない場合は、非零マスクごとに補集合の部分集合を直接列挙します。その経路では追加領域は $O(2^N)$ です。

## 使用例

```cpp
std::vector<mint> f={1,2,3,4},g={5,6,7,8};
auto h=subset_convolution(f,g);
if(h[3]!=60)std::abort();
```

[Library Checker・部分集合畳み込み（Subset Convolution）](https://judge.yosupo.jp/problem/subset_convolution)
