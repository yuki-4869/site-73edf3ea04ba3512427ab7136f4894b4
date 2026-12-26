# トポロジカルソート（Kahn法）

[実装](../../../Graph/topological_sort.cpp)

有向グラフのトポロジカル順序を求めます。頂点番号について辞書順最小の順序も選べます。

## 前提・制約

頂点は0-indexedで、頂点数は INT_MAX 以下。graph と Graph を直接渡せます。Graph の重みは順位に影響しません。多重辺と自己ループも入力に使えます。閉路を含む場合の返り値は nullopt。頂点0個のグラフは空の vl が入った optional を返します。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `topological_sort(g)` | optional<vl>。通常の順序。閉路があれば nullopt。 | 時間 $O(N+M)$ |
| `topological_sort(g,true)` | optional<vl>。辞書順最小の順序。閉路があれば nullopt。 | 時間 $O(M+N\log(N+2))$ |

## アルゴリズム

入次数が0の頂点を取り出し、その頂点から出る辺を除くKahn法です。全頂点を取り出せればDAGです。辞書順最小の場合は、現在選べる中で最小番号の頂点を優先度付きキューから取り出します。どちらも返り値を含め追加領域 $O(N)$。強連結成分と縮約したDAGが必要な場合は [強連結成分分解・縮約DAG](scc_condensation.md) を使えます。

## nullopt の扱い

`topological_sort` は閉路がある場合に `nullopt` を返します。頂点が0個のときは空の順序を持つので `if (order)` は真になります。`*order` をそのまま範囲 `for` で走査できます。

```cpp
graph g = {{1},{2},{}};
auto order = topological_sort(g,true);
if (!order) cout << -1 << '\n';
else {
    for (ll v : *order) cout << v << ' ';
    cout << '\n';
}
auto empty_order = topological_sort(graph{});
assert(empty_order && empty_order->empty());
assert(!topological_sort(graph{{1},{0}}));
```

<!-- optional-reference -->

## 使用例

```cpp
graph g={{2},{2},{}};
assert((topological_sort(g,true)==vl{0,1,2}));
assert(!topological_sort(graph{{1},{0}}));
```

## 練習問題

[AtCoder ABC223 D — Restricted Permutation](https://atcoder.jp/contests/abc223/tasks/abc223_d)

## 参考

- [maspypy/library — graph/toposort.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/graph/toposort.hpp)
