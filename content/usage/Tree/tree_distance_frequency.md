# 木の距離別頂点対数

無向木の頂点対を、間にある辺の本数ごとに数えます。先に [重心分解](centroid_decomposition.md) を貼ります。

## API

### tree_distance_frequency

```cpp
std::vector<long long> tree_distance_frequency(const graph& g);
std::vector<long long> tree_distance_frequency(const Graph& g);
```

`g` は無向木の隣接リストです。`Graph` の辺重みは使わず、距離は辺数で数えます。戻り値は長さ $N$ で、`result[d]` は異なる2頂点からなる距離 `d` の無順序対の個数です。`result[0]` は0。空の入力は空配列を返します。重心ごとに深さの頻度を畳み込み、同じ枝内で完結する組を引きます。頻度列の自乗は順NTTを1回だけ行います。係数の上限は頻度の合計と最大頻度の積です。1つの法で正確に復元できるときはその剰余を使い、上限が法以上なら2つの法から中国剰余定理で復元します。

**制約**

- 非空なら連結な無向木。各辺を両方向に登録し、頂点は0始まり。
- $N\le 2^{23}$。`codecf` では `<atcoder/convolution>` を追加。

**計算量**　時間 $O(N\log^2(N+2))$、領域 $O(N\log(N+2))$。

## 使用例

```cpp
graph g={{1},{0,2},{1,3},{2}};
auto count=tree_distance_frequency(g);
if(count!=std::vector<long long>{0,3,2,1})std::abort();
graph path(101);
for(int v=1;v<101;++v){path[v-1].push_back(v);path[v].push_back(v-1);}
auto path_count=tree_distance_frequency(path);
if(path_count[65]!=36||path_count[100]!=1)std::abort();
Graph weighted={{{1,7}},{{0,7},{2,-1}},{{1,-1}}};
assert((tree_distance_frequency(weighted)==vl{0,2,1}));
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance)
