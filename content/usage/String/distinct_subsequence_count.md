# 相異なる部分列の数

[C++コード](../../../String/distinct_subsequence_count.cpp)

添字を選ぶ方法が異なっても、得られる列が同じなら1通りとして数えます。

## 前提条件

`vector`、`string`、`string_view` など、要素を `std::hash` で扱える列を渡します。空部分列は除きます。`gap` は選ぶ添字間の最小差で、既定は1です。`gap=2` にすると隣り合う添字を選べません。`Count` の既定は `mint` で、整数型では途中の個数にも注意します。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `distinct_subsequence_prefix_counts<Count>(a,gap=1)` | `vector<Count>`。長さ0から $N$ の接頭辞の答え | 期待 $O(N+1)$ |
| `distinct_subsequence_count<Count>(a,gap=1)` | `Count`。列全体での答え | 同上 |

## 計算方法

現在の要素で終わる部分列の候補を、添字間隔を満たす接頭辞から作ります。同じ要素が前に現れたときの候補を差し引き、重複を除きます。領域は $O(N+1)$ です。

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
