# 最大独立集合（半分全列挙）

互いに辺で結ばれていない頂点を最大個数選び、その頂点集合を復元します。

## API

### maximum_independent_set

```cpp
std::vector<int> maximum_independent_set(int n, const std::vector<std::pair<int,int>>& edges);
```

`edges` に無向辺を登録します。最大独立集合の頂点を0始まりの昇順で返します。自己ループを持つ頂点は候補から外し、多重辺も扱います。頂点を二分し、一方の部分集合 DP をもう一方から参照します。

**制約**

- `0 <= n <= 40`、各端点は `[0,n)`。無向辺は片方向の登録でよい。

**計算量**　時間 $O(M+2^{\lceil N/2\rceil})$、領域 $O(N+2^{\lceil N/2\rceil})$。

頂点を左右に分けます。右側の各部分集合で選べる最大個数を前計算し、左側の探索では、残り候補を全て選んでも最良値を超えない枝を打ち切ります。

## 隣接リスト入力

`maximum_independent_set(g)` に `graph` / `Graph` を渡せます。頂点数は40以下です。 `Graph` の辺重みは使いません。
無向辺は両方向に登録し、自己ループ1本は同じ行に2項目で記します。 自己ループのある頂点は独立集合に含めません。変換は $O(N+M+1)$ です。

## 使用例

```cpp
auto selected=maximum_independent_set(4,{{0,1},{1,2},{2,3}});
if(selected.size()!=2)std::abort();

{
    graph input={{0,0,1},{0,2},{1}};
    assert(maximum_independent_set(input).size()==1);
}
```

[Library Checker・最大独立集合（半分全列挙）](https://judge.yosupo.jp/problem/maximum_independent_set)
