# 4閉路の数え上げ

[説明書の目次](../index.md) · [コード](../../../Graph/count_four_cycles.cpp)

無向グラフの4閉路を、全体または辺ごとに数えます。

## 前提

頂点は0始まりの無向グラフです。相異なる4頂点からなる閉路を辺集合として数えます。回転・逆回りは同一視し、平行辺の選び方は区別します。自己ループは閉路に寄与しません。

## API

### four_cycle_edge_counts

```cpp
std::vector<__int128> four_cycle_edge_counts(
    int n, const std::vector<std::pair<int,int>>& edges);
std::vector<__int128> four_cycle_edge_counts(const graph& g);
std::vector<__int128> four_cycle_edge_counts(const Graph& g);
```

返り値の各要素は対応する辺を含む4閉路数です。辺列版の番号は入力順です。隣接リスト版は各無向辺を両方向に登録し、`u<v` の項目を頂点順・行内順に読んだ順で数を返します。隣接リストの自己ループは出力列に含まれません。`Graph` の重みは使いません。

### count_four_cycles

`count_four_cycles(n,edges)` と `count_four_cycles(g)` は、それぞれ同じ入力に対して4閉路の総数を `__int128` で返します。各閉路が4本の辺で1回ずつ数えられるため、辺ごとの個数の和を4で割ります。

**計算量**　辺数 $M$、相異なる無向端点対の数 $D$ として、両APIとも時間 $O(N+M\log M+D\sqrt D)$、領域 $O(N+M)$。

中間頂点が異なる2辺の経路が見つかったときだけ、同じ両端を持つ経路を組み合わせます。経路数は64ビット、閉路数の積と合計は128ビットです。

## 使用例

```cpp
graph g={{1,3},{0,2},{1,3},{2,0}};
assert(count_four_cycles(g)==1 && four_cycle_edge_counts(g)[0]==1);
```

## 関連問題

- [Library Checker — Counting C4s](https://judge.yosupo.jp/problem/counting_c4)
- 4閉路を一つ復元する関連例 [ABC260 F](https://atcoder.jp/contests/abc260/tasks/abc260_f?lang=ja)。
