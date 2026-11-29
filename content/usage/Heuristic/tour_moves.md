# 巡回路の交換・挿入近傍

閉じた巡回路の交換・移動を扱います。配列には頂点IDを巡回順に並べ、末尾から先頭にも辺があるとみなします。`distance(u,v)` は有向コストにも対応します。対称コストでの区間反転は [巡回路2-opt](two_opt.md) を使います。差分の型はコスト型に従い、減算と合計を表せる符号付き整数などを使います。

## API

### tour_swap_delta

```cpp
template<class Distance> auto tour_swap_delta(std::span<const int> tour, std::size_t i, std::size_t j, Distance&& distance);
```

添字 `i,j` の頂点を交換したときのコスト差（変更後−変更前）を返します。配列は参照だけで読むため、採用時は自分で交換します。

**制約**

- `i,j` は `[0,tour.size())`。

**計算量**　コスト評価を定数時間として $O(1)$

### tour_relocate_delta

```cpp
template<class Distance> auto tour_relocate_delta(std::span<const int> tour, std::size_t from, std::size_t after, Distance&& distance);
```

元の添字 `from` の頂点を、元の添字 `after` の頂点の直後に移した場合のコスト差を返します。同一点指定やもともと直後にある場合、差は0です。

**制約**

- `from,after` は移動前の `[0,tour.size())`。

**計算量**　コスト評価を定数時間として $O(1)$

### tour_relocate

```cpp
void tour_relocate(std::span<int> tour, std::size_t from, std::size_t after);
```

`tour_relocate_delta` と同じ移動を配列に反映します。`after` は元の配列の添字です。

**制約**

- `from,after` は移動前の `[0,tour.size())`。

**計算量**　$O(|\text{from}-\text{after}|+1)$

## 使用例

```cpp
vector<int> tour{0,1,2,3};
auto cost = [](int u,int v) -> long long { return 1LL*u*v*v; };
assert(ahc::tour_relocate_delta(tour,1,2,cost) == -11);
ahc::tour_relocate(tour,1,2);
assert(tour == (vector<int>{0,2,1,3}));
```
