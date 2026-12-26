# 0-1 BFS・Dial法

非負の小さい整数重みで、複数の始点からの最短距離と経路を求めます。`edges[v]` の要素は `{行き先,重み}` です。片方向の登録は有向辺として扱います。頂点は0始まりで、始点集合には重複や空集合を指定できます。以下、頂点数を $N$、辺数を $M$、始点数を $S$ とします。

## API

### dial_shortest_paths

```cpp
BoundedShortestPaths dial_shortest_paths( const std::vector<std::vector<std::pair<int,int>>>& edges, std::span<const int> starts, int max_edge );
```

`max_edge` を重みの上限として多始点最短路を計算します。循環バケットを使い、上限が4096以上で実際にも重み4096以上の辺がある場合は radix heap に切り替えます。循環バケットに使う上限が31以上なら、空のバケットをビット集合で飛ばします。

**制約**

- 頂点数は `INT_MAX` 以下、全頂点は `[0,N)`、全辺重みは `[0,max_edge]`。

**計算量**　$C=\text{max\_edge}$ として、循環バケットは時間 $O(N+M+S+NC)$・領域 $O(N+M+C)$。radix heap は距離を管理するビットの層数を $D$ として時間 $O((N+M)D+S)$・領域 $O(N+M)$。最小距離と等しいキーを保持するバケットも1層に数えます。

### zero_one_bfs

```cpp
BoundedShortestPaths zero_one_bfs( const std::vector<std::vector<std::pair<int,int>>>& edges, std::span<const int> starts );
```

重みが0か1の場合の多始点最短路です。

**制約**

- 全頂点は `[0,N)`、全辺重みは0または1。

**計算量**　時間 $O(N+M+S)$、追加領域 $O(N+M)$

### distance / parent

```cpp
std::vector<long long> distance;
std::vector<int> parent;
```

`distance[v]` は最も近い始点からの距離で、到達不能なら `-1`。`parent[v]` は最短経路の直前の頂点で、始点と到達不能頂点では `-1` です。

**計算量**　参照 $O(1)$

### path

```cpp
std::optional<std::vector<int>> path(int target) const;
```

始点から `target` までの頂点列を両端込みで返します。到達不能なら `nullopt`。同じ距離の経路が複数ある場合はいずれか1つです。

**制約**

- `0 <= target < N`

**計算量**　経路長を $L$ として $O(L)$

## nullopt の扱い

`zero_one_bfs` と `dial_shortest_paths` の結果で、`path(t)` は未到達なら `nullopt` です。始点には頂点1個の経路が入ります。`parent[t]` はいずれも `-1` になるので、経路の有無で区別します。

```cpp
vector<vector<pair<int,int>>> g(3);
g[0] = {{1,0}};
array<int,1> starts{0};
auto result = ahc::zero_one_bfs(g,starts);
auto route = result.path(1);
if (route) cout << route->size()-1 << '\n';  // 辺数 1、距離 0
auto start = result.path(0);
assert(start && start->size() == 1);
assert(!result.path(2));
```

<!-- optional-reference -->

## 使用例

```cpp
vector<vector<pair<int,int>>> edges{{{1,1},{2,0}},{},{{1,0}}};
array<int,1> starts{0};
auto result = ahc::zero_one_bfs(edges,starts);
assert(result.distance[1] == 0);
assert(*result.path(1) == (vector<int>{0,2,1}));
```
