# 動的な森の部分木加算・部分木和

[C++コード](../../../Tree/dynamic_subtree_add_sum.cpp)

辺を追加・削除できる無向森で、親の向きを指定して部分木への加算と部分木和を処理します。

## 前提条件

- 頂点は0始まりです。隣接リストで構築する場合は無向辺を両方向に登録します。`Graph` の辺重みは使いません。
- $p\ge0$ なら辺 $(v,p)$ が存在することを前提とします。その辺を取り除いたとき $v$ が属する側が対象です。$p=-1$ なら $v$ の連結成分全体を対象にします。
- 頂点値の型 `T` の既定は `ll` です。加算と頂点数との乗算を使います。頂点値・遅延加算・部分木和が型の範囲に収まるようにします。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `DynamicSubtreeAddSum<T> tree(N)` | 値0の孤立頂点 $N$ 個 | $O(N+1)$ |
| `DynamicSubtreeAddSum<T> tree(values)` | `vector<T>` の初期値を持つ孤立頂点 | $O(N+1)$ |
| `DynamicSubtreeAddSum<T> tree(g)` | `graph` / `Graph` の森、頂点値は0 | 期待 $O(N\log(N+2)+1)$ |
| `DynamicSubtreeAddSum<T> tree(g,values)` | 森とサイズ $N$ の初期値 | 同上 |
| `tree.size()` | `int`。全頂点数 | $O(1)$ |
| `tree.same(u,v)` | `bool`。同じ連結成分か | 期待 $O(\log(N+2))$ |
| `tree.component_size(v)` | `int`。連結成分の頂点数 | 同上 |
| `tree.link(u,v)` | `bool`。異なる成分を辺で結べば真、すでに連結なら偽 | 同上 |
| `tree.cut(u,v)` | `bool`。辺を削除できれば真、辺が存在しなければ偽 | 同上 |
| `tree.get(v)` | `T`。頂点の値 | 同上 |
| `tree.set(v,x)` | 頂点値を $x$ に置換 | 同上 |
| `tree.add_subtree(v,p,x)` | 指定部分木の全頂点に $x$ を加算 | 同上 |
| `tree.subtree_sum(v,p=-1)` | `T`。指定部分木の和 | 同上 |

## 計算方法

各成分の巡回Euler TourをTreapで保持します。辺の往路と復路の間に対象部分木が現れるため、Treapを分割して一様加算できます。領域は $O(N+1)$ です。

## 使用例

```cpp
Graph g={{{1,4}},{{0,4},{2,9}},{{1,9}}};
DynamicSubtreeAddSum<> tree(g,vl{2,3,7});
tree.add_subtree(1,0,-1);
assert(tree.subtree_sum(1,0)==8);
bool cut_ok=tree.cut(1,2);
bool link_ok=tree.link(0,2);
assert(cut_ok&&link_ok&&tree.subtree_sum(2,0)==6);
```

## 関連問題

- [Library Checker — Dynamic Tree Subtree Add Subtree Sum](https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum)
