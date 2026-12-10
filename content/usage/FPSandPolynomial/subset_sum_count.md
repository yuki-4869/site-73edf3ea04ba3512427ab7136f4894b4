# 部分集合和の個数

[説明書の目次](../index.md) · [コード](../../../FPSandPolynomial/subset_sum_count.cpp)

非負整数列から、各和を作る部分集合の個数を母関数で一括計算します。

## 準備

[FPS](fps.md) または [法 $10^9+7$ のFPS](fps_mod1000000007.md) を先に貼り付けます。 `codecf` は `<atcoder/convolution>` を有効にします。

## 前提

入力は非負整数の列です。同じ値でも添字が異なれば別の要素として選べます。各添字は高々1回選び、空集合も1通りと数えます。

## API

### subset_sum_count

```cpp
std::vector<FPS::value_type> subset_sum_count(const vl& values, int limit);
```

返り値 `ways[s]` は、選んだ値の和が `s` になる添字集合の個数です。要素は `s=0..limit` の順に並びます。値0の要素は選ぶ場合と選ばない場合の両方を数えます。正の値が `limit` より大きい要素はどの数え上げにも寄与しません。

**制約**　$0\le \mathit{limit}<p$。$p$ は使用するFPSの法です。内部のFPS指数計算が使う畳み込み長を環境の上限内に収めます。

**計算量**　入力長を $N$、`limit` を $L$、$L$ と対象の正の値の合計の小さい方を $D$、畳み込み時間を $\mathcal M(D)$ とします。時間 $O(N+L+D\log D+\mathcal M(D))$、領域 $O(L)$。$D\le 1$ の指数計算は $O(1)$ です。

母関数 $\prod_i(1+x^{a_i})$ の対数を集計し、形式的指数で係数に戻します。値0による定数倍は別に扱います。

正で $L$ 以下の値だけから作れる和には上限があるため、形式的指数は $D$ 次まで計算し、それより大きい添字の答えを0で埋めます。

対象の正の値が1種類 $w$ なら、その出現数を $c$ として $(1+x^w)^c$ の二項係数を順に生成します。零の要素の選び方は全係数に同じ倍率で反映します。この場合は入力と出力長に比例する時間です。

## 使用例

```cpp
auto counts=subset_sum_count(vl{0,1,1,3},4);
assert(counts[0]==2 && counts[1]==4 && counts[4]==4);
```

## 関連問題

- [Library Checker — #p Subset Sum](https://judge.yosupo.jp/problem/sharp_p_subset_sum)
