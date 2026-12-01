# 動的な森の部分木加算・部分木和

[C++コード](../../../Tree/dynamic_subtree_add_sum.cpp)

辺を追加・削除できる無向森で、親の向きを指定して部分木への加算と部分木和を処理します。

## 前提条件

頂点は0始まりで、辺を追加・削除しながら無向森を維持します。`T` の既定は `ll`。零値の構築・加算と頂点数との乗算が必要です。整数型では頂点値、遅延値、集約値が型の範囲に収まるようにします。

## API

### コンストラクタ

| 呼び出し | 初期状態 | 計算量 |
| --- | --- | --- |
| `DynamicSubtreeAddSum<T> tree(N)` | 孤立頂点 `N` 個、全値0 | $O(N)$ |
| `DynamicSubtreeAddSum<T> tree(values)` | 辺なし、`vector<T>` の各値で初期化 | $O(N)$ |
| `DynamicSubtreeAddSum<T> tree(g)` | `graph` / `Graph` の辺を初期登録、全値0 | 期待 $O(N\log N)$ |
| `DynamicSubtreeAddSum<T> tree(g,values)` | 初期辺と各頂点の値を指定 | 期待 $O(N\log N)$ |

隣接リストは各辺を両方向に登録した無向森です。自己ループ・平行辺は避けます。`Graph` の辺重みは使いません。`values` を渡す場合は頂点数と長さを一致させます。頂点数は `INT_MAX/3` 以下です。

### link / cut / 連結性

| 呼び出し | 動作・返り値 |
| --- | --- |
| `tree.link(u,v)` | 異なる成分を結ぶ辺を追加し `true`。同じ成分なら `false` |
| `tree.cut(u,v)` | 辺 `{u,v}` を削除できれば `true`。その辺がなければ `false` |
| `tree.same(u,v)` | `bool`。同じ成分なら真 |
| `tree.component_size(v)` | `int`。`v` の成分の頂点数 |
| `tree.size()` | `int`。森全体の頂点数。$O(1)$ |

`size()` 以外は各期待 $O(\log N)$。

### get / set / add_subtree / subtree_sum

| 呼び出し | 動作・返り値 |
| --- | --- |
| `tree.get(v)` | `T`。現在の頂点値を取得 |
| `tree.set(v,x)` | 頂点値を `x` に代入 |
| `tree.add_subtree(v,p,x)` | `p` を親と見たときの `v` 側の部分木に `x` を加算 |
| `tree.subtree_sum(v,p=-1)` | `T`。同じ部分木の頂点値の総和 |

`p=-1` は `v` の連結成分全体を指定します。それ以外は `p` と `v` が現在の辺で直接つながっている必要があります。部分木には `v` 自身も含みます。成分全体への加算は `tree.add_subtree(v,-1,x)`。各期待 $O(\log N)$。

## 計算方法

Euler Tour Treeを乱択Treapで保持します。辺を境にツアーを分割して、頂点値の和と範囲加算を処理します。領域は $O(N)$ です。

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
