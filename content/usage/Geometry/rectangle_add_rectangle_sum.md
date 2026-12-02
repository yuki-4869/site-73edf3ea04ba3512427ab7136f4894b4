# オフラインの矩形加算・矩形和

[C++コード](../../../Geometry/rectangle_add_rectangle_sum.cpp)

空の整数格子に矩形加算をすべて行った後、指定された矩形ごとの総和を求めます。

## 前提条件

座標は `ll` で、負座標を使えます。矩形 `GridRectangle{left,bottom,right,top}` は整数点の半開矩形 $[\mathit{left},\mathit{right})\times[\mathit{bottom},\mathit{top})$ です。左端は右端以下、下端は上端以下にします。

`T` は座標からの構築と加減乗算ができる型です。整数型の場合は座標同士の積や重みとの積も型に収めます。

## API

### GridRectangle / empty

```cpp
GridRectangle rect{l, d, r, u};
bool rect.empty() const;
```

公開メンバー `left`、`bottom`、`right`、`top` の順に座標を指定します。`empty()` は幅または高さが0のときに真を返します。各 $O(1)$。

### rectangle_add_rectangle_sum

```cpp
template<class T>
std::vector<T> rectangle_add_rectangle_sum(
    const std::vector<std::pair<GridRectangle,T>>& additions,
    const std::vector<GridRectangle>& queries);
```

初期値が0の格子で、`additions` の各矩形内のすべての整数点に対応する重みを加えます。その全更新を反映した後、`queries` の各矩形に含まれる点の和を入力順に返します。空の加算矩形の寄与と、空の照会矩形の答えは0です。

**計算量**　加算数 $N$、照会数 $Q$ として時間 $O((N+Q)\log(N+Q))$、領域 $O(N+Q)$。

## 計算方法

矩形を四隅の差分に分け、x座標で掃きながらy座標のFenwick木に加えます。各差分が照会矩形に寄与する点数を、座標と重みの積を使って集計します。

同じ $x$ 座標の上下の端を1つにまとめて並べ替え、前もって求めた $y$ の圧縮番号でFenwick木を操作します。

## 使用例

```cpp
vector<pair<GridRectangle,mint>> additions={{{0,0,4,3},2},{{1,1,3,4},5}};
vector<GridRectangle> queries={{0,0,4,4},{3,1,4,3}};
auto sums=rectangle_add_rectangle_sum(additions,queries);
if(sums!=vmi{54,4})std::abort();
```

## 関連問題

- [Library Checker — Static Rectangle Add Rectangle Sum](https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum)
