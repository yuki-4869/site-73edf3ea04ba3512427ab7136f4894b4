# Zobristハッシュ

位置と値の組のハッシュを XOR でまとめ、1点変更を定数時間で反映します。1つの探索内では同じ種を使います。64ビットにまとめるため、異なる状態のハッシュが一致することがあります。

## API

### コンストラクタ

```cpp
explicit ZobristHash(std::uint64_t seed = 0);
```

特徴キーの計算に使う種を指定します。既定値は0です。

**計算量**　$O(1)$

### key

```cpp
std::uint64_t key(std::uint32_t index, std::uint32_t value) const;
```

位置 `index` に値 `value` があることを表す64ビットの特徴キーを返します。

**制約**

- 位置・値は32ビット符号なし整数。

**計算量**　$O(1)$

### replace

```cpp
std::uint64_t replace(std::uint64_t hash, std::uint32_t index, std::uint32_t before, std::uint32_t after) const;
```

同じ種で作った `hash` について、位置 `index` の古い値 `before` のキーを外し、新しい値 `after` のキーを加えます。状態自体の更新は利用側で行います。

**制約**

- `before` はハッシュにすでに反映されているその位置の値。

**計算量**　$O(1)$

### build

```cpp
std::uint64_t build(std::span<const std::uint32_t> values) const;
```

全位置のキーを XOR した値を返します。空配列のハッシュは0です。各位置の特徴キーはその場で求めるため、キーの表を用意せず $O(1)$ の追加領域で計算できます。

**制約**

- 長さは $2^{32}$ 以下。

**計算量**　$O(N+1)$

## 使用例

```cpp
ahc::ZobristHash z(2026);
vector<uint32_t> board{1,0,2,0};
auto hash = z.build(board);
hash = z.replace(hash, 1, board[1], 3);
board[1] = 3;
assert(hash == z.build(board));
```
