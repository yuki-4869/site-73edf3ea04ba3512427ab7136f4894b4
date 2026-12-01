# 根付き部分木の同型分類

根付き木・森の各頂点を根とする部分木を、子の順序を区別せずに分類します。

## API

### rooted_subtree_ids

```cpp
std::vector<int> rooted_subtree_ids(const std::vector<int>& parent);
```

`parent[i]` は頂点 `i` の親です。`result[i]` は頂点 `i` に対応する同型クラスIDです。同じ呼び出し内で同型の部分木に同じIDが付き、IDは0からの連番です。異なる入力をまたいで番号自体を比較する用途には、両方の木をひとつの森として渡します。

**制約**

- 根の親は `-1`、それ以外は0始まりの有効な頂点番号。循環のない親配列を渡す。空入力可。

葉から順に処理します。葉には共通のIDを振り、子が1つなら子のIDを添字にして分類します。子が複数あるときは子のID列をソートし、完全に一致する列に同じIDを振ります。

**計算量**　時間 $O(N\log(N+2))$、領域 $O(N)$。各頂点の子が高々1つのときは時間 $O(N)$。

子が2個のときは、2つのIDを昇順にして一つの64ビットキーで比較します。

## 使用例

```cpp
auto ids=rooted_subtree_ids({-1,0,0,1,2});
if(ids[1]!=ids[2] || ids[3]!=ids[4] || ids[0]==ids[1])std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification)
