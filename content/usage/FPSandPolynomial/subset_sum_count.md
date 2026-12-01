# 部分集合和の個数

[説明書の目次](../index.md) · [コード](../../../FPSandPolynomial/subset_sum_count.cpp)

非負整数列から、各和を作る部分集合の個数を母関数で一括計算します。

## 準備

[FPS](fps.md) または [法 $10^9+7$ のFPS](fps_mod1000000007.md) を先に貼り付けます。 `codecf` は `<atcoder/convolution>` を有効にします。

## 前提

入力は非負の `vl` です。値が等しくても添字が違えば異なる要素であり、空集合を含めます。
値が0の各要素には2通りの選択があり、すべての答えにその分の係数を掛けます。
`limit` は0以上、使用している法未満です。FPSのNTT長制限を満たす必要があります。
各値の出現数をまとめ、母関数 $\prod_i(1+X^{a_i})$ の対数を作ってから指数を取ります。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `subset_sum_count(a,limit)` | `vector<FPS::value_type>`。添字 `s` が和 `s` の個数。長さは `limit+1` | $O(N+L\log(L+2)+M(L+1))$ 時間、$O(L+1)$ 領域。$L=\text{limit}$、$M$ はFPS乗算時間 |

## 使用例

```cpp
auto counts=subset_sum_count(vl{0,1,1,3},4);
assert(counts[0]==2 && counts[1]==4 && counts[4]==4);
```

## 関連問題

- [Library Checker — #p Subset Sum](https://judge.yosupo.jp/problem/sharp_p_subset_sum)
