# 等比数列上の多点評価・補間

[C++コード](../../../FPSandPolynomial/geometric_multipoint.cpp)

点列 first・first×ratio・first×ratio²・… における多項式の値を一括評価し、値の列から係数を復元します。

## 前提条件

先に [形式的冪級数 FPS](fps.md) を貼り付けます。係数は次数昇順で、型 `mint` の法は998244353です。`codecf` では `<atcoder/convolution>` を追加します。

点列を $x_i=\mathit{first}\,\mathit{ratio}^i$ とします。`ratio=0` の場合も $x_0=\mathit{first}$ です。NTT経路を使うときは内部の畳み込みの出力長が $2^{23}$ 以下になるようにします。下記の上界で判定できます。

## API

### geometric_multipoint_evaluation

```cpp
vmi geometric_multipoint_evaluation(
    const FPS& polynomial, mint first, mint ratio, int count);
```

$0\le i<\mathit{count}$ の順に `polynomial` の値を返します。点の重複は許容します。`count=0` なら空、係数列が空なら全要素0です。

**制約**　`count` は非負。係数数を $D$、照会点数を $K$ とすると、一般経路での畳み込みの出力長は高々 $2D+K-2$。

**計算量**　時間 $O((D+K)\log(D+K))$、領域 $O(D+K)$。

### geometric_polynomial_interpolation

```cpp
std::optional<FPS> geometric_polynomial_interpolation(
    const vmi& values, mint first, mint ratio);
```

`values[i]` を点 $x_i$ での値とし、次数が $K$ 未満の多項式を係数列で返します。$K$ は値の個数です。異なる点が $K$ 個そろわない場合は `nullopt`。空入力は値を持つ `optional` を返し、中の `FPS` が空です。

**制約**　一般経路での畳み込みの出力長は高々 $3K-2$。

**計算量**　時間 $O(K\log K)$、領域 $O(K)$。

## 計算方法

評価では $\mathit{ratio}^{ij}$ を前後の係数と畳み込みの核に分解します。補間では点列を根に持つ多項式を利用し、各点での微分値とLagrange補間を同じ評価・畳み込みに帰着します。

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
