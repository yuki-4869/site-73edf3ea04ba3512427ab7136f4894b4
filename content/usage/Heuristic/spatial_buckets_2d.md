# 動的2次元空間バケット

ID付きの点を整数座標に置き、移動・削除と長方形内の列挙を行います。異なるIDが同座標にあってもよく、負の座標にも対応します。

## API

### コンストラクタ・Point

```cpp
SpatialBuckets2D(int universe, int bucket_size);
using Point = std::pair<int,int>;
```

`[0,universe)` のIDを持つ空の集合を作ります。`bucket_size` は1個のバケットの一辺の長さ。`Point` は `{x,y}` です。

**制約**

- `universe >= 0`、`bucket_size > 0`

**計算量**　時間・領域 $O(\text{universe})$

### get / set

```cpp
std::optional<Point> get(int id) const;
void set(int id, int x, int y);
```

`get` は指定IDの座標を返します。未登録なら `nullopt`。`set` は点の新規登録または移動を行います。

**制約**

- IDは `[0,universe)`、座標は `int`。

**計算量**　取得 $O(1)$、登録は償却期待 $O(1)$

### erase

```cpp
bool erase(int id);
```

指定IDを削除します。存在すれば `true`、未登録なら `false` です。

**制約**

- IDは `[0,universe)`。

**計算量**　期待 $O(1)$

### query_box

```cpp
std::vector<int> query_box(long long x0, long long y0, long long x1, long long y1) const;
```

$[x_0,x_1)\times[y_0,y_1)$ 内の点のIDを任意順で返します。空の箱は空配列です。箱が広い場合は登録済みバケットを走査します。右端を `1LL+INT_MAX` にすると、座標 `INT_MAX` を含められます。

**計算量**　調べるバケット数・点数を $B,K$ として期待 $O(B+K)$。

所属バケットを各点に保存するため、同じバケット内の移動は座標の更新だけで済みます。登録済みバケットを走査するときは、箱と重なるバケットの点だけ座標を確認します。

## nullopt の扱い

範囲内の ID に対して、`get(id)` は未登録なら `nullopt`、登録済みなら座標の組を返します。原点 `(0,0)` や負の座標も有効です。`*point` を構造化束縛で分けると、両方の座標をまとめて取得できます。

```cpp
ahc::SpatialBuckets2D points(10,8);
assert(!points.get(4));
points.set(4,0,0);
auto point = points.get(4);
if (point) {
    auto [x,y] = *point;
    cout << x << ' ' << y << '\n';   // 0 0
}
```

<!-- optional-reference -->

## 使用例

```cpp
ahc::SpatialBuckets2D points(10,8);
points.set(4,-2,3);
points.set(7,12,3);
assert(points.query_box(-4,0,0,6) == vector<int>{4});
points.set(4,16,9);
assert(points.query_box(-4,0,0,6).empty());
```
