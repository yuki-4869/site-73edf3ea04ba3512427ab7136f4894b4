# 最小 Steiner 木

非負重みの無向グラフで、指定した全頂点をつなぐ最小コストの木を求めます。木は指定外の頂点を通っても構いません。

## API

### minimum_steiner_tree

```cpp
std::optional<SteinerTreeResult> minimum_steiner_tree( int n, const std::vector<std::tuple<int,int,long long>>& edges, std::vector<int> terminals);
```

`edges` の要素は `{u,v,w}` で、`terminals` は必ず連結する頂点の列です。指定頂点は重複を取り除きます。0個か1個なら重み0・辺なし。連結不可能、または最小重みが `LLONG_MAX` 以上なら `nullopt` を返します。

**制約**

- `n >= 0`、辺数は `INT_MAX` 以下。頂点と端点は0始まりで `[0,n)`。
- 重みは非負、指定頂点は重複除外後20個以下。
- `codecf` では `<atcoder/dsu>` を追加。

**計算量**　異なる指定頂点数 $K$ として、時間 $O(3^K N+2^K(N+M)\log(N+M))$、領域 $O(2^K N+M)$。

指定頂点集合を2つに分ける際は左右の入れ替えを省きます。各集合の最短路計算では有限の暫定距離をまとめてヒープ化し、その領域を使い回します。

### SteinerTreeResult

```cpp
long long weight = 0;
std::vector<int> edge_ids;
```

`weight` が最小総重み、`edge_ids` が採用した辺の0始まりの入力添字列です。

**計算量**　各参照 $O(1)$

## 隣接リスト入力

```cpp
std::optional<SteinerTreeResult> minimum_steiner_tree(
    const graph& g, std::vector<int> terminals);
std::optional<SteinerTreeResult> minimum_steiner_tree(
    const Graph& g, std::vector<int> terminals);
```

`terminals` の指定頂点をすべて結ぶ最小重みの木を求めます。指定頂点には同じ番号を複数含められます。`graph` の各辺は重み1、`Graph` は非負の辺重みを使います。

無向辺は両方向に登録し、自己ループ1本は同じ行に2項目で記します。`u<v` の項目と各自己ループの最初の項目を、頂点順・行内順に読んで辺番号を付けます。結果の `edge_ids` はこの番号で、指定頂点が別成分なら `nullopt` です。

入力変換に $O(N+M)$ 時間、$O(M)$ 領域を使います。

指定頂点を1つ固定し、残りだけを部分集合DPの添字に使います。最後は固定した頂点に到達した最小コストを返します。

## nullopt の扱い

`minimum_steiner_tree` は指定頂点を結べない場合、または最小重みが `LLONG_MAX` 以上の場合に `nullopt` を返します。指定頂点が1個なら重み `0`、採用辺なしで成功します。辺の有無だけでは成否を判定できません。

```cpp
auto tree = minimum_steiner_tree(3,{{0,1,4}},{0,1});
if (tree) cout << tree->weight << '\n';  // 4
else cout << "Impossible\n";
assert(!minimum_steiner_tree(3,{{0,1,4}},{0,2}));
auto single = minimum_steiner_tree(3,{{0,1,4}},{2});
assert(single && single->weight == 0 && single->edge_ids.empty());
```

<!-- optional-reference -->

## 使用例

```cpp
auto result=minimum_steiner_tree(4,{{0,3,1},{1,3,1},{2,3,1},{0,1,9}}, {0,1,2});
if(!result || result->weight!=3 || result->edge_ids.size()!=3)std::abort();

{
    Graph input={{{1,6}},{{0,6},{2,4}},{{1,4}}};
    const auto tree=minimum_steiner_tree(input,vector<int>{0,2});
    assert(tree && tree->weight==10);
}
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/minimum_steiner_tree)
