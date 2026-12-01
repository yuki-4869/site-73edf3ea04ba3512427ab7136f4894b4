# オフラインの矩形加算・矩形和

[C++コード](../../../Geometry/rectangle_add_rectangle_sum.cpp)

空の整数格子に矩形加算をすべて行った後、指定された矩形ごとの総和を求めます。

## 前提条件

`GridRectangle{l,d,r,u}` は $[l,r)\times[d,u)$ です。負座標や空矩形を扱えます。座標は `ll`、`T` は座標からの構築と加減乗算ができる型です。整数型のときは座標と重みを掛ける中間値も型の範囲に収めます。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `GridRectangle{l,d,r,u}` | 左端、下端、右端、上端の四つ組 | $O(1)$ |
| `rect.empty()` | `bool`。幅または高さが0か | $O(1)$ |
| `rectangle_add_rectangle_sum(additions,queries)` | `vector<T>`。加算は `vector<pair<GridRectangle,T>>`、照会は `vector<GridRectangle>`。照会順に返す | $O((N+Q)\log(N+Q+2)+1)$ |

## 計算方法

矩形を四隅の差分に分解し、x座標で掃きながらy座標のFenwick木に差分を追加します。加算数 $N$、照会数 $Q$ に対して領域は $O(N+Q+1)$ です。

## 使用例

```cpp
vector<pair<GridRectangle,mint>> additions={{{0,0,4,3},2},{{1,1,3,4},5}};
vector<GridRectangle> queries={{0,0,4,4},{3,1,4,3}};
auto sums=rectangle_add_rectangle_sum(additions,queries);
if(sums!=vmi{54,4})std::abort();
```

## 関連問題

- [Library Checker — Static Rectangle Add Rectangle Sum](https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum)
