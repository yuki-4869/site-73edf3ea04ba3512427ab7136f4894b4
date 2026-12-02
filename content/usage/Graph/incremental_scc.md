# 辺追加に伴うSCC併合時刻

[C++コード](../../../Graph/incremental_scc.cpp)

有向辺を順に追加し、各辺が初めて強連結成分の内部に入る時刻を一括計算します。

## 前提条件

最初は辺が空の有向グラフに、`edges` の順に辺を1本ずつ追加します。頂点と辺配列は0始まりです。時刻 $t$ は先頭 $t$ 本を追加した状態を表します。

## API

### incremental_scc_times

```cpp
std::vector<int> incremental_scc_times(int n, const vp& edges);
```

戻り値の `times[i]` は、辺 `i` が追加済みで、その両端が同じ強連結成分に入る最初の時刻です。値は `i+1` 以上です。最後まで条件を満たさない辺は `-1`。自己ループは追加時刻 `i+1` になります。入力する辺は `{from,to}` で、追加順を保って並べます。

**制約**　$n\ge0$、両端が `0..n-1`、辺数 $M<\texttt{INT\_MAX}$。

**計算量**　時間 $O(N+M\log M)$、追加領域 $O(N+M)$。

## 計算方法

中間時刻のSCCを求め、同じ成分内に入った辺は早い側の時刻を調べます。遅い側では中間時刻の成分を1頂点に縮約します。SCC計算に使う隣接配列と探索用の配列は各再帰で再利用します。時刻 $t$ の成分分割が欲しい場合は、`0<=times[i] && times[i]<=t` を満たす辺の両端をUnion-Findで併合します。

## 使用例

```cpp
vp edges={{0,1},{1,2},{1,0},{2,2}};
assert((incremental_scc_times(3,edges)==vector<int>{3,-1,3,4}));
```

## 関連問題

- [Library Checker — Strongly Connected Components (Incremental)](https://judge.yosupo.jp/problem/incremental_scc)
