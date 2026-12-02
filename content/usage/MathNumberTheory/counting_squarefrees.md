# 平方因子を持たない整数の個数

[C++コード](../../../MathNumberTheory/counting_squarefrees.cpp)

1以上N以下の整数のうち、素数の平方で割り切れないものを数えます。

## 前提条件

引数は `uint64_t` です。平方自由数は、どの素数の平方でも割り切れない正整数です。`1` も数えます。

## API

### count_squarefrees

```cpp
std::uint64_t count_squarefrees(std::uint64_t n);
```

$1\le x\le n$ の平方自由数の個数を返します。`n=0` なら0です。

**計算量**　時間・領域 $O(N^{2/5})$。平方の境界と和の中間値は128ビット整数で扱います。

## 計算方法

メビウス関数 $\mu$ を使うと答えは $\sum_{d\le \sqrt N}\mu(d)\lfloor N/d^2\rfloor$ です。小さい $d$ はふるいで処理し、大きい $d$ は同じ商になる区間をメルテンス関数の差でまとめます。メルテンス関数の計算では、添字が小さい側は直接、小さい床商が続く側は区間単位で処理します。

## 使用例

```cpp
assert(count_squarefrees(10)==7);
assert(count_squarefrees(0)==0);
```

## 関連問題

- [Library Checker — Counting Squarefrees](https://judge.yosupo.jp/problem/counting_squarefrees)
