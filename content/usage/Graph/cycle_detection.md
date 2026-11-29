# 有向・無向グラフの閉路復元

## API

`directed_cycle(n,edges)` と `undirected_cycle(n,edges)` は、それぞれ有向・無向グラフから閉路を1つ求め、`optional<GraphCycle>` を返します。`edges` の型は `vector<pair<int,int>>`。頂点番号と辺 ID は0始まりです。無向辺は片方向だけ登録します。

| メンバ | 内容 |
| --- | --- |
| `result->vertices` | `vector<int>`。閉路順の頂点。末尾に始点を繰り返さない |
| `result->edge_ids` | `vector<int>`。入力順の辺 ID。長さを $L$ とすると、`edge_ids[i]` は `vertices[i]` から `vertices[(i+1)%L]` への辺 |

閉路がなければ `nullopt`。非連結グラフ、自己ループ（長さ1）、無向多重辺による閉路（長さ2）にも対応します。

## 計算量

頂点数 $N$、辺数 $M$ として時間・領域ともに $O(N+M)$。深いグラフにも反復 DFS で対応します。

## 使用例

```cpp
vector<pair<int,int>> edges={{0,1},{1,2},{2,0}};
auto result=directed_cycle(3,edges);
if(!result||result->edge_ids!=vector<int>{0,1,2})std::abort();
```

Library Checker の対応問題  [cycle_detection](https://judge.yosupo.jp/problem/cycle_detection) · [cycle_detection_undirected](https://judge.yosupo.jp/problem/cycle_detection_undirected)
