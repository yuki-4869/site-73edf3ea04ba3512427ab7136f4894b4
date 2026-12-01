# 彩色数

[C++コード](../../../Graph/chromatic_number.cpp)

小さな無向グラフの頂点を、隣接する頂点同士が異なる色になるように塗る最小色数を求めます。

## 前提条件

頂点番号は0始まり、$0\le N\le20$ です。空グラフは0、自己ループがあれば `-1` を返します。多重辺はまとめて扱い、隣接リストの辺は登録した向きにかかわらず無向辺として扱います。`Graph` の重みは使いません。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `chromatic_number(N,edges)` | `int`。 `vp` の無向辺を使用 | $O(M+2^N\log^2(N+1)+1)$ |
| `chromatic_number(g)` | `int`。 `graph` / `Graph` を使用 | 同上 |

## 計算方法

独立集合で全頂点を被覆する方法を包除原理で数え、被覆できる最小個数を二分探索します。被覆できれば各頂点を所属する独立集合の一つに割り当てれば彩色になります。被覆数の上界より大きい積を持つ互いに素な法で判定するので、答えが正の倍数になる場合も判定できます。領域は辺列版 $O(2^N+1)$、隣接リスト版は変換に $O(M+1)$ を加えます。

## 使用例

```cpp
graph g={{1,2},{0,2},{0,1}};
assert(chromatic_number(g)==3);
```

## 関連問題

- [Library Checker — Chromatic Number](https://judge.yosupo.jp/problem/chromatic_number)
- [AtCoder ABC187 F — Close Group（補グラフの彩色）](https://atcoder.jp/contests/abc187/tasks/abc187_f)
