# 平面上の最遠点対

整数座標の点から、ユークリッド距離が最大の2点を求めます。先に [凸包](convex_hull.md) を貼ります。

## API

### furthest_pair

```cpp
FurthestPairResult furthest_pair(const std::vector<pll>& points);
```

`points[i]={x,y}` を受け取り、元の添字で点対を返します。複数の最遠対があれば、そのうち1組を返します。重複座標の点も別の添字として扱います。

**制約**

- 両座標の絶対値は $10^{18}$ 以下の整数。

**計算量**　凸包と回転キャリパーで時間 $O(N\log(N+2))$、領域 $O(N)$。

### FurthestPairResult

```cpp
int first = -1, second = -1;
__int128 distance_squared = 0;
```

`first,second` は選んだ2点の0始まりの入力添字です。`distance_squared` は距離の二乗です。点が2個未満なら添字は両方 `-1`、二乗距離は0です。

**計算量**　各参照 $O(1)$

## 使用例

```cpp
auto result=furthest_pair({{0,0},{1,0},{4,3},{0,0}});
if(result.distance_squared!=25 || result.first==result.second)std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/furthest_pair)
