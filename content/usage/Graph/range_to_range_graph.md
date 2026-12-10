# 区間辺グラフ

[実装](../../../Graph/range_to_range_graph.cpp)

点から区間、区間から点、区間から区間への完全な有向辺を、少ない補助頂点・辺で表します。

## 前提・制約

元の頂点番号は $0,\ldots,N-1$、端点は半開区間。$0\le N\le\lfloor\mathrm{INT\_MAX}/3\rfloor$ で、拡張後の頂点数は INT_MAX 以下。空区間を含む追加は何もしません。元の頂点同士で到達可能性と歩道の重みを保ちます。Dijkstraで使う場合は重みを非負にします。adjacency() の参照はオブジェクトの生存中有効で、追加で隣接行や辺の参照が無効になることがあります。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `RangeToRangeGraph rg(N)` | 拡張グラフの基礎を構築。 | 時間・領域 $O(N)$ |
| `rg.size()` | int。元の頂点数。 | $O(1)$ |
| `rg.adjacency()` | const Graph&。拡張後の有向グラフ。 | $O(1)$ |
| `rg.add_edge(u,v,w)` | $u | o v$ を追加。 | 償却 $O(1)$ |
| `rg.add_to_range(u,l,r,w)` | $u$ から $[l,r)$ の全点へ重み $w$ の辺を追加。 | 償却 $O(\log(N+2))$ |
| `rg.add_from_range(l,r,v,w)` | $[l,r)$ の全点から $v$ へ重み $w$ の辺を追加。 | 償却 $O(\log(N+2))$ |
| `rg.add_range_to_range(l,r,a,b,w)` | $[l,r)$ の各点から $[a,b)$ の各点へ同じ重みの辺を追加。 | 償却 $O(\log(N+2))$ |

## アルゴリズム

零重みの辺を持つセグ木を2本使います。点から区間へ進む木は親から子、区間から点へ進む木は子から親に辺を張ります。元の頂点は2本の共通の葉です。区間から区間へは1個の中継点を追加し、片側だけに重みを載せます。有効な区間→区間追加が $Q$ 件なら頂点数は $O(N+Q)$。点→点の追加が $P$ 件、区間を含む追加が $R$ 件なら辺数は $O(N+P+R\log(N+2))$。

## 使用例

```cpp
RangeToRangeGraph rg(5);
rg.add_to_range(0,1,3,4);
rg.add_range_to_range(1,3,3,5,2);
rg.add_from_range(3,5,2,1);
rg.add_edge(0,4,10);
auto d=dijkstra(rg.adjacency(),0);
assert(d[1]==4&&d[3]==6&&d[4]==6);
```

## 練習問題

[Codeforces 786B — Legacy](https://codeforces.com/problemset/problem/786/B)

## 参考

- [maspypy/library — graph/range_to_range_graph.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/graph/range_to_range_graph.hpp)
