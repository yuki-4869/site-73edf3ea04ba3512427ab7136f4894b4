# 木の距離別頂点対数

無向木の頂点対を、間にある辺の本数ごとに数えます。先に [重心分解](centroid_decomposition.md) を貼ります。

## API

### tree_distance_frequency

```cpp
std::vector<long long> tree_distance_frequency(const graph& g);
std::vector<long long> tree_distance_frequency(const Graph& g);
```

`result[d]` は距離がちょうど `d` 辺の、異なる2頂点の無順序対の個数です。非空入力では長さ $N$ で、`result[0]=0`。全要素の和は $\binom N2$ です。空入力は空配列です。

**制約**

- 頂点は0始まり。非空なら連結な無向木とし、各辺を両方向に登録します。
- `Graph` の重みは距離に使いません。重みが0や負でも、各辺を1本として数えます。
- $N\le 2^{23}$。`codecf` では `<atcoder/convolution>` を追加します。

**計算量**　時間 $O(N\log^2 N)$、領域 $O(N\log N)$。

重心ごとに、重心を通る頂点対を距離の頻度列の畳み込みで数えます。同じ枝内にある対の寄与を引きます。係数上界から剰余1つで復元できるかを判断し、必要なときは2つの法からCRTで整数に戻します。

木がパスなら距離 $d\ge 1$ の頂点対は $N-d$ 組です。端からの走査でパスを確認して答えを直接求め、時間・領域ともに $O(N)$ です。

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
