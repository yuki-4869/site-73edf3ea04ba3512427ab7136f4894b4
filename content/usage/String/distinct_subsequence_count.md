# 相異なる部分列の数

[C++コード](../../../String/distinct_subsequence_count.cpp)

添字を選ぶ方法が異なっても、得られる列が同じなら1通りとして数えます。

## 前提条件

`string`、`string_view`、`vector` などの添字アクセスできる列を渡します。要素を等値比較・ハッシュ化できる必要があります。`Count` の既定は `mint` です。整数型を使う場合は加減算の途中も型の範囲に収めます。

## API

### 選択条件

選ぶ添字を $i_1<\dots<i_k$ とすると、$k\ge1$ かつ $i_{j+1}-i_j\ge \mathit{gap}$ が必要です。`gap` は1以上です。`gap=1` は通常の部分列で、`gap=2` は隣り合う添字を同時に選べません。同じ要素列を作る選び方は1通りと数えます。

### distinct_subsequence_prefix_counts

```cpp
template<class Count = mint, class Sequence>
std::vector<Count> distinct_subsequence_prefix_counts(
    const Sequence& a, std::size_t gap = 1);
```

長さが $N+1$ の配列を返し、`counts[i]` は先頭 `i` 要素から作れる異なる非空部分列の個数です。`counts[0]=0` です。

### distinct_subsequence_count

```cpp
template<class Count = mint, class Sequence>
Count distinct_subsequence_count(const Sequence& a, std::size_t gap = 1);
```

列全体での個数だけを返します。空列の答えは0です。時間は期待 $O(N)$。`gap=1` の全体照会は直前の総数だけでDPを進め、バイト列なら追加領域 $O(1)$、それ以外は現れた要素の種類数 $U$ に対し $O(U)$ です。他の場合の追加領域は $O(N)$ です。

## 計算方法

現在の要素で終わる部分列の候補を、添字間隔を満たす接頭辞から作ります。同じ要素が前に現れたときの候補を引き、重複を除きます。文字列など1バイトの整数要素では直接添字で引ける配列を使うため、時間は最悪 $O(N)$ です。整数型またはmodintの加減算を定数時間として数えています。

## 使用例

```cpp
string s="aba";
assert(distinct_subsequence_count(s)==6);
assert(distinct_subsequence_count(s,2)==3);
auto count=distinct_subsequence_prefix_counts<ll>(s);
assert((count==vl{0,1,3,6}));
```

## 関連問題

- [Library Checker — Number of Subsequences](https://judge.yosupo.jp/problem/number_of_subsequences)
- [AtCoder ABC214 F — Substrings（gap=2）](https://atcoder.jp/contests/abc214/tasks/abc214_f)
