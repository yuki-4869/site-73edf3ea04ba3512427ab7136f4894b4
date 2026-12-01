# 根付き木の転倒費用最小順序

[C++コード](../../../Tree/minimum_inversion_tree_order.cpp)

親が子より先に現れる頂点順のうち、先行頂点と後続頂点の組ごとの費用を最小にします。

## 前提条件

頂点は0始まりです。`c`、`d` は長さ $N$ の非負整数列で、それぞれの総和が `LLONG_MAX` 以下になるようにします。祖先が子孫より先に出る頂点順のうち、先行頂点 $u$ と後続頂点 $v$ の全組に対する $d_u c_v$ の総和を最小にします。

## API

### minimum_inversion_tree_order

```cpp
MinimumInversionTreeOrderResult minimum_inversion_tree_order(
    const vl& parent, const vl& c, const vl& d);
MinimumInversionTreeOrderResult minimum_inversion_tree_order(
    const graph& g, const vl& c, const vl& d, int root = 0);
MinimumInversionTreeOrderResult minimum_inversion_tree_order(
    const Graph& g, const vl& c, const vl& d, int root = 0);
```

親配列版は根だけを `-1` とし、他の頂点は親の番号を指定します。隣接リスト版は各辺を両方向に登録した無向木を `root` で根付きにします。`Graph` の辺重みは使いません。空入力の費用は0、順序は空です。

**計算量**　時間 $O(N\log N)$、追加領域 $O(N)$。

### MinimumInversionTreeOrderResult

| メンバー | 内容 |
| --- | --- |
| `cost` | `__int128`。最小費用 |
| `order` | `vector<int>`。最小費用を達成する頂点順を1つ |

## 計算方法

入れ替え時の費用差で隣接ブロックの順序を比較し、選んだブロックをその親側に順に結合します。ブロックの比較には `c` と `d` の総和を使います。

## 使用例

```cpp
auto result=minimum_inversion_tree_order(vl{-1,0,0},vl{0,0,1},vl{0,1,0});
assert(result.cost==0&&(result.order==vector<int>{0,2,1}));
```

## 関連問題

- [Library Checker — Rooted Tree Topological Order with Minimum Inversions](https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions)
- [AtCoder AGC023 F — 01 on Tree](https://atcoder.jp/contests/agc023/tasks/agc023_f)
