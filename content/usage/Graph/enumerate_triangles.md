# 無向グラフの三角形列挙

単純無向グラフの三角形を重複なく列挙します。

## API

### enumerate_triangles

```cpp
template<class F> void enumerate_triangles(int n, const std::vector<std::pair<int,int>>& edges, F&& visit);
```

`visit(u,v,w)` を三角形ごとに1回呼びます。渡す頂点の順は次数の昇順、同次数なら頂点番号の昇順です。全体での呼び出し順は規定しません。個数や重みを数えるときはコールバックで集計します。各辺を次数と頂点番号の昇順に向け、出辺の行き先を連続配列に並べて走査します。

**制約**

- 各端点は0始まりで `[0,n)`。自己ループ・多重辺のない無向グラフで各辺を一度登録。
- 列挙中は `edges` を変更しない。

**計算量**　時間 $O(N+M\sqrt{M+1})$ とコールバックの合計時間、領域 $O(N+M)$。

三角形の最小頂点からは必ず2本の辺が出るため、向き付け後の出次数が2未満の頂点からは列挙を行いません。

## 隣接リスト入力

`enumerate_triangles(g,visit)` は、`graph` / `Graph` から三角形を列挙します。無向辺は両方向に登録し、重みと自己ループは使いません。変換は $O(N+M+1)$ です。

## 使用例

```cpp
int triangles=0;
enumerate_triangles(4,{{0,1},{1,2},{2,0},{2,3}},[&](int,int,int){++triangles;});
if(triangles!=1)std::abort();

{
    graph input={{1,2},{0,2},{0,1}};
    int visits=0;
    enumerate_triangles(input,[&](int,int,int){++visits;});
    assert(visits==1);
}
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/enumerate_triangles)
