# 平方因子を持たない整数の個数

[C++コード](../../../MathNumberTheory/counting_squarefrees.cpp)

1以上N以下の整数のうち、素数の平方で割り切れないものを数えます。

## 前提条件

`N` は `uint64_t` です。1は数え、0は数えません。`N=0` の結果は0です。平方根の境界と総和を128ビット整数で処理します。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `count_squarefrees(N)` | `uint64_t`。平方因子を持たない整数の個数 | $O(N^{2/5}+1)$ 時間・領域 |

## 計算方法

メビウス反転による $\sum_d\mu(d)\lfloor N/d^2\rfloor$ を計算します。小さい $d$ は線形篩で列挙し、大きい $d$ は商が等しい範囲をメルテンス関数の差で集計します。大きい $N$ を使うときは実行時間とメモリ上限を確認します。

## 使用例

```cpp
assert(count_squarefrees(10)==7);
assert(count_squarefrees(0)==0);
```

## 関連問題

- [Library Checker — Counting Squarefrees](https://judge.yosupo.jp/problem/counting_squarefrees)
