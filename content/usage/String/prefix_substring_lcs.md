# 接頭辞と部分区間のLCS

[C++コード](../../../String/prefix_substring_lcs.cpp)

片方の文字列の接頭辞ともう片方の部分区間について、最長共通部分列の長さをまとめて求めます。

## 前提条件

クエリの範囲は $a[0,\mathrm{prefix})$ と $b[\mathrm{left},\mathrm{right})$ です。添字は0始まり。長さクエリは入力順で返し、いずれかが空なら0です。比較単位は `char` です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `PrefixSubstringLCSQuery{prefix,left,right}` | 2つの比較範囲を指定 | $O(1)$ |
| `prefix_substring_lcs(a,b,queries)` | `vector<int>`。 `string_view` 2本とクエリ列から各LCS長を計算 | 下記 |
| `longest_common_subsequence(a,b)` | `string`。文字列全体同士のLCSそのものを1つ復元 | $O((N+1)(M+1))$ 時間・領域 |

## 計算方法

長さクエリではSeaweed法で行を進め、対象の接頭辞で得た端点の並びをFenwick木で数えます。文字列長を $N,M$、クエリ数を $Q$、クエリに含まれる正の接頭辞長の種類数を $R$ とすると、時間は $O(N+M+NM+(RM+Q)\log(M+2)+1)$、領域は $O(N+M+Q+1)$ です。復元では通常のLCSのDP表を使います。

## 使用例

```cpp
auto lengths=prefix_substring_lcs("abc","bacb",{{3,0,3},{2,1,4},{0,0,4}});
assert((lengths==vector<int>{2,2,0}));
assert(longest_common_subsequence("abc","ac")=="ac");
```

## 関連問題

- [Library Checker — Prefix-Substring LCS](https://judge.yosupo.jp/problem/prefix_substring_lcs)
- [AtCoder Educational DP Contest F — LCS（復元）](https://atcoder.jp/contests/dp/tasks/dp_f)
