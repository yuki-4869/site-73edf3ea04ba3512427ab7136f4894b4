# クリーク列挙

[説明書の目次](../index.md) · [コード](../../../Graph/enumerate_cliques.cpp)

無向グラフの空でないクリークをすべて列挙し、クリークごとに処理を呼び出します。

## 前提

0始まりの無向グラフです。自己ループは不可で、同じ端点対の辺を1本にまとめます。
隣接リストは各無向辺を両方向に登録し、`Graph` の重みは使いません。
コールバックの `span<const int>` はその呼び出し中だけ有効です。頂点の順序・列挙順を前提にしません。
退化度を $D$、クリーク数を $C$ として、時間は $O((N+M)\log(N+M+2)+(D+1)C)$ とコールバックの時間、領域は $O(N+M+D^2+1)$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `enumerate_cliques(N,edges,visit)` | `vector<pair<int,int>>` から `visit(clique)` を呼び出す | 上記 |
| `enumerate_cliques(g,visit)` | `graph` / `Graph` で同じ操作 | 上記 |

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
