# 有向オイラー閉路の個数

[C++コード](../../../Graph/eulerian_circuit_count.cpp)

有向グラフの全辺をちょうど一度通る閉路を、巡回シフトを同一視して数えます。

## 前提条件

- [行列式・逆行列](../LinearAlgebra/matrix_det_inverse.md) と [全域木の数え上げ](spanning_tree_count.md) を、この順に貼り付けます。
- 頂点は0始まり。多重辺と自己ループは辺単位で区別します。辺がある場合は、先頭辺を1本指定したときの個数に等しくなります。辺が0本なら空の閉路を1通りと数えます。
- `Field` は素数法のmodintなどの体で、既定は `mint` です。`Graph` の重みは使いません。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `eulerian_circuit_count<Field>(N,edges)` | `Field`。 `vp` の有向辺列を使用 | $O(N+M+V^3+1)$ |
| `eulerian_circuit_count<Field>(g)` | `Field`。 `graph` / `Graph` を使用 | 同上 |

## 計算方法

入次数と出次数が等しくない頂点があれば0です。BEST定理により、孤立頂点を除いたグラフで、固定した辺の始点へ向かう有向全域木の数に $\prod_v(\deg^+(v)-1)!$ を掛けます。$V$ を孤立頂点以外の頂点数として、領域は $O(N+M+V^2+1)$ です。

## 使用例

```cpp
graph g={{1,1},{0,0},{}};
assert(eulerian_circuit_count(g)==2);
```

## 関連問題

- [Library Checker — Counting Eulerian Circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits)
