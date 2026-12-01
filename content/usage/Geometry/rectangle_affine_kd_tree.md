# 点追加・矩形アフィン更新・矩形和（KD木）

[C++コード](../../../Geometry/rectangle_affine_kd_tree.cpp)

登録済みの座標に点を追加し、矩形内にある有効点の値を一括更新・集計します。

## 前提条件

- 後から追加する点も含めて全座標を構築時に渡します。入力位置が0始まりの点IDです。同じ座標の点も別々に扱います。
- 全点が無効な状態から始まります。`activate` より前の更新はその点にはかかりません。
- 矩形は $[l,r)\times[d,u)$ です。空矩形の和は0で、更新する点はありません。
- `T` は0、1、点数の生成と加減乗算ができる型です。整数型の場合は途中の計算も型の範囲に収めます。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `RectangleAffineKDTree<T> kd(points)` | `vector<pair<ll,ll>>` の座標から構築 | 期待 $O(N\log(N+2))$ |
| `kd.point_count()` | `int`。登録した座標の数 | $O(1)$ |
| `kd.active_count()` | `int`。有効な点の数 | $O(1)$ |
| `kd.active(id)` | `bool`。点が有効か | $O(1)$ |
| `kd.activate(id,w)` | 無効な点を値 $w$ で有効化 | $O(\log(N+2))$ |
| `kd.set(id,w)` | 有効な点の値を代入 | $O(\log(N+2))$ |
| `kd.get(id)` | `T`。有効な点の値 | $O(\log(N+2))$ |
| `kd.prod(l,d,r,u)` | `T`。矩形内の有効点の値の総和 | $O(\sqrt{N+1})$ |
| `kd.apply(l,d,r,u,a,b)` | 矩形内の有効点を $w\gets aw+b$ に更新 | $O(\sqrt{N+1})$ |

## 計算方法

各軸で交互に中央値分割し、部分木に有効点数と総和を保持します。完全に含まれる部分木の和は $a\,sum+b\,count$ に置き換え、遅延値を合成します。領域は $O(N+1)$ です。

## 使用例

```cpp
RectangleAffineKDTree<mint> kd({{2,3},{2,3},{6,1}});
kd.activate(0,5);
kd.apply(0,0,4,4,2,1);
kd.activate(1,7);
if(kd.prod(0,0,4,4)!=18||kd.get(0)!=11||kd.active_count()!=2)std::abort();
```

## 関連問題

- [Library Checker — Dynamic Point Set Rectangle Affine Rectangle Sum](https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum)
