# 長方形加算・点取得

## API

`RectangleAddPointGet<T> data(points);` で、照会に使う座標を `vector<pll>` でまとめて登録します。座標は `long long` で、点の重複は可です。

| 操作 | 返り値と内容 |
| --- | --- |
| `data.add(l,d,r,u,w)` | `void`。半開長方形 `[l,r)×[d,u)` に重み `w` を加算 |
| `data.get(x,y)` | `T`。登録済みの点 `(x,y)` に、これまでの追加が与えた重みの和 |

`l<=r`、`d<=u`。面積0の長方形は寄与0です。長方形の座標は構築時に不要です。重み型 `T` は ACL Fenwick 木で使える `long long` や `modint` などを使います。整数では符号反転と計算途中の和が型に収まるようにします。`codecf` では `<atcoder/fenwicktree>` を追加します。

## 計算量

登録点数を $P$ とすると、座標圧縮した2次元 Fenwick 木の構築は $O(P\log^2(P+2))$、領域は $O(P\log(P+2))$。加算・取得はそれぞれ $O(\log^2(P+2))$ です。

## 使用例

```cpp
RectangleAddPointGet<ll> data({{1,1},{2,2},{3,0}});
data.add(0,0,3,3,5);
if(data.get(1,1)!=5)std::abort();
data.add(1,1,2,2,-2);
if(data.get(1,1)!=3||data.get(2,2)!=5||data.get(3,0)!=0)std::abort();
```

Library Checker の対応問題  [rectangle_add_point_get](https://judge.yosupo.jp/problem/rectangle_add_point_get)
