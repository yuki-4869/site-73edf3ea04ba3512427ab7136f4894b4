# 彩色数

[C++コード](../../../Graph/chromatic_number.cpp)

小さな無向グラフの頂点を、隣接する頂点同士が異なる色になるように塗る最小色数を求めます。

## 前提条件

頂点は `0..N-1`、$0\le N\le 20$ の無向グラフです。平行辺は1本として扱います。自己ループがある場合は彩色できないため `-1`、頂点数0なら `0` を返します。

## API

### chromatic_number

```cpp
int chromatic_number(int n, const vp& edges);
int chromatic_number(const graph& g);
int chromatic_number(const Graph& g);
```

隣接頂点を異なる色にするために必要な最小色数を返します。辺列版の各要素は `{u,v}` です。隣接リスト版では項目に現れる向きを問わず無向辺として登録します。`Graph` の辺重みは使いません。

**計算量**　辺数を $M$ として時間 $O(M+2^N\log^2 N)$。辺列版の追加領域は $O(2^N)$。隣接リスト版は入力項目の変換に $O(M)$ を加えます。

## 計算方法

独立集合で全頂点を被覆できれば、各頂点を所属する集合の1つに割り当てて彩色できます。被覆の個数を包除原理で数え、被覆に必要な集合数を二分探索します。数え上げの上界を上回る積を持つ互いに素な法で判定するため、剰余が0になる場合も正確に区別できます。

連結成分に分かれる場合は、それぞれの彩色数の最大を取ります。補グラフが分かれる場合は、異なる成分の間を元の辺がすべて結ぶため、成分ごとの彩色数を足します。分割できない部分に包除原理を使います。

## 使用例

```cpp
graph g={{1,2},{0,2},{0,1}};
assert(chromatic_number(g)==3);
```

## 関連問題

- [Library Checker — Chromatic Number](https://judge.yosupo.jp/problem/chromatic_number)
- [AtCoder ABC187 F — Close Group（補グラフの彩色）](https://atcoder.jp/contests/abc187/tasks/abc187_f)
