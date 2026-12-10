# 有向オイラー閉路の個数

[C++コード](../../../Graph/eulerian_circuit_count.cpp)

有向グラフの全辺をちょうど一度通る閉路を、巡回シフトを同一視して数えます。

## 前提条件

[行列式・逆行列](../LinearAlgebra/matrix_det_inverse.md)、[全域木数](spanning_tree_count.md) をこの順に先に貼り付けます。`Field` は素数法のmodintなどの体で、既定は `mint` です。

頂点は0始まりです。有向多重辺と自己ループは入力項目ごとに区別します。オイラー閉路はすべての辺をちょうど1回通って始点に戻る巡回で、開始位置の回転を同一視します。

## API

### eulerian_circuit_count

```cpp
Field eulerian_circuit_count<Field>(int n, const vp& edges);
Field eulerian_circuit_count<Field>(const graph& g);
Field eulerian_circuit_count<Field>(const Graph& g);
```

辺列は `{from,to}` の列です。隣接リストでは各項目が有向辺1本で、`Graph` の重みは使いません。頂点番号は `0..n-1` とします。

辺が空なら空閉路1通りを返します。入次数と出次数が異なる頂点がある場合や、孤立点を除いた辺を1つの閉路で回れない場合は0です。戻り値は `Field` 上での個数です。

**計算量**　辺数を $M$、孤立点を除く頂点数を $V$ として、時間 $O(N+M+V^3)$、領域 $O(N+M+V^2)$。

## 計算方法

回転の代表として入力中の特定の辺を先頭に固定します。BEST定理に従い、その辺の始点へ向かう有向全域木数と $\prod_v(\deg^+(v)-1)!$ の積を求めます。全域木数は行列木定理で計算します。

孤立点以外の全頂点で入次数・出次数がともに1なら、グラフは互いに素な有向閉路の集まりです。1頂点から後続をたどり、全頂点を一周できれば1、途中で元の頂点へ戻れば0です。この場合は $O(N+M)$ 時間です。

## 使用例

```cpp
graph g={{1,1},{0,0},{}};
assert(eulerian_circuit_count(g)==2);
```

## 関連問題

- [Library Checker — Counting Eulerian Circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits)
