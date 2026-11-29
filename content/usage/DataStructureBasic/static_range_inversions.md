# 静的区間転倒数

更新のない配列で、各区間の転倒数をまとめて計算します。先に [Mo's algorithm](../Search/mo.md) を貼ります。

## API

### static_range_inversions

```cpp
template<class T> vl static_range_inversions(const vector<T>& values,const vector<pair<int,int>>& queries);
```

`queries[k]={l,r}` に対し、$l\le i<j<r$ かつ $\text{values}_i>\text{values}_j$ の組数を `result[k]` に格納します。等しい値の組と空区間の答えは0です。Mo の両端移動に合わせて Fenwick 木で値の頻度を管理します。

**制約**

- 全クエリは0始まりの半開区間で `0 <= l <= r <= values.size()`。
- 配列長と照会数は `int` に収まり、型 `T` の順序と等値判定は整合すること。
- `codecf` では `<atcoder/fenwicktree>` を追加。

**計算量**　配列長 $N$、照会数 $Q$ として、時間 $O((N\sqrt{Q+1}+Q)\log(N+2)+Q\log(Q+2))$、領域 $O(N+Q)$。

## 使用例

```cpp
vl a={3,1,1,2};
vector<pair<int,int>> queries={{0,4},{1,4},{2,2}};
auto answers=static_range_inversions(a,queries);
if(answers!=vl{3,0,0})std::abort();
```

Library Checker の対応問題  [static_range_inversions_query](https://judge.yosupo.jp/problem/static_range_inversions_query)
