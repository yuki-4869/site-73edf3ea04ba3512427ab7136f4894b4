# 静的区間転倒数

## API

`static_range_inversions(a,queries)` に `vector<T>` の配列、`vector<pair<int,int>>` のクエリを渡すと、入力順の答えを `vl`（`vector<long long>`）で返します。

各クエリ `{l,r}` は0始まりの半開区間で、$l\le i<j<r$、$a_i>a_j$ となる組を数えます。同値と空区間の寄与は0です。型 `T` の比較と等値判定を整合させます。[Mo's algorithm](../Search/mo.md) を先に貼り、`codecf` では `<atcoder/fenwicktree>` を追加します。

## 計算量

Mo の左右端を動かすたび、圧縮した値の頻度を Fenwick 木で調べます。配列長 $N$、クエリ数 $Q$ に対して、時間 $O((N\sqrt{Q+1}+Q)\log(N+2)+Q\log(Q+2))$、領域 $O(N+Q)$ です。

## 使用例

```cpp
vl a={3,1,1,2};
vector<pair<int,int>> queries={{0,4},{1,4},{2,2}};
auto answers=static_range_inversions(a,queries);
if(answers!=vl{3,0,0})std::abort();
```

Library Checker の対応問題  [static_range_inversions_query](https://judge.yosupo.jp/problem/static_range_inversions_query)
