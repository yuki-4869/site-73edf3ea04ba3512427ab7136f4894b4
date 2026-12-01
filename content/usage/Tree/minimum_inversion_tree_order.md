# 根付き木の転倒費用最小順序

[C++コード](../../../Tree/minimum_inversion_tree_order.cpp)

親が子より先に現れる頂点順のうち、先行頂点と後続頂点の組ごとの費用を最小にします。

## 前提条件

- 頂点は0始まり、親配列では根だけを `-1` にします。隣接リスト版は辺を両方向に登録し、`root` を指定します。`Graph` の辺重みは使いません。
- 先行頂点 $u$、後続頂点 $v$ の費用は $d_u c_v$ です。`c` と `d` は長さ $N$ の非負整数列で、それぞれ総和を `LLONG_MAX` 以下とします。
- 返す最適な順が複数ある場合はいずれか1つです。空入力は費用0、空順序です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `minimum_inversion_tree_order(parent,c,d)` | `MinimumInversionTreeOrderResult`。親配列は `vl` | $O(N\log(N+2)+1)$ |
| `minimum_inversion_tree_order(g,c,d,root=0)` | 同じ結果を `graph` / `Graph` から求める | 同上 |
| `result.cost` | `__int128`。最小費用 | $O(1)$ |
| `result.order` | `vector<int>`。最小費用を達成する頂点順 | $O(1)$ で参照 |

## 計算方法

頂点のブロックを重みの比 $\sum c/\sum d$ で管理し、比が最大の根以外のブロックを、その親が属するブロックの直後に併合します。ブロック間の費用は先行側の $\sum d$ と後続側の $\sum c$ の積です。比は浮動小数点を使わず比較します。追加領域は $O(N+1)$ です。

## 使用例

```cpp
auto result=minimum_inversion_tree_order(vl{-1,0,0},vl{0,0,1},vl{0,1,0});
assert(result.cost==0&&(result.order==vector<int>{0,2,1}));
```

## 関連問題

- [Library Checker — Rooted Tree Topological Order with Minimum Inversions](https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions)
- [AtCoder AGC023 F — 01 on Tree](https://atcoder.jp/contests/agc023/tasks/agc023_f)
