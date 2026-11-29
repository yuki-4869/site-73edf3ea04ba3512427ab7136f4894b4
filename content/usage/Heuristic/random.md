# 高速乱数（SplitMix64）

64ビットの疑似乱数を生成します。同じ種と同じ呼び出し列で結果を再現できます。整数の範囲制限やシャッフルをライブラリ側で行えます。

## API

### コンストラクタ・返り値型

```cpp
explicit Random(result_type seed = 0);
using result_type = std::uint64_t;
```

`seed` を指定して乱数列を初期化します。既定の種は0です。

**計算量**　$O(1)$

### min / max / operator()

```cpp
static constexpr result_type min();
static constexpr result_type max();
result_type operator()();
```

`min()` と `max()` は生成可能な整数の最小値と最大値（0、`UINT64_MAX`）。`rng()` は64ビットの整数を返し、内部状態を進めます。

**計算量**　$O(1)$

### below / real

```cpp
result_type below(result_type bound);
double real();
```

`below(bound)` は半開区間 `[0,bound)` の一様整数を返します。`real()` は `[0,1)` の `double` を返します。

**制約**

- `bound >= 1`

**計算量**　`below` は期待 $O(1)$。`real` は $O(1)$。

### shuffle

```cpp
template<std::random_access_iterator It> void shuffle(It first, It last);
```

可変なランダムアクセスイテレータの半開区間 `[first,last)` をその場で並べ替えます。

**制約**

- 同じ列の有効な順方向区間を渡す。

**計算量**　要素数 $L$ として期待 $O(L+1)$

## 使用例

```cpp
ahc::Random random(42);
vector<int> order{0,1,2,3};
random.shuffle(order.begin(), order.end());
int chosen = order[random.below(order.size())];
double acceptance_sample = random.real();
```
