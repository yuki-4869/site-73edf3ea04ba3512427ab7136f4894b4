# 接頭辞と部分区間のLCS

[C++コード](../../../String/prefix_substring_lcs.cpp)

片方の文字列の接頭辞ともう片方の部分区間について、最長共通部分列の長さをまとめて求めます。

## 前提条件

比較の単位は `char` です。添字は0始まり、区間は半開区間。LCSは、両方の文字列で文字の順序を保つ共通部分列のうち最長のものです。

## API

### prefix_substring_lcs

```cpp
struct PrefixSubstringLCSQuery { int prefix, left, right; };
std::vector<int> prefix_substring_lcs(
    std::string_view a, std::string_view b,
    const std::vector<PrefixSubstringLCSQuery>& queries);
```

各クエリで `a[0:prefix]` と `b[left:right]` のLCS長を求め、入力順に返します。$0\le\mathit{prefix}\le |a|$、$0\le\mathit{left}\le\mathit{right}\le|b|$。片方が空ならそのクエリは0です。

**計算量**　文字列長 $N,M$、クエリ数 $Q$。両区間が空でないクエリに現れる最大接頭辞長を $P$、異なる接頭辞長の数を $R$ として時間 $O(N+M+PM+(RM+Q)\log M)$、領域 $O(N+M+Q)$。

### longest_common_subsequence

```cpp
std::string longest_common_subsequence(std::string_view a, std::string_view b);
```

文字列全体同士について、LCSそのものを1つ返します。最長の候補が複数ある場合は、そのうちの1つです。文字列全体の長さと内容の両方が必要なら、返した文字列から長さを取得できます。

**計算量**　時間・領域 $O(NM+N+M)$。空接頭辞を含むDP表を保持するため、片方の文字列が空のときももう片方の長さに比例する領域を使います。

## 計算方法

長さクエリではSeaweed法で必要な接頭辞長まで行を進め、同じ長さのクエリをFenwick木でまとめて処理します。復元時は全体のDP表から一致した文字を逆順にたどります。

## 使用例

```cpp
auto lengths=prefix_substring_lcs("abc","bacb",{{3,0,3},{2,1,4},{0,0,4}});
assert((lengths==vector<int>{2,2,0}));
assert(longest_common_subsequence("abc","ac")=="ac");
```

## 関連問題

- [Library Checker — Prefix-Substring LCS](https://judge.yosupo.jp/problem/prefix_substring_lcs)
- [AtCoder Educational DP Contest F — LCS（復元）](https://atcoder.jp/contests/dp/tasks/dp_f)
