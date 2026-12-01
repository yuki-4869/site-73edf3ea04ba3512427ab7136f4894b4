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

**計算量**　時間 $O((N+M)\log(N+1))$、領域 $O(N+M)$。

始点から到達できる頂点の入辺を連続領域に置き、半支配頂点ごとの処理待ちは添字配列で管理します。

## 隣接リスト入力

`dominator_tree(g,root)` に `graph` または `Graph` を渡せます。各項目は有向辺1本で、重みは使いません。内部形式への変換は $O(N+M+1)$ 時間・領域です。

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
