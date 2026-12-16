# Knuth最適化（区間DP）

[説明書の目次](../index.md) · [実装](../../../DiscreteConvexity/knuth_interval_dp.cpp)

隣り合う区間を順次合併するときの最小総コストを、すべての区間について求めます。合併後の区間だけでコストが決まり、区間の包含関係に対する単調性と四角不等式を満たす場合に使えます。たとえば、非負の重みを持つ列で、合併する区間の重みの和を毎回支払う問題に適用できます。

## 前提・制約

- 長さ `n` は非負です。区間は0-indexedの半開区間 `[l,r)` で、$0\le l\le r\le n$ を満たします。
- `cost(l,r)` は、`[l,k)` と `[k,r)` を合併して `[l,r)` にするときのコストです。値は `ll` に収まり、分割位置 `k` には依存しません。
- 任意の $0\le a\le b\le c\le d\le n$ について、区間の包含に対する単調性 $C(b,c)\le C(a,d)$ と、四角不等式 $C(a,c)+C(b,d)\le C(a,d)+C(b,c)$ が必要です。ここで $C(l,r)=\texttt{cost}(l,r)$ です。実装はこの2条件を検査しません。
- テーブルの確保に $O(N^2)$ のメモリを使います。`n` が負の場合や範囲外の区間を渡した場合は、メッセージを出さずに停止します。

## コンストラクタ

```cpp
template<class Cost>
KnuthIntervalDP(int n,Cost&& cost);
```

[共通設定](../common.md) に従い、基本テンプレートの共通定義の後に貼り付けます。`ll` と `LL` を使います。`n` に列の長さ、`cost` に2つの `int` を受け取るラムダ式などを渡します。構築中に長さ2以上の各区間につき `cost` を1回呼び、その時点のコストで結果を確定します。

**計算量**　`cost` が $O(1)$ なら時間 $O(N^2)$。`cost` の呼び出しを除いた時間と保持領域もそれぞれ $O(N^2)$ です。

## min_cost

```cpp
LL min_cost(int l,int r) const;
```

`[l,r)` を1つにまとめる最小総コストを、符号付き128ビット整数 `LL` で返します。空区間または長さ1なら `0` です。各合併コストが `ll` に収まれば、その合計が `ll` の範囲を超える場合も扱えます。

**計算量**　時間・追加領域ともに $O(1)$。

## split

```cpp
int split(int l,int r) const;
```

`[l,r)` の最後の合併を `[l,k)` と `[k,r)` に分ける最適な境界 `k` を返します。同じ最小コストを与える境界が複数ある場合は最大の `k` を返します。空区間または長さ1なら `-1` です。得られた2区間にも `split` を適用し、子区間の合併から順に並べると合併手順を復元できます。

**計算量**　時間・追加領域ともに $O(1)$。

## アルゴリズム

長さ2以上の区間では、最後に合併する2区間の境界を選びます。

$$
D(l,r)=C(l,r)+\min_{l<k<r}\{D(l,k)+D(k,r)\}.
$$

上の条件を満たすとき、最適な境界のうち最大のものを $K(l,r)$ とおくと、$K(l,r-1)\le K(l,r)\le K(l+1,r)$ が成り立ちます。長さ1のときは内部で $K(l,l+1)=l+1$ とおきます。長さが1つ短い2区間の境界を使って候補を絞り、$l<k<r$ に入る候補だけを調べます。同じ長さの区間で候補範囲の幅を足すと隣接する境界の差が相殺され、合計は $O(N)$ です。

## 使用例

各要素の重みが非負で、合併コストが区間和なら、包含に対する単調性を満たし、四角不等式は等号になります。累積和を用意すると合併コストを $O(1)$ で求められます。

```cpp
vl a={10,20,30,40},prefix(a.size()+1);
for(int i=0;i<(int)a.size();++i)prefix[i+1]=prefix[i]+a[i];
KnuthIntervalDP dp((int)a.size(),[&](int l,int r){return prefix[r]-prefix[l];});
assert(dp.min_cost(0,4)==190);
assert(dp.split(0,4)==3);
```

## 練習問題

- [AtCoder Educational DP Contest N — Slimes](https://atcoder.jp/contests/dp/tasks/dp_n)
- [CSES — Knuth Division](https://cses.fi/problemset/task/2088)

## 参考

[cp-algorithms — Knuth's Optimization](https://cp-algorithms.com/dynamic_programming/knuth-optimization.html)
