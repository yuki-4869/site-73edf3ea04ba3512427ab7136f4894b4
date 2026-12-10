# 辺追加と橋・二辺連結成分

[実装](../../../Graph/incremental_bridge_connectivity.cpp)

無向グラフに辺を追加しながら、橋の本数と二辺連結性をオンラインで求めます。

## 前提・制約

頂点は0-indexed。非負の int の頂点数で、最初は辺がありません。自己ループは橋の本数を変えず、二重辺はその2点の間にあった橋を消します。辺の削除は扱いません。二辺連結成分は、橋をすべて除いたグラフの連結成分です。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `IncrementalBridgeConnectivity bc(N)` | 空グラフを構築。 | 時間・領域 $O(N)$ |
| `bc.size()` | int。頂点数。 | $O(1)$ |
| `bc.count_bridges()` | int。現在の橋の本数。 | $O(1)$ |
| `bc.same(u,v)` | bool。同じ連結成分にいるか。 | 償却 $O(\alpha(N))$ |
| `bc.same_2edge(u,v)` | bool。同じ二辺連結成分にいるか。 | 償却 $O(\alpha(N))$ |
| `bc.add_edge(u,v)` | 無向辺を1本追加。 | 下記の総計算量 |

## アルゴリズム

二辺連結成分を縮約すると、成分間を橋だけで結ぶ森になります。別の連結成分を結ぶ追加では、小さい側の木を根付け直して橋を1本張ります。同じ連結成分内では、追加辺が作る閉路上の成分を縮約して橋を消します。根付け直されるたびに所属連結成分は少なくとも倍になり、消えた橋は復活しません。操作数を $Q$ とすると全体で $O((N\log(N+2)+Q)\alpha(N))$ 時間、$O(N)$ 領域です。静的な橋の列挙には [LowLink](lowlink.md) を使えます。

## 使用例

```cpp
IncrementalBridgeConnectivity bc(4);
bc.add_edge(0,1);
bc.add_edge(1,2);
assert(bc.count_bridges()==2&&!bc.same_2edge(0,2));
bc.add_edge(0,2);
assert(bc.count_bridges()==0&&bc.same_2edge(0,2)&&!bc.same(0,3));
```

## 練習問題

3頂点で $0-1,1-2,0-1,0-2$ の順に辺を追加し、橋の本数が $1,2,1,0$ と変わることを確認できます。

## 参考

- [maspypy/library — graph/ds/incremental_bridge_connectivity.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/graph/ds/incremental_bridge_connectivity.hpp)
