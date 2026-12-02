# クリーク列挙

[説明書の目次](../index.md) · [コード](../../../Graph/enumerate_cliques.cpp)

無向グラフの空でないクリークをすべて列挙し、クリークごとに処理を呼び出します。

## 前提

頂点は0始まりの無向グラフです。自己ループは使えません。同じ端点の平行辺は1本として扱います。

## API

### enumerate_cliques

```cpp
template<class F>
void enumerate_cliques(int n, const std::vector<std::pair<int,int>>& edges, F visit);
template<class F>
void enumerate_cliques(const graph& g, F visit);
template<class F>
void enumerate_cliques(const Graph& g, F visit);
```

空でないクリークを頂点の集合として1回ずつ列挙します。1頂点のクリークも含みます。各集合ごとに `visit(std::span<const int>)` を呼び、結果はコールバックで受け取ります。`span` は呼び出し中だけ有効なので、保存する場合は頂点列をコピーします。列挙順・各集合内の順序には依存しないでください。

辺列は各無向辺を入力し、隣接リストでは両方向に登録します。`Graph` の辺重みは使いません。

**計算量**　頂点数 $N$、辺数 $M$、退化度 $D$、列挙数 $C$ として、時間 $O(N+M\log M+C+DC)$ とコールバック時間の和。領域 $O(N+M+D^2)$。

重複辺の除去後、次数バケットで退化順を求める処理は $O(N+M)$ です。クリーク候補の積集合を格納する配列は再帰の深さごとに再利用します。

## 使用例

```cpp
graph g={{1,2},{0,2},{0,1}};
int count=0;
enumerate_cliques(g,[&](std::span<const int>){++count;});
assert(count==7);
```

## 関連問題

- [Library Checker — Enumerate Cliques](https://judge.yosupo.jp/problem/enumerate_cliques)
- 列挙したクリークで最大サイズを更新できる例 [ABC002 D](https://atcoder.jp/contests/abc002/tasks/abc002_4)。
