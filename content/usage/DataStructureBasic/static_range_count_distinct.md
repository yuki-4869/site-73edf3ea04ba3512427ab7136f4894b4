# 静的区間の異なる値の個数

更新のない配列で、各区間に現れる値の種類数を一括で求めます。

## API

### static_range_count_distinct

```cpp
template<class T> std::vector<int> static_range_count_distinct(const std::vector<T>& values, const std::vector<std::pair<int,int>>& queries);
```

`queries[k]={l,r}` に対し、`values[l] ... values[r-1]` に現れる異なる値の個数を `result[k]` に格納します。空区間なら0です。右端の昇順に走査します。同じ値が再出現するたびに直前の位置をFenwick木で記録し、区間長から重複した個数を引きます。空区間を除いたクエリの最大右端まで処理します。整数型で値の幅が小さい場合は、最小値との差を添字に使います。

**制約**

- 全クエリは0始まりの半開区間で `0 <= l <= r <= values.size()`。
- `values.size() < INT_MAX`、`queries.size() <= INT_MAX`。値型の順序と等値判定は整合すること。
- `codecf` では `<atcoder/fenwicktree>` を追加。

**計算量**　空区間を除いた最大右端を $R$ とすると、時間 $O((R+Q)\log R)$、領域 $O(R+Q)$。全クエリが空区間なら時間・領域 $O(Q)$。

値の幅が広い整数列は、値と元の添字を一度ソートして順位を付けます。その接頭辞で値がすべて異なれば、照会ごとに区間長を返します。

## 使用例

```cpp
auto count=static_range_count_distinct(std::vector<int>{1,2,1,3},{{0,3},{1,4},{2,2}});
if(count!=std::vector<int>{2,3,0})std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/static_range_count_distinct)
