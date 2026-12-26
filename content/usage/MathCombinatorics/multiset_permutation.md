# 重複順列の辞書順順位

[実装](../../../MathCombinatorics/multiset_permutation.cpp)

同じ値を含む配列や文字列を並べ替えて作れる異なる順列の総数を数えます。順列を列挙せずに、指定した並びの辞書順順位を求めたり、指定した順位の並びを復元したりできます。

## 前提・制約

- 入力の長さを $N$、異なる値の個数を $U$ とします。$0\le N\le 33$ です。
- 要素型 `T` はコピーおよびソートが可能で、`operator<` が狭義弱順序を定める必要があります。両方向の比較が偽になる要素を同じ値として扱い、復元時にはその値の代表として入力中のいずれかの要素を使います。
- 順位は0-indexedで、辞書順最小の順列の順位が `0` です。空列の順列は空列1通りです。
- 個数と順位には基本テンプレートの `LL`（符号付き128ビット整数）を使います。$33!$ までは `LL` に収まります。

## コンストラクタ

```cpp
explicit MultisetPermutation(const vector<T>& values);
```

`values` は並べ替えの元になる要素列です。要素の種類と出現回数を保持し、異なる順列の総数を計算します。`values` は任意の順序で渡せます。元の配列は変更しません。

**計算量**

- 時間 $O(N\log(N+1))$
- 一時領域 $O(N)$、構築後の保持領域 $O(U)$

以下の計算量は要素の比較・コピーが定数時間の場合です。

## count

```cpp
LL count() const;
```

構築時に与えた要素から作れる異なる順列の総数を返します。

**計算量** $O(1)$

## rank

```cpp
optional<LL> rank(const vector<T>& order) const;
```

`order` の辞書順順位を返します。構築時の要素列と長さ、値、出現回数のいずれかが異なる場合は `nullopt` を返します。

**計算量** 時間 $O(NU)$、追加領域 $O(U)$

## kth

```cpp
optional<vector<T>> kth(LL k) const;
```

辞書順で順位 `k` の順列を返します。`k` が `[0,count())` の範囲外なら `nullopt` を返します。空列に `kth(0)` を呼ぶと、空の `vector<T>` が入った `optional` を返します。

**計算量** 時間 $O(NU)$、追加領域 $O(U)$（返り値の領域 $O(N)$ を除く）

## アルゴリズム

残りの要素数を $R$、値 $i$ の出現回数を $c_i$ とすると、残りの要素で作れる異なる順列の総数は多項係数 $W=R!/\prod_i c_i!$ です。次の値を $i$ に固定すると、その値の個数と全体の長さが1ずつ減るため、残りの並べ方は $Wc_i/R$ 通りです。$c_i>0$ なら分子 $Wc_i$ は $R!$ 以下です。

次の値ごとの順列は辞書順で連続するので、`rank` は実際の値より小さい値で始まる順列の個数を足します。`kth` は値の小さい順に個数を順位から引き、順位が含まれるまとまりの値を選びます。どちらも選んだ値の出現回数を1減らし、次の位置へ進みます。

## nullopt の扱い

`rank` は元の多重集合と一致しない列に、`kth` は範囲外の順位に `nullopt` を返します。順位は `0` 始まりで、最初の順列にも値が入っています。`rank` の結果を `kth` に渡すときは先に存在を確認します。

```cpp
MultisetPermutation<char> perm({'a','a','b'});
auto pos = perm.rank({'a','a','b'});
if (pos) {
    auto order = perm.kth(*pos);
    if (order) cout << string(order->begin(),order->end()) << '\n';  // aab
}
assert(pos && *pos == 0);
assert(!perm.rank({'a','b','b'}) && !perm.kth(3));
```

<!-- optional-reference -->

## 使用例

`aab` から作れる順列は `aab`, `aba`, `baa` の順です。問題が辞書順で前から $K$ 番目を尋ねる場合は `kth(K-1)` を呼びます。

```cpp
MultisetPermutation<char> perm({'a','a','b'});
assert(perm.count()==3);
assert(perm.kth(1).value()==vector<char>({'a','b','a'}));
assert(perm.rank({'b','a','a'})==2);
assert(!perm.kth(3).has_value());
assert(!perm.rank({'a','b','b'}).has_value());
```

## 練習問題

[AtCoder ABC215 C — One More aab aba baa](https://atcoder.jp/contests/abc215/tasks/abc215_c)
