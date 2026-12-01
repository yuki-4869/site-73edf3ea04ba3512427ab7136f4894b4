# 疎な形式的冪級数

[C++コード](../../../FPSandPolynomial/sparse_fps.cpp)

非零項が少ない形式的冪級数に対して、逆数・対数・指数・整数乗・平方根を求めます。

## 前提条件

- 先に [平方剰余の平方根](../MathNumberTheory/modular_sqrt.md) を貼り付けます。`Field` は素数法のACL modintです。
- 入力は `vector<pair<int,Field>>` の `{次数,係数}`。次数は非負で、並び順は自由です。同じ次数は合計し、次数が $n$ 以上の項は省きます。
- 結果は係数を低次から並べた長さ $n$ の配列です。$n=0$ の結果は空です。対数・指数・整数乗・平方根では $n\le \mathrm{Field::mod}()$ とします。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `sparse_fps_inv(a,n)` | `vector<Field>`。逆級数。定数項は非零 | 下記 |
| `sparse_fps_log(a,n)` | `vector<Field>`。形式的対数。定数項は1 | 同上 |
| `sparse_fps_exp(a,n)` | `vector<Field>`。形式的指数。定数項は0 | 同上 |
| `sparse_fps_pow(a,k,n)` | `vector<Field>`。 `uint64_t` の $k$ 乗。 $k=0$ なら1 | 下記 |
| `sparse_fps_sqrt(a,n)` | `optional<vector<Field>>`。平方が $x^n$ 未満で一致する根。なければ `nullopt` | 下記 |

## 計算方法

非零項を使う係数の漸化式で、下位から順に計算します。整数乗と平方根は最低次項を取り出してから同じ形の漸化式を使います。平方根のうち、平方から決まらない高次係数は0にします。入力項数を $K$ とすると整列に $O(K\log(K+2))$、整列済みなら $O(K)$。その後は $O(n(K+1))$ 時間です。整数乗では定数項の累乗に $O(\log(k+2))$、平方根では定数項の平方剰余計算の時間もかかります。領域は $O(n+K+1)$ です。

## 使用例

```cpp
vector<pair<int,mint>> one_plus_x={{0,1},{1,1}};
assert((sparse_fps_inv(one_plus_x,4)==vmi{1,-1,1,-1}));
assert((sparse_fps_pow(one_plus_x,2,4)==vmi{1,2,1,0}));
auto log_value=sparse_fps_log(one_plus_x,4);
vector<pair<int,mint>> log_terms;
for(int i=1;i<4;++i)log_terms.emplace_back(i,log_value[i]);
assert((sparse_fps_exp(log_terms,4)==vmi{1,1,0,0}));
auto square_root=sparse_fps_sqrt(vector<pair<int,mint>>{{2,1}},4);
assert(square_root&&(*square_root)[1]*(*square_root)[1]==mint(1));
```

## 関連問題

- [Library Checker — Inverse of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/inv_of_formal_power_series_sparse)
- [Library Checker — Log of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse)
- [Library Checker — Exp of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/exp_of_formal_power_series_sparse)
- [Library Checker — Pow of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/pow_of_formal_power_series_sparse)
- [Library Checker — Sqrt of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series_sparse)
