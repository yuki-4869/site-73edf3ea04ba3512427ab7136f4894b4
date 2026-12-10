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

**計算量**　文字列長 $N,M$、クエリ数 $Q$。有効なクエリの最大接頭辞長を $P$、最大右端を $B$、異なる接頭辞長の数を $R$ とします。最悪時間は $O(N+Q+PB+(RB+Q)\log(B+2))$、領域は $O(N+B+Q)$ です。

### longest_common_subsequence

```cpp
std::string longest_common_subsequence(std::string_view a, std::string_view b);
```

文字列全体同士について、LCSそのものを1つ返します。最長の候補が複数ある場合は、そのうちの1つです。文字列全体の長さと内容の両方が必要なら、返した文字列から長さを取得できます。

**計算量**　両方が非空なら時間 $O(NM)$、領域は $O(M+N\lceil M/64\rceil)$ ワード。片方が空なら定数時間で空文字列を返します。

## 計算方法

長さクエリではSeaweed法で必要な接頭辞長まで行を進め、列は最大右端まで処理します。各行では、区間 $[l,r)$ のうち上端ラベルが $l$ 未満の列数が答えです。照会幅の合計が処理列数以下なら各区間を直接数え、合計幅が処理列数を超えた時点で幅の集計を打ち切り、その行はFenwick木でまとめて数えます。復元時は共通接尾辞を取り除き、残った部分のLCSにその接尾辞を足します。残った部分にはDPの1行と、各セルで上と左のどちらに戻るかを記した1ビットを保持します。一致文字は両方の添字を戻しながら取り出します。

## 使用例

```cpp
auto lengths=prefix_substring_lcs("abc","bacb",{{3,0,3},{2,1,4},{0,0,4}});
assert((lengths==vector<int>{2,2,0}));
assert(longest_common_subsequence("abc","ac")=="ac");
```

## 関連問題

- [Library Checker — Prefix-Substring LCS](https://judge.yosupo.jp/problem/prefix_substring_lcs)
- [AtCoder Educational DP Contest F — LCS（復元）](https://atcoder.jp/contests/dp/tasks/dp_f)
