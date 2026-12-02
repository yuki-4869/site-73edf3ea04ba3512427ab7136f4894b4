# 支配木（Dominator Tree）

始点から頂点 $v$ に至るすべての経路に $u$ が含まれるとき、$u$ は $v$ を支配します。各頂点から自身を除いた最も近い支配頂点を求めます。

## API

### dominator_tree

```cpp
std::vector<int> dominator_tree(const std::vector<std::vector<int>>& graph, int root);
```

`graph[v]` は `v` から出る辺の行き先です。戻り値の `result[v]` が支配木上の親で、根 `root` の値は根自身、非到達の頂点は `-1` です。反復DFSと経路圧縮で Lengauer–Tarjan 法を実行します。

**制約**

- グラフは有向・非空、`graph.size() < INT_MAX`。
- 始点と各行き先は0始まりで `[0,N)`。自己ループと多重辺は可。

**計算量**　時間 $O((N+M)\log N)$、領域 $O(N+M)$。

始点から到達できる頂点の入辺を連続領域に置き、半支配頂点ごとの処理待ちは添字配列で管理します。

## 隣接リスト入力

```cpp
std::vector<int> dominator_tree(const graph& g, int root);
std::vector<int> dominator_tree(const Graph& g, int root);
```

基本テンプレートの隣接リストを渡せます。各行の項目は頂点から出る有向辺で、`Graph` では `{行き先,重み}` の第1要素を使います。結果は `vector<vector<int>>` 版と同じです。`root` と行き先は0始まりの有効な頂点とし、空グラフは使えません。graph / Graph の行き先は入力の隣接リストから読み取ります。

## 使用例

```cpp
std::vector<std::vector<int>> g={{1,2},{3},{3},{},{}};
auto parent=dominator_tree(g,0);
if(parent!=std::vector<int>{0,0,0,0,-1})std::abort();

{
    Graph input={{{1,2},{2,7}},{{2,1}},{}};
    assert((dominator_tree(input,0)==vector<int>{0,0,0}));
}
```

頂点 3 には 1 を通る経路と 2 を通る経路があるため、直近支配頂点は 0 です。

[Library Checker・支配木（Dominator Tree）](https://judge.yosupo.jp/problem/dominatortree)
