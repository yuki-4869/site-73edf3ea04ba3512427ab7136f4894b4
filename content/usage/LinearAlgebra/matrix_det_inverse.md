# 行列式・逆行列

素数 mod の `modint` など、厳密な体の上で正方行列の行列式と逆行列を求めます。両関数とも値渡しです。以後使わない行列なら `std::move(a)` で渡せます。

## API

### matrix_determinant

```cpp
template<class T> T matrix_determinant(vector<vector<T>> a);
```

行列式を要素と同じ型 `T` で返します。特異行列では0、0行0列では1です。

**制約**

- 全行の要素数は行数と同じ。全ての非零要素で除算できる厳密な体を使う。

**計算量**　時間 $O(N^3)$、領域 $O(N^2)$。

### matrix_inverse

```cpp
template<class T> optional<vector<vector<T>>> matrix_inverse(vector<vector<T>> a);
```

逆行列を返し、特異行列なら `nullopt` です。0行0列の逆行列は空行列です。

**制約**

- 正方行列を渡し、厳密な体を使う。

**計算量**　時間 $O(N^3)$、領域 $O(N^2)$。

ACLの `static_modint` を使った64行以上の行列では、消去中の積を64ビット符号なし整数で貯めてから剰余を取ります。この経路では追加の64ビット作業行列を使います。

## nullopt の扱い

`matrix_inverse` は特異行列なら `nullopt` を返します。0行0列では空の逆行列を返すので、最初の要素を読むときは `inv` と行数の両方を確認します。`(*inv)[i][j]` の括弧は、先に逆行列を取り出すために必要です。

```cpp
vector<vector<mint>> a = {{1,2},{3,7}};
auto inv = matrix_inverse(a);
if (inv && !inv->empty()) cout << (*inv)[0][0].val() << '\n';  // 7
assert(!matrix_inverse(vector<vector<mint>>{{1,2},{2,4}}));
auto empty_inv = matrix_inverse(vector<vector<mint>>{});
assert(empty_inv && empty_inv->empty());
```

<!-- optional-reference -->

## 使用例

```cpp
vector<vector<mint>> a={{1,2},{3,7}};
auto det=matrix_determinant(a);
auto inv=matrix_inverse(a);
if(det!=1||!inv||(*inv)[0][0]!=7||(*inv)[0][1]!=mint(-2))std::abort();
```

Library Checker の対応問題  [matrix_det](https://judge.yosupo.jp/problem/matrix_det) · [inverse_matrix](https://judge.yosupo.jp/problem/inverse_matrix)
