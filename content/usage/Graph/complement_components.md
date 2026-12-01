# 補グラフの連結成分

元のグラフで辺がない異なる頂点対をつなぎ、補グラフの連結成分を求めます。補グラフの辺は構築しません。

## API

### complement_components

```cpp
std::vector<std::vector<int>> complement_components(int n, const std::vector<std::pair<int,int>>& edges);
```

`edges` に元の無向グラフの辺を列挙します。戻り値の外側は連結成分の並び、内側はその成分の頂点列です。成分の順序・成分内の順序は任意。自己ループは無視し、多重辺にも対応します。元のグラフの隣接頂点を1本の配列に並べ、各頂点の隣接区間だけを読みます。未訪問頂点を連結リストで管理します。

**制約**

- `n >= 0`、各端点は0始まりで `[0,n)`。無向辺は片方向の登録でよい。

**計算量**　時間・領域 $O(N+M)$。

未確定の頂点集合が空になった時点で、探索済みの頂点に残る隣接辺の確認を省きます。

## 隣接リスト入力

`complement_components(g)` は `graph` / `Graph` から補グラフの連結成分を返します。無向辺は両方向に登録し、辺重みと自己ループは使いません。時間・追加領域は $O(N+M+1)$ です。

## 使用例

```cpp
auto components=complement_components(3,{{0,1},{0,2}});
if(components!=std::vector<std::vector<int>>{{0},{1,2}})std::abort();

{
    graph input={{1,2},{0},{0}};
    assert((complement_components(input)==vector<vector<int>>{{0},{1,2}}));
}
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/connected_components_of_complement_graph)
