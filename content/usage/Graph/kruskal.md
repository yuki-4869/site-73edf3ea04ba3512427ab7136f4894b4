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

**計算量**　安定基数ソートを使うときは時間 $O(N+M\alpha(N))$。小さい入力で比較ソートを使うときは時間 $O(N+M\log M)$。領域はどちらも $O(N+M)$。$\alpha$ は逆アッカーマン関数です。

### KruskalResult

```cpp
LL weight=0;
ll components=0;
vl edge_ids;
```

`weight` は採用辺の総重み（`LL` は `__int128`）、`components` は成分数、`edge_ids` は採用順の0始まり入力辺IDです。空のグラフなら重み0、成分数0、辺なしです。

**計算量**　各参照 $O(1)$。辺リストは長さ `n-components`。

## 隣接リスト入力

```cpp
KruskalResult kruskal(const graph& g);
KruskalResult kruskal(const Graph& g);
```

`graph` では各辺の重みを1とし、`Graph` では各項目の `{行き先,重み}` を使います。無向辺を両方向に登録し、自己ループ1本は同じ行に2項目とします。辺番号は `u<v` の項目と各自己ループの最初の項目を頂点順・行内順に読んだ順です。結果の `edge_ids` はこの番号を採用順に並べます。

入力変換に時間 $O(N+M)$、追加領域 $O(M)$ を使います。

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

{
    Graph input={{{1,8},{2,2}},{{0,8},{2,3}},{{0,2},{1,3}}};
    auto forest=kruskal(input);
    assert(forest.weight==5 && forest.components==1);
}
```

頂点0・1・2を重み−2と3の辺でつなぎ、頂点3は孤立点として残ります。重み3の候補のうち、先に入力した辺が採用されます。

## アルゴリズム

各頂点が別々の成分に属する状態から始めます。辺を重み順に見て、両端点が異なる成分に属しているときだけ採用し、Union-Findで両成分を併合します。採用済みの辺で作った成分とその外側を結ぶ辺のうち、次に採用する辺は最も軽いものの1つです。カット性により、その辺を採用しても最適な森を完成できます。自己ループを除いた辺が4096本以上なら、64ビットの符号付き重みを順序を保つ符号なしキーに直し、バイト単位で安定基数ソートします。全キーで一致する桁の処理を省きます。安定ソートで同じ重みの入力順を保ちます。基数ソート用にキーと辺番号の作業配列を持ちます。全頂点が1成分にまとまった時点で辺の走査を終えます。

## 検証

小規模グラフでは辺集合を全列挙し、連結性を保つ森の最小重みと照合しました。負重み、同じ重みの辺、多重辺、自己ループ、空グラフ、孤立点、llの範囲を超える合計を確認しました。
