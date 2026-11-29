# 接尾辞配列・LCP

## API

`SuffixArrayIndex index(s);` で `string_view` を受け取ります。文字を符号なしの1バイトとして比較します。

| 操作 | 返り値と内容 | 時間 |
| --- | --- | --- |
| `index.sa()` | `const vector<int>&`。辞書順の接尾辞開始位置 | $O(1)$ |
| `index.adjacent_lcp()` | `const vector<int>&`。`sa[i]` と `sa[i+1]` の LCP | $O(1)$ |
| `index.rank(i)` | `int`。位置 `i` の接尾辞の辞書順順位 | $O(1)$ |
| `index.lcp(i,j)` | `int`。位置 `i,j` の接尾辞の共通接頭辞長 | $O(\log(N+2))$ |
| `index.compare(l1,r1,l2,r2)` | `int`。半開区間2つの部分文字列の辞書順比較（小・等・大の順に `-1,0,1`） | $O(\log(N+2))$ |

添字は0始まり。空接尾辞を `sa()` と `rank()` に含めず、`lcp` では $i=N$ または $j=N$ を空接尾辞として指定できます。長さは $2^{29}$ 以下で、空文字列にも対応します。`codecf` では `<atcoder/string>` を追加します。

## 計算量

ACLで接尾辞配列と隣接 LCP を構築し、LCP の区間最小値をセグメント木で求めます。構築・領域は $O(N+256)$ です。

## 使用例

```cpp
SuffixArrayIndex index("banana");
if(index.sa()!=vector<int>{5,3,1,0,4,2})std::abort();
if(index.lcp(1,3)!=3||index.compare(1,4,3,6)!=0)std::abort();
```

Library Checker の対応問題  [suffixarray](https://judge.yosupo.jp/problem/suffixarray)
