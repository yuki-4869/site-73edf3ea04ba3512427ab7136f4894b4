# 疎な形式的冪級数

[C++コード](../../../FPSandPolynomial/sparse_fps.cpp)

非零項が少ない形式的冪級数に対して、逆数・対数・指数・整数乗・平方根を求めます。

## 前提条件

`Field` は素数法 $p$ のACL modintです。[平方剰余の平方根](../MathNumberTheory/modular_sqrt.md) を先に貼り付けます。

入力は `vector<pair<int,Field>>` の `{次数,係数}` です。次数は非負で、整列は不要です。同じ次数を合算し、次数 $n$ 以上の項を捨てた級数を $f$ とします。返り値は次数昇順に $n$ 項を並べます。$n$ は非負で、$n=0$ なら空の係数列を返します。

## API

### sparse_fps_inv / log / exp

| 呼び出し | 返り値 `vector<Field>` | $n>0$ での制約 |
| --- | --- | --- |
| `sparse_fps_inv(a,n)` | $1/f$ の係数を $x^n$ で打ち切る | $f(0)\ne 0$ |
| `sparse_fps_log(a,n)` | 定数項が0の $\log f$ | $f(0)=1$、$n\le p$ |
| `sparse_fps_exp(a,n)` | 定数項が1の $\exp f$ | $f(0)=0$、$n\le p$ |

### sparse_fps_pow

```cpp
template<class Field>
std::vector<Field> sparse_fps_pow(
    const std::vector<std::pair<int,Field>>& a, std::uint64_t exponent, int n);
```

$f^{\mathit{exponent}}$ を $x^n$ で打ち切ります。指数0では零級数に対しても定数項1の列です。指数が正で、最低次数と指数の積が $n$ 以上なら全要素0です。$n\le p$ とします。

### sparse_fps_sqrt

```cpp
template<class Field>
std::optional<std::vector<Field>> sparse_fps_sqrt(
    const std::vector<std::pair<int,Field>>& a, int n);
```

$g^2\equiv f\pmod{x^n}$ を満たす $g$ の係数列を1つ返します。$n\le p$ とします。非零の最低次数が奇数、またはその係数に法 $p$ の平方根がない場合は `nullopt` です。平方から定まらない高次係数は0にします。法2では $n\le 2$ の範囲で使えます。

## 計算方法

入力項数を $K$、合算・打ち切り後の非零項数を $S$ とします。整列・合算は $O(K\log K)$ で、次数順に整列済みなら $O(K)$。係数の漸化式は $O(n+nS)$、全体の領域は $O(n+K)$ です。整数乗には定数項の累乗 $O(\log(\mathit{exponent}))$、平方根には定数項の剰余平方根を求める時間を加えます。

ACLの `static_modint` では、逆数・対数・指数の漸化式で剰余の積を64ビット符号なし整数に加算し、オーバーフローする前に剰余を取ります。

定数と $x^d$ の二項からなる入力の逆数・対数、単項 $cx^d$ の指数級数では、$d$ の倍数の次数だけを計算します。長さ $n$ の出力を初期化した後の係数更新は $O(n/d)$ 回です。単項式の累乗・平方根では、最低次の係数だけを計算します。

## nullopt の扱い

`sparse_fps_sqrt` は指定精度で平方根が存在しないと `nullopt` を返します。例えば `mint` で `x` の平方根は`x^4` を法として存在しません。零多項式には全係数が `0` の平方根があります。

```cpp
using Terms = vector<pair<int,mint>>;
auto g = sparse_fps_sqrt(Terms{{2,1}},4);
if (g) cout << (*g)[1].val() << '\n';  // x^2 の平方根の一次係数
assert(!sparse_fps_sqrt(Terms{{1,1}},4));
auto z = sparse_fps_sqrt(Terms{},4);
assert(z && z->size() == 4 && (*z)[0] == 0);
```

<!-- optional-reference -->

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
