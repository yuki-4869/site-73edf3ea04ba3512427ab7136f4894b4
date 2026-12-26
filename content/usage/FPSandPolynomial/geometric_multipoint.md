# 等比数列上の多点評価・補間

[C++コード](../../../FPSandPolynomial/geometric_multipoint.cpp)

点列 first・first×ratio・first×ratio²・… における多項式の値を一括評価し、値の列から係数を復元します。

## 前提条件

先に [形式的冪級数 FPS](fps.md) を貼り付けます。係数は次数昇順で、型 `mint` の法は998244353です。`codecf` では `<atcoder/convolution>` を追加します。

点列を $x_i=\mathit{first}\,\mathit{ratio}^i$ とします。`ratio=0` の場合も $x_0=\mathit{first}$ です。NTTを使う場合の入力長の上限は、各関数の制約を参照してください。

## API

### geometric_multipoint_evaluation

```cpp
vmi geometric_multipoint_evaluation(
    const FPS& polynomial, mint first, mint ratio, int count);
```

$0\le i<\mathit{count}$ の順に `polynomial` の値を返します。点の重複は許容します。`count=0` なら空、係数列が空なら全要素0です。

**制約**　`count` は非負。係数数を $D$、照会点数を $K$ とすると、NTTを使う経路では $D+K-1\le 2^{23}$。

**計算量**　時間 $O((D+K)\log(D+K))$、領域 $O(D+K)$。評価点が4個以下なら各点をHorner法で評価します。公比0・1または定数多項式も含め、これらの場合は時間 $O(D+K)$ です。

### geometric_polynomial_interpolation

```cpp
std::optional<FPS> geometric_polynomial_interpolation(
    const vmi& values, mint first, mint ratio);
```

`values[i]` を点 $x_i$ での値とし、次数が $K$ 未満の多項式を係数列で返します。$K$ は値の個数です。異なる点が $K$ 個そろわない場合は `nullopt`。空入力は値を持つ `optional` を返し、中の `FPS` が空です。

**制約**　NTTを使う経路では $2K-1\le 2^{23}$。

**計算量**　時間 $O(K\log K)$、領域 $O(K)$。

## 計算方法

評価では $\mathit{ratio}^{ij}$ を前後の係数と畳み込みの核に分解します。必要な部分に係数の折り返しが重ならない巡回畳み込みを使い、変換長を短縮します。補間では点列を根に持つ多項式を利用し、各点での微分値とLagrange補間を同じ評価・畳み込みに帰着します。

補間点が重複すれば `nullopt` です。公比 $1$ または $-1$ は点数から重複を判定でき、一般の公比は最初に $1$ に戻った時点で判定できます。

## nullopt の扱い

`geometric_polynomial_interpolation` は補間点が重複すると `nullopt` を返します。入力が空なら空の係数列が入ります。係数を読むときは、補間の成否と配列の長さを順に確認します。

```cpp
auto f = geometric_polynomial_interpolation(vmi{4,9},1,2);
if (f && !f->empty()) cout << (*f)[0].val() << '\n';
assert(!geometric_polynomial_interpolation(vmi{4,9},1,1));  // 点 1 が重複
auto empty_result = geometric_polynomial_interpolation(vmi{},1,2);
assert(empty_result && empty_result->empty());
```

<!-- optional-reference -->

## 使用例

```cpp
FPS f={1,2,1};
auto y=geometric_multipoint_evaluation(f,1,2,3);
assert((y==vmi{4,9,25}));
auto restored=geometric_polynomial_interpolation(y,1,2);
assert(restored&&*restored==f);
```

## 関連問題

- [Library Checker — Multipoint Evaluation on Geometric Sequence](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence)
- [Library Checker — Polynomial Interpolation on Geometric Sequence](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence)
