# 最小全域森（クラスカル法）

無向重み付きグラフの最小全域森を求めます。連結グラフでは最小全域木を返し、孤立点も1成分に数えます。

## API

### kruskal

```cpp
KruskalResult kruskal(ll n,const vector<tu>& edges);
```

`edges[id]` は `tu{u,v,w}` の順です。自己ループは除外し、多重辺は別の辺として扱います。重みの小さい順、同じ重みなら入力順に採用できる辺を選びます。

**制約**

- 頂点数は `[0,INT_MAX]`、端点は `[0,n)`。重みは負を含む `long long` 全域。
- `codecf` では `<atcoder/dsu>` を追加。

**計算量**　時間 $O(N+M\log(M+1))$、領域 $O(N+M)$。

### KruskalResult

```cpp
LL weight=0;
ll components=0;
vl edge_ids;
```

`weight` は採用辺の総重み（`LL` は `__int128`）、`components` は成分数、`edge_ids` は採用順の0始まり入力辺IDです。空のグラフなら重み0、成分数0、辺なしです。

**計算量**　各参照 $O(1)$。辺リストは長さ `n-components`。

## 使用例

```cpp
vector<tu> edges={{0,1,4},{0,1,-2},{1,2,3},{0,2,3},{3,3,-9}};
auto forest=kruskal(4,edges);

assert(forest.weight==1);
assert(forest.components==2);
assert((forest.edge_ids==vl{1,2}));

Graph tree(4);
for(ll id:forest.edge_ids){
    auto [u,v,w]=edges[id];
    tree[u].push_back({v,w});
    tree[v].push_back({u,w});
}
```

頂点0・1・2を重み−2と3の辺でつなぎ、頂点3は孤立点として残ります。重み3の候補のうち、先に入力した辺が採用されます。

## アルゴリズム

各頂点が別々の成分に属する状態から始めます。辺を重み順に見て、両端点が異なる成分に属しているときだけ採用し、Union-Findで両成分を併合します。採用済みの辺で作った成分とその外側を結ぶ辺のうち、次に採用する辺は最も軽いものの1つです。カット性により、その辺を採用しても最適な森を完成できます。全辺を処理すると、元のグラフで連結な頂点は同じ成分にまとまります。

## 検証

小規模グラフでは辺集合を全列挙し、連結性を保つ森の最小重みと照合しました。負重み、同じ重みの辺、多重辺、自己ループ、空グラフ、孤立点、llの範囲を超える合計を確認しました。
