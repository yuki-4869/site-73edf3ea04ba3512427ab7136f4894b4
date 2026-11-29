# 動的な重み付き抽選

各要素の非負整数重みを更新し、重み付きの順序で指定順位に対応する添字を取得します。抽選では全重みが正のとき `select(rng.below(total()))` とすると、各添字は重みに比例した確率で選ばれます。

## API

### コンストラクタ・Weight

```cpp
explicit WeightedSampler(std::size_t n);
explicit WeightedSampler(std::span<const Weight> weights);
using Weight = std::uint64_t;
```

`(n)` は全重み0、`(weights)` は列をコピーして線形時間で構築します。

**制約**

- 重みの合計は `UINT64_MAX` 以下。

**計算量**　時間・領域 $O(N+1)$

### size / weight / total

```cpp
std::size_t size() const;
Weight weight(std::size_t i) const;
Weight total() const;
```

要素数、位置 `i` の重み、全重みを返します。

**制約**

- `weight` の `i` は `[0,size())`。

**計算量**　$O(1)$

### set

```cpp
void set(std::size_t i, Weight value);
```

位置 `i` の重みを `value` に置き換えます。0にすればその添字は抽選から外れます。

**制約**

- `0 <= i < size()`。更新後の合計が `UINT64_MAX` 以下。

**計算量**　$O(\log(N+2))$

### select

```cpp
std::size_t select(Weight rank) const;
```

添字を重みの回数ずつ並べた列の0始まり `rank` 番目を返します。重み0の位置は飛ばします。構築・更新時に全体の8分の7以上を占める要素を検出した場合、その要素の区間では $O(1)$ で返せます。

**制約**

- `0 <= rank < total()`

**計算量**　$O(\log(N+2))$

## 使用例

```cpp
vector<uint64_t> weights{2,0,3};
ahc::WeightedSampler sampler(weights);
assert(sampler.select(1) == 0 && sampler.select(2) == 2);
sampler.set(0,0);
assert(sampler.total() == 3 && sampler.select(0) == 2);
```
