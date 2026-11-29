# 接尾辞配列・LCP

ある文字列の接尾辞の辞書順と、2つの接尾辞の共通接頭辞長（LCP）を調べます。添字は0始まりで、文字は符号なしの1バイトとして比較します。`codecf` では `<atcoder/string>` を追加します。

## API

### コンストラクタ

```cpp
explicit SuffixArrayIndex(string_view s);
```

`s` をコピーして接尾辞配列と隣接LCPを求め、隣接LCPの区間最小値を引けるようにします。各ブロック内の最小値候補をビット集合にし、ブロック間は疎テーブルで照会します。ブロック幅は文字列長のビット幅に応じて選びます。空文字列も渡せます。

**制約**

- `s.size() <= (1 << 29)`

**計算量**　時間・領域 $O(N+256)$

### sa / adjacent_lcp

```cpp
const vector<int>& sa()const;
const vector<int>& adjacent_lcp()const;
```

`sa()[k]` は辞書順 $k$ 番目の接尾辞の開始位置で、空接尾辞は含みません。`adjacent_lcp()[k]` は `sa()[k]` と `sa()[k+1]` の LCP で、長さは `max(0,N-1)` です。

**計算量**　参照取得 $O(1)$

### rank

```cpp
int rank(int i)const;
```

位置 `i` に始まる接尾辞の辞書順の順位を返します。`sa()[rank(i)] == i` になります。

**制約**

- `0 <= i < N`

**計算量**　$O(1)$

### lcp

```cpp
int lcp(int i,int j)const;
```

位置 `i,j` の接尾辞に共通する先頭の文字数を返します。同位置なら `N-i`。位置 `N` は空接尾辞として指定できます。

**制約**

- `0 <= i,j <= N`

**計算量**　$O(1)$

### compare

```cpp
int compare(int l1,int r1,int l2,int r2)const;
```

部分文字列 `s[l1:r1]` と `s[l2:r2]` を辞書順で比較します。前者が小さい、等しい、大きいとき順に `-1,0,1` です。

**制約**

- 両区間は半開で `0 <= l <= r <= N`。空部分文字列も可。

**計算量**　$O(1)$

## 使用例

```cpp
SuffixArrayIndex index("banana");
if(index.sa()!=vector<int>{5,3,1,0,4,2})std::abort();
if(index.lcp(1,3)!=3||index.compare(1,4,3,6)!=0)std::abort();
SuffixArrayIndex repeated(string(96,'a'));
if(repeated.lcp(2,61)!=35)std::abort();
```

Library Checker の対応問題  [suffixarray](https://judge.yosupo.jp/problem/suffixarray)
