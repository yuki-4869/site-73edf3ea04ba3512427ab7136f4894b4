# K本の最短歩道

[C++コード](../../../Graph/k_shortest_walks.cpp)

有向グラフの始点から終点までのウォークを、長さが短いものから最大K本数えます。

## 前提条件

- 頂点は0始まり、重みは非負です。`graph` の辺重みは1です。自己ループ・平行辺・辺の再訪を扱えます。
- 同じ長さの異なるウォークは別々に数えます。始点と終点が同じ場合の空ウォークは長さ0です。
- 見つかった歩道が $K$ 本未満なら結果も短くなります。長さは `__int128` です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `k_shortest_walks(N,edges,s,t,K)` | `vector<__int128>`。 `vector<tu>` は `{u,v,w}` の列 | 下記 |
| `k_shortest_walks(g,s,t,K)` | `vector<__int128>`。 `graph` / `Graph` の歩道長を昇順で返す | 同上 |

## 計算方法

終点から逆向きにDijkstraを行い、最短路の木から外れる辺ごとの増分を計算します。永続左偏木で各頂点から使える候補を共有し、優先度付きキューで長さ順に取り出します。時間は $O((N+M)\log(M+2)+K\log(K+2))$、領域は $O(M+N\log(M+2)+K)$ です。

## 使用例

```cpp
Graph g={{{1,2},{1,5}},{}};
auto lengths=k_shortest_walks(g,0,1,3);
assert((lengths==vector<__int128>{2,5}));
```

## 関連問題

- [Library Checker — K Shortest Walk](https://judge.yosupo.jp/problem/k_shortest_walk)
