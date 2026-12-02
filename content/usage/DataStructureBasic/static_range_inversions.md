# 静的区間転倒数

更新のない配列で、各区間の転倒数をまとめて計算します。先に [Mo's algorithm](../Search/mo.md) を貼ります。

## API

### static_range_inversions

```cpp
template<class T> vl static_range_inversions(const vector<T>& values,const vector<pair<int,int>>& queries);
```

`queries[k]={l,r}` に対し、$l\le i<j<r$ かつ $\text{values}_i>\text{values}_j$ の組数を `result[k]` に格納します。等しい値の組は数えず、空区間の答えは0です。

**制約**

- 全クエリは0始まりの半開区間で `0 <= l <= r <= values.size()`。
- 配列長と照会数は `int` に収まり、型 `T` の順序と等値判定は整合すること。
- `codecf` では `<atcoder/fenwicktree>` を追加。

**計算量**　配列長 $N$、照会数 $Q$、異なる値の数を $\sigma$ として、時間 $O(N\log N+Q\log Q+N\sqrt{\sigma}+N\sqrt{Q}+Q)$、領域 $O(N+Q)$。照会数が16以下の場合は Fenwick 木を使い、時間 $O(N\log N+Q)$ です。

## 端点の移動をまとめる方法

左端を移動して位置 $i$ を含める場合、その追加分は位置 $i$ より右の、値が $a_i$ 未満の要素数です。現在の右端を $r$ とすると、$[0,r)$ の頻度から $[0,i)$ の頻度を引けば求まります。右端を移動して位置 $i$ を含める場合は、左側で値が $a_i$ を超える要素を数えます。除外時には同じ寄与を引きます。

Mo の順序でこれらの要求を作り、参照先の接頭辞ごとにまとめます。接頭辞を伸ばすのは配列全体で各位置1回です。値を平方分割し、接頭辞を1要素伸ばすのに $O(\sqrt{\sigma})$、任意の値未満の要素数を調べるのに $O(1)$ かかります。

値の幅が $N$ 未満の64ビット以下の整数型では、値と最小値の差を添字にして $O(N)$ で順位を作ります。各端点移動の情報は1本の配列に格納し、同じ接頭辞を参照するものを添字でたどります。

## 使用例

```cpp
vl a={3,1,1,2};
vector<pair<int,int>> queries={{0,4},{1,4},{2,2}};
auto answers=static_range_inversions(a,queries);
if(answers!=vl{3,0,0})std::abort();
queries.resize(17,{0,4});
if(static_range_inversions(a,queries).back()!=3)std::abort();
```

Library Checker の対応問題  [static_range_inversions_query](https://judge.yosupo.jp/problem/static_range_inversions_query)
