# 動的な森の部分木和

[説明書の目次](../index.md) · [コード](../../../Tree/dynamic_tree_subtree_sum.cpp)

辺の追加・削除や頂点値の更新をしながら、照会ごとに根を指定して部分木和を求めます。

## 前提

0始まりの無向の森を扱います。隣接リストの辺は両方向に登録し、`Graph` の辺重みは使いません。
頂点値を入れる `T` は零と可換な加減算を持ち、途中の和を表現できる型にします。初期値が空ならすべて0、指定時は長さを頂点数に揃えます。
Link-Cut Treeの優先路に含まれない子の和を別に保持します。照会も補助木の内部状態を更新します。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `DynamicTreeSubtreeSum<T> st(N)` / `st(values)` | 孤立頂点から構築。前者は零、後者は `vector<T>` の値を設定 | $O(N+1)$ |
| `DynamicTreeSubtreeSum<T> st(g,values={})` | `graph` / `Graph` で初期の森を構築 | 償却 $O(N+M\log(N+2)+1)$ |
| `st.size()` / `st.get(v)` | 頂点数 / `T` の現在値 | $O(1)$ |
| `st.link(u,v)` / `st.cut(u,v)` | 追加 / 削除が成功したかを `bool` で返す | 償却 $O(\log(N+2))$ |
| `st.same(u,v)` | 連結なら `true` | 償却 $O(\log(N+2))$ |
| `st.set(v,x)` / `st.add(v,x)` | 頂点値の代入 / 加算 | 償却 $O(\log(N+2))$ |
| `st.subtree_sum(root,v)` | `optional<T>` で自身を含む部分木和。非連結なら `nullopt` | 償却 $O(\log(N+2))$ |
| `st.component_sum(v)` | `T` の連結成分和 | 償却 $O(\log(N+2))$。保持領域 $O(N+1)$ |

## 使用例

```cpp
graph g={{1},{0,2},{1}};
DynamicTreeSubtreeSum<> st(g,{2,3,5});
assert(st.subtree_sum(0,1)==8);
assert(st.cut(1,2) && st.component_sum(2)==5);
```

## 関連問題

- [Library Checker — Dynamic Tree Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_subtree_sum)
