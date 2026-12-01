# 点追加・矩形アフィン更新・矩形和（KD木）

[C++コード](../../../Geometry/rectangle_affine_kd_tree.cpp)

登録済みの座標に点を追加し、矩形内にある有効点の値を一括更新・集計します。

## 前提条件

点IDは構築時の座標列の添字です。同じ座標の点もIDごとに管理します。全点が無効の状態から始まり、`activate` で有効になった点が矩形操作の対象になります。

`T` は0・1・点数から構築でき、加減乗算を持つ型です。整数型の場合は和やアフィン写像の合成の中間値も型に収めます。

## API

### コンストラクタ

```cpp
RectangleAffineKDTree<T> kd(const std::vector<std::pair<ll,ll>>& points);
```

今回使う全座標を、後から有効化する分も含めて登録します。点数 $N$ は `INT_MAX/2` 以下。構築は期待 $O(N\log N)$、領域 $O(N)$。

### activate / set / get

| 呼び出し | 動作・返り値 |
| --- | --- |
| `kd.activate(id,w)` | 無効な点を重み `w` で有効化 |
| `kd.set(id,w)` | 有効な点の重みを `w` に代入 |
| `kd.get(id)` | `T`。有効な点の現在の重み |

$0\le id<N$。有効化する前の矩形更新はその点に適用されません。各操作の時間は $O(\log N)$。

### prod / apply

```cpp
T kd.prod(ll l, ll d, ll r, ll u);
void kd.apply(ll l, ll d, ll r, ll u, const T& a, const T& b);
```

矩形 $[l,r)\times[d,u)$ の有効点に対し、`prod` は重みの和を取得し、`apply` は各重みを $w\gets aw+b$ に更新します。$l\le r$、$d\le u$ が必要です。空矩形では和は0、更新対象はありません。各操作の時間は $O(\sqrt N)$。

### 登録点数と有効点数

| 呼び出し | 返り値 |
| --- | --- |
| `kd.point_count()` | `int`。登録した全座標の個数 |
| `kd.active_count()` | `int`。現在の有効点数 |
| `kd.active(id)` | `bool`。指定IDが有効なら真 |

各 $O(1)$。

## 計算方法

各軸を交互に選んで中央値で分割します。矩形が部分木を完全に含む場合は、有効点数 $c$ と集約済みの和 $s$ を使って $s\gets as+bc$ とします。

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
