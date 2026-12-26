# 動的な森の部分木和

[説明書の目次](../index.md) · [コード](../../../Tree/dynamic_tree_subtree_sum.cpp)

辺の追加・削除や頂点値の更新をしながら、照会ごとに根を指定して部分木和を求めます。

## 前提

頂点は0始まりの無向森です。`T` の既定は `ll`。零と可換な加減算を用い、集約の途中も `T` の値域に収めます。

## API

### コンストラクタ

| 呼び出し | 初期状態 | 計算量 |
| --- | --- | --- |
| `DynamicTreeSubtreeSum<T> st(N)` | 孤立頂点 `N` 個、全値0 | $O(N)$ |
| `DynamicTreeSubtreeSum<T> st(values)` | `vector<T>` の頂点値、辺なし | $O(N)$ |
| `DynamicTreeSubtreeSum<T> st(g,values={})` | `graph` / `Graph` の辺と任意の頂点値 | $O(N+M)$ |

初期辺は各辺を両方向に登録した森です。`Graph` の重みは使いません。`values` が空なら全頂点を0で初期化し、空でなければ頂点数と長さを一致させます。保持領域 $O(N)$。

### link / cut / same

| 呼び出し | 返り値 `bool` |
| --- | --- |
| `st.link(u,v)` | 異なる成分を結合できれば真。同じ成分なら偽 |
| `st.cut(u,v)` | 辺 `{u,v}` を削除できれば真。その辺がなければ偽 |
| `st.same(u,v)` | 同じ成分なら真 |

有効な頂点を指定します。時間は各償却 $O(\log N)$。

### size / get / set / add

`st.size()` は `int` で全頂点数、`st.get(v)` は `T` で頂点値を返し、各 $O(1)$。`st.set(v,x)` は頂点値を代入し、`st.add(v,x)` は頂点値に加算します。更新は各償却 $O(\log N)$。

### subtree_sum / component_sum

```cpp
std::optional<T> st.subtree_sum(int root, int v);
T st.component_sum(int v);
```

`subtree_sum` は `root` を根として見たときの `v` の子孫と `v` 自身の値を合計します。両頂点が別成分なら `nullopt`。`component_sum` は `v` の成分全体の和で、`subtree_sum(v,v)` と同じ範囲です。時間は各償却 $O(\log N)$。照会のために内部の補助木は更新されます。

森から初期化する際は、各頂点で部分木が最大の子への辺を優先し、各優先路を平衡な補助木として構築します。

## nullopt の扱い

`subtree_sum(root,v)` は `root` と `v` が異なる木にあると `nullopt` を返します。連結していて部分木の和が `0` なら値が入ります。辺の追加や削除の後は、改めて問い合わせます。

```cpp
DynamicTreeSubtreeSum<> st(vl{5,0});
assert(!st.subtree_sum(0,1));
st.link(0,1);
auto sum = st.subtree_sum(0,1);
if (sum) cout << *sum << '\n';       // 0
else cout << "Disconnected\n";
assert(sum && *sum == 0);
```

<!-- optional-reference -->

## 使用例

```cpp
graph g={{1},{0,2},{1}};
DynamicTreeSubtreeSum<> st(g,{2,3,5});
assert(st.subtree_sum(0,1)==8);
assert(st.cut(1,2) && st.component_sum(2)==5);
```

## 関連問題

- [Library Checker — Dynamic Tree Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_subtree_sum)
