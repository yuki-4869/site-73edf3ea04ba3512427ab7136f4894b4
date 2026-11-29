# 行列式・逆行列

## API

| 操作 | 返り値と内容 |
| --- | --- |
| `matrix_determinant(a)` | `T`。行列式 |
| `matrix_inverse(a)` | `optional<vector<vector<T>>>`。逆行列。特異なら `nullopt` |

`a` は正方形の `vector<vector<T>>`。非零成分での除算を使うため、素数 mod の `modint` など厳密な体を指定します。空行列の行列式は1、逆行列は空行列です。入力は値渡しなので、不要になった行列は `std::move(a)` で渡せます。

## 計算量

行列式は行交換の符号と主成分の積を追いながら消去し、逆行列は単位行列と合わせて掃き出します。時間 $O(N^3)$、領域 $O(N^2)$ です。

## 使用例

```cpp
vector<vector<mint>> a={{1,2},{3,7}};
auto det=matrix_determinant(a);
auto inv=matrix_inverse(a);
if(det!=1||!inv||(*inv)[0][0]!=7||(*inv)[0][1]!=mint(-2))std::abort();
```

Library Checker の対応問題  [matrix_det](https://judge.yosupo.jp/problem/matrix_det) · [inverse_matrix](https://judge.yosupo.jp/problem/inverse_matrix)
