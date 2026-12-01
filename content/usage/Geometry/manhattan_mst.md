# マンハッタン最小全域木

整数座標の点を完全グラフの頂点とみなし、各辺の重みを Manhattan 距離 $|x_i-x_j|+|y_i-y_j|$ として最小全域木を求めます。

## API

### manhattan_mst

```cpp
ManhattanMSTResult manhattan_mst(const std::vector<std::pair<long long,long long>>& points);
```

`points[i]={x,y}` は頂点 `i` の座標です。同座標の入力は別々の頂点として扱います。座標変換と掃き出しで候補辺を絞り、Kruskal 法で全域木を構成します。

座標の絶対値がすべて $\lfloor\mathrm{LLONG\_MAX}/4\rfloor$ 以下なら候補辺の計算に符号付き64ビット整数を使います。広い座標範囲では符号付き128ビット整数を使い、総重みはどちらでも `__int128` で返します。

**制約**

- 点数は `INT_MAX` 以下。各座標は `long long` の全範囲。
- `codecf` では `<atcoder/dsu>` を追加。

**計算量**　時間 $O(N\log(N+1))$、領域 $O(N)$。

### ManhattanMSTResult

```cpp
__int128 weight = 0;
std::vector<std::pair<int,int>> edges;
```

`weight` は全域木の総重み。`edges` の各要素は、採用した辺の端点を0始まりの入力添字で表します。点が0個または1個なら重み0、辺は空です。

**計算量**　各参照 $O(1)$、辺の走査 $O(N)$

掃き出しの有効座標を圧縮し、64ビットずつの階層ビット集合で次に有効な座標を探します。

## 使用例

```cpp
auto tree=manhattan_mst({{0,0},{2,0},{2,1}});
if(tree.weight!=3 || tree.edges.size()!=2)std::abort();
```

[Library Checker・マンハッタン最小全域木](https://judge.yosupo.jp/problem/manhattanmst)
