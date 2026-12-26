# 有向最小全域木

[C++コード](../../../Graph/directed_mst.cpp)

指定した根から全頂点へ到達できる有向全域木のうち、総費用が最小の木を求めます。

## 前提条件

頂点は `0..N-1`。根からすべての頂点へ到達するように、有向辺を選んで全域木を作ります。負の重み、平行辺、自己ループを入力できます。根以外の各頂点には採用辺が1本入ります。

## API

### directed_mst

```cpp
std::optional<DirectedMSTResult> directed_mst(
    int n, const std::vector<tu>& edges, int root);
std::optional<DirectedMSTResult> directed_mst(const graph& g, int root);
std::optional<DirectedMSTResult> directed_mst(const Graph& g, int root);
```

重み総和が最小の有向全域木を1つ返します。根から到達できない頂点があれば `nullopt`。辺列は `{from,to,weight}`。`graph` では重み1、`Graph` では各項目の重みを使います。

**制約**　$1\le N\le\texttt{INT\_MAX}/2$、$0\le \mathit{root}<N$。辺の両端は有効な頂点です。

**計算量**　辺数 $M$ として時間 $O((N+M)\log M)$、追加領域 $O(N+M)$。

### DirectedMSTResult

| メンバー | 型・内容 |
| --- | --- |
| `cost` | `__int128`。採用辺の重みの総和 |
| `parent[v]` | `int`。採用辺の始点。`parent[root]=root` |
| `edge_id[v]` | `int`。頂点 `v` に入る採用辺の番号。`edge_id[root]=-1` |

辺列版の辺番号は配列の添字です。隣接リスト版では頂点番号順に、各行を先頭から走査した順で番号を付けます。平行辺も別の番号で区別できます。

## 計算方法

各成分へ入る最小重み辺の候補を併合可能なヒープで管理します。選択辺に閉路ができた場合は縮約し、採用辺を決めた後に縮約を戻して各頂点の親と辺番号を復元します。ヒープでは未反映の重み補正が0なら子への伝播を省きます。

## nullopt の扱い

`directed_mst` は根から到達できない頂点があると `nullopt` を返します。`if (tree)` の中で `tree->cost` と `tree->parent` を使えます。負辺があると総費用 `-1` も有効な答えです。

```cpp
Graph g(2);
g[0] = {{1,-1}};
auto tree = directed_mst(g,0);
if (tree) cout << tree->cost << '\n';    // -1
else cout << "Impossible\n";
assert(tree && tree->parent[1] == 0);
assert(!directed_mst(g,1));              // 1 から 0 には届かない
```

<!-- optional-reference -->

## 使用例

```cpp
Graph g={{{1,4},{2,7}},{{2,-1}},{{1,-2}}};
auto tree=directed_mst(g,0);
assert(tree&&tree->cost==3&&tree->parent[2]==1);
```

## 関連問題

- [Library Checker — Directed MST](https://judge.yosupo.jp/problem/directedmst)
