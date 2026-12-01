# 2次元Fenwick木

2次元の点加算と長方形和を扱います。座標は0始まりの行・列で、和を取る範囲は半開です。型 `T` は零元、加減算を持ち、途中の和が表現できるものを選びます。浮動小数点型では加減算の順序に応じた丸めが発生します。

## API

### コンストラクタ

```cpp
GridFenwick(int height, int width);
explicit GridFenwick(const std::vector<std::vector<T>>& initial);
```

`(height,width)` は全て `T{}`、`(initial)` は渡した2次元配列の値で初期化します。

**制約**

- 縦横は非負。配列は全行が同じ長さで、空配列なら縦幅・横幅とも0。

**計算量**　初期値なし $O(HW)$。配列からの構築では行ごとの長さも調べるので $O(H+HW)$。領域 $O(HW)$。縦・横のどちらかが0ならFenwick木の配列は確保しません。

### height / width

```cpp
int height() const;
int width() const;
```

行数・列数を返します。

**計算量**　$O(1)$

### add

```cpp
void add(int r, int c, T delta);
```

`(r,c)` の値に `delta` を加えます。

**制約**

- `0 <= r < H`、`0 <= c < W`

**計算量**　$O(\log H\log W)$

### prefix_sum

```cpp
T prefix_sum(int r, int c) const;
```

$[0,r)\times[0,c)$ の和を返します。空範囲の和は `T{}` です。

**制約**

- `0 <= r <= H`、`0 <= c <= W`

**計算量**　$O(\log H\,\log W)$

### sum

```cpp
T sum(int top, int left, int bottom, int right) const;
```

$[\text{top},\text{bottom})\times[\text{left},\text{right})$ の長方形和を返します。空範囲も指定できます。

**制約**

- `0 <= top <= bottom <= H`、`0 <= left <= right <= W`

**計算量**　$O(\log H\,\log W)$。上下・左右の累積和で相殺される項を除くため、端点が近い場合は参照する項が減ります。

## 使用例

```cpp
ahc::GridFenwick fw(vector<vector<long long>>{{1,2},{3,4}});
fw.add(0,1,10);
assert(fw.sum(0,1,2,2) == 16);
assert(fw.prefix_sum(2,2) == 20);
```
