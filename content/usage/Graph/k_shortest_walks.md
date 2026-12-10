# K本の最短歩道

[C++コード](../../../Graph/k_shortest_walks.cpp)

有向グラフの始点から終点までのウォークを、長さが短いものから最大K本数えます。

## 前提条件

頂点は0始まりで、辺重みは非負です。ウォークは辺を順にたどる経路で、同じ頂点・辺の再訪を許します。たどる辺の列が異なれば、長さが等しい場合も別々に数えます。

## API

### k_shortest_walks

```cpp
std::vector<__int128> k_shortest_walks(
    int n, const std::vector<tu>& edges, int source, int target, int k);
std::vector<__int128> k_shortest_walks(const graph& g, int source, int target, int k);
std::vector<__int128> k_shortest_walks(const Graph& g, int source, int target, int k);
```

`source` から `target` へ向かう短い順のウォーク長を最大 `k` 件返します。存在する件数が足りなければ返り値は短くなり、到達不能なら空です。`source==target` では長さ0の空ウォークを含めます。`k=0` の結果は空です。

辺列は `{from,to,weight}` の列。隣接リストの各項目は有向辺1本で、`graph` の各辺は重み1とします。両端と始点・終点を有効な頂点とし、$k\ge0$ とします。

**計算量**　辺数 $M$、要求件数 $K$ として、時間 $O((N+M)\log M+K\log K)$、領域 $O(M+N\log M+K)$。

## 計算方法

逆向きの辺を重みとともに連続領域へ格納します。終点から逆向きのDijkstraで最短距離を求め、各辺を通るときに最短距離から増える長さを計算します。最短路の木に沿う候補を永続ヒープで共有し、優先度付きキューで増分の小さい順に列挙します。

`k=1` では逆向きDijkstraのキューから始点の確定距離を取り出した時点で返します。隣接リストの構築と入力の検査は全辺について行います。

## 使用例

```cpp
Graph g={{{1,2},{1,5}},{}};
auto lengths=k_shortest_walks(g,0,1,3);
assert((lengths==vector<__int128>{2,5}));
```

## 関連問題

- [Library Checker — K Shortest Walk](https://judge.yosupo.jp/problem/k_shortest_walk)
