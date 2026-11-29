# ビット盤面（横64列まで）

横幅64以下の盤面を行ごとの64ビット整数で表します。座標は0始まりの行・列で、行の下位ビットから左の列に対応します。

## API

### コンストラクタ

```cpp
explicit BitGrid(int height, int width);
```

全マスが0の盤面を作ります。

**制約**

- 高さは非負、幅は0以上64以下。

**計算量**　時間・領域 $O(H+1)$

### height / width

```cpp
int height() const;
int width() const;
```

盤面の行数・列数を返します。

**計算量**　$O(1)$

### row / set_row

```cpp
std::uint64_t row(int r) const;
void set_row(int r, std::uint64_t bits);
```

行 `r` を64ビット整数として取得・上書きします。上書き時、列幅より外のビットは捨てます。

**制約**

- `0 <= r < height()`

**計算量**　$O(1)$

### test / set

```cpp
bool test(int r, int c) const;
void set(int r, int c, bool value = true);
```

1マスを真偽値として取得・上書きします。`set(r,c)` は1にします。

**制約**

- `0 <= r < height()`、`0 <= c < width()`

**計算量**　$O(1)$

### count / neighbors4

```cpp
std::size_t count() const;
BitGrid neighbors4() const;
```

`count()` は1のマスの個数を返します。`neighbors4()` は元の1のマスから上下左右にちょうど1手で移れるマスの盤面を返します。

**計算量**　時間 $O(H+1)$

### flood

```cpp
BitGrid flood(const BitGrid& allowed) const;
```

現在の盤面の1と `allowed` の1が重なるマスを始点とし、`allowed` の1だけを通って4近傍で到達できる集合を返します。始点も含みます。到達ビットが増えた行だけを再処理し、行内はビット演算で広げます。距離や操作列も必要なら [グリッドBFS](grid_bfs.md) を使います。

**制約**

- 2盤面の高さ・幅は同じ。

**計算量**　時間 $O(1+H+R\log(W+1))$、追加領域 $O(H+1)$。$R$ は処理した行の延べ数で $R\le HW$。

## 使用例

```cpp
ahc::BitGrid start(2,4), allowed(2,4);
start.set(0,0);
allowed.set_row(0,0b1011);
allowed.set_row(1,0b1111);
auto reached = start.flood(allowed);
assert(reached.count() == 7);
```
