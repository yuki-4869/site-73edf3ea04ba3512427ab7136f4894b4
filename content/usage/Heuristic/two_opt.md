# 最近傍法・巡回路2-opt

閉じた巡回路のコスト評価と2-optです。巡回路には頂点IDを並べ、先頭を末尾に重ねず、末尾から先頭への辺も含めます。差分を使うので符号付きのコスト型を選び、加減算が型の範囲に収まるようにします。

## API

### nearest_neighbor_tour

```cpp
template<class Distance> std::vector<int> nearest_neighbor_tour(int n, int start, Distance&& distance);
```

`start` を先頭に、現在位置から未訪問の頂点で距離が最小のものを選び続けて初期巡回を作ります。未訪問の頂点だけを番号順に調べるので、同距離なら頂点番号が小さい方を先に選びます。

**制約**

- `n > 0` なら `0 <= start < n`。空の巡回は `n=0,start=0`。

**計算量**　時間 $O(N^2+1)$、領域 $O(N+1)$

### cycle_cost

```cpp
template<class Distance> auto cycle_cost(std::span<const int> tour, Distance&& distance);
```

閉路の全辺のコストの和を返します。巡回路の長さが0または1なら0です。

**計算量**　$O(N+1)$

### two_opt_delta

```cpp
template<class Distance> auto two_opt_delta(std::span<const int> tour, std::size_t left, std::size_t right, Distance&& distance);
```

半開区間 `[left,right)` を反転したときのコスト差（反転後−反転前）を返します。長さ1以下または全体の反転では0です。

**制約**

- 対称距離 `distance(u,v)==distance(v,u)`。
- `0 <= left <= right <= tour.size()`

**計算量**　$O(1)$

### two_opt_first_improvement

```cpp
template<class Distance> bool two_opt_first_improvement( std::span<int> tour, Distance&& distance, std::remove_cvref_t<std::invoke_result_t<Distance&, int, int>> epsilon = 0 );
```

コストが `epsilon` を超えて減る反転を探索し、先頭の頂点を固定し、最初に見つかった1手だけを反映して `true` を返します。なければ `false` です。

**制約**

- 対称距離を使用し、`epsilon >= 0`。

**計算量**　距離評価を定数時間として最悪 $O(N^2+1)$。

## 使用例

```cpp
vector<pair<int,int>> points{{0,0},{4,0},{0,4},{4,4}};
auto distance = [&](int u,int v) -> long long {
    return llabs(1LL*points[u].first-points[v].first)
         + llabs(1LL*points[u].second-points[v].second);
};
auto tour = ahc::nearest_neighbor_tour(points.size(), 0, distance);
while (ahc::two_opt_first_improvement(tour, distance)) {}
assert(ahc::cycle_cost(tour, distance) == 16);
```
