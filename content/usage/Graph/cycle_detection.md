# 有向・無向グラフの閉路復元

有向・無向グラフで閉路を1つ見つけ、通る頂点と辺IDを返します。複数の閉路がある場合はいずれか1つを返し、なければ `nullopt` を返します。

## API

### directed_cycle

```cpp
inline optional<GraphCycle> directed_cycle(int n,const vector<pair<int,int>>& edges);
```

`edges[e]={u,v}` で有向辺 `u -> v` を登録します。自己ループは長さ1の閉路です。

**制約**

- `n >= 0`、各頂点は `[0,n)`、辺数は `INT_MAX` 以下。

**計算量**　時間・領域 $O(N+M)$

### undirected_cycle

```cpp
inline optional<GraphCycle> undirected_cycle(int n,const vector<pair<int,int>>& edges);
```

`edges[e]={u,v}` で無向辺を1回だけ登録します。自己ループのほか、同じ頂点対の2本の辺でも長さ2の閉路を構成できます。

**制約**

- `n >= 0`、各頂点は `[0,n)`、辺数は `INT_MAX` 以下。

**計算量**　時間・領域 $O(N+M)$

### GraphCycle

```cpp
vector<int> vertices,edge_ids;
```

両配列は同じ長さ $L$ です。頂点列は始点を末尾に繰り返さず、`edge_ids[i]` は `vertices[i]` と `vertices[(i+1)%L]` の間を移動する辺の0始まり入力添字です。

**計算量**　参照 $O(1)$、全走査 $O(L)$

有向・無向ともに、隣接頂点と元の辺番号を頂点ごとに連続した配列へ配置してから深さ優先探索します。

## 隣接リスト入力

`directed_cycle(g)` / `undirected_cycle(g)` に `graph` / `Graph` を渡せます。重みは使いません。処理時間・領域は $O(N+M)$ です。
有向では各項目を頂点順・行内順に辺として読み取ります。無向では、無向辺は両方向に登録し、自己ループ1本は同じ行に2項目で記します。 隣接リスト版の辺番号は、`u<v` の項目と各自己ループの先頭を頂点順・行内順で読んだ順です。
`GraphCycle::edge_ids` はこの順番で付けた番号です。

## nullopt の扱い

`directed_cycle` と `undirected_cycle` は、閉路がないときに `nullopt` を返します。閉路があれば `cycle->vertices` で頂点列、`cycle->edge_ids` で辺番号列を読めます。どちらの入力形式でも同じです。

```cpp
vector<pair<int,int>> edges = {{0,1},{1,2}};
auto cycle = directed_cycle(3,edges);
if (!cycle) cout << "No cycle\n";
edges.emplace_back(2,0);
auto found = directed_cycle(3,edges);
if (found) {
    for (int id : found->edge_ids) cout << id << ' ';
    cout << '\n';
}
assert(!cycle && found && found->edge_ids.size() == 3);
```

<!-- optional-reference -->

## 使用例

```cpp
vector<pair<int,int>> edges={{0,1},{1,2},{2,0}};
auto result=directed_cycle(3,edges);
if(!result||result->edge_ids!=vector<int>{0,1,2})std::abort();

{
    Graph input={{{1,2},{1,7}},{{0,2},{0,7}},{}};
    const auto cycle=undirected_cycle(input);
    assert(cycle && cycle->edge_ids.size()==2);
}
```

Library Checker の対応問題  [cycle_detection](https://judge.yosupo.jp/problem/cycle_detection) · [cycle_detection_undirected](https://judge.yosupo.jp/problem/cycle_detection_undirected)
