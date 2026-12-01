# 辺追加に伴うSCC併合時刻

[C++コード](../../../Graph/incremental_scc.cpp)

有向辺を順に追加し、各辺が初めて強連結成分の内部に入る時刻を一括計算します。

## 前提条件

頂点と辺番号は0始まりです。時刻は追加済みの辺の本数です。`times[i]` は辺 `i` が存在し、両端が同じSCCに入る最初の時刻なので、$i+1$ 以上です。最後まで条件を満たさない場合は `-1` です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `incremental_scc_times(N,edges)` | `vector<int>`。 `vp` の有向辺列に対応する時刻 | $O(N+M\log(M+2)+1)$ |

## 計算方法

時刻の区間を半分に分け、中間時刻でSCCを計算します。前半は同一成分内の辺に絞り、後半は中間時刻までにできた成分を縮約できます。追加順が時刻になるので、隣接リストを使う場合も、追加順の辺列を別途用意してください。時刻どおりに各辺の両端をUnion-Findで併合すると、その時刻のSCC分割を復元できます。領域は $O(N+M+1)$ です。

## 使用例

```cpp
vp edges={{0,1},{1,2},{1,0},{2,2}};
assert((incremental_scc_times(3,edges)==vector<int>{3,-1,3,4}));
```

## 関連問題

- [Library Checker — Strongly Connected Components (Incremental)](https://judge.yosupo.jp/problem/incremental_scc)
