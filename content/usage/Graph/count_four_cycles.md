# 4閉路の数え上げ

[説明書の目次](../index.md) · [コード](../../../Graph/count_four_cycles.cpp)

無向グラフの4閉路を、全体または辺ごとに数えます。

## 前提

4頂点は相異なり、同じ4本の辺からなる閉路の開始位置や向きを区別しません。
自己ループは閉路に使わず、多重辺を別々に数えます。隣接リストは両方向に登録し、重みは使いません。
隣接リスト版の辺番号は `u<v` の項目を頂点昇順・行内順に読んだ順です。
$D$ を異なる無向端点対の数として、全体の時間は $O(N+M\log(M+2)+D\sqrt D+1)$、追加領域は $O(N+M+1)$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `four_cycle_edge_counts(N,edges)` / `four_cycle_edge_counts(g)` | `vector<pair<int,int>>` または `graph` / `Graph` から辺ごとの件数を `vector<__int128>` で返す | 上記 |
| `count_four_cycles(N,edges)` / `count_four_cycles(g)` | 全体の件数を `__int128` で返す | 上記 |

## 使用例

```cpp
graph g={{1,3},{0,2},{1,3},{2,0}};
assert(count_four_cycles(g)==1 && four_cycle_edge_counts(g)[0]==1);
```

## 関連問題

- [Library Checker — Counting C4s](https://judge.yosupo.jp/problem/counting_c4)
- 4閉路を一つ復元する関連例 [ABC260 F](https://atcoder.jp/contests/abc260/tasks/abc260_f?lang=ja)。
