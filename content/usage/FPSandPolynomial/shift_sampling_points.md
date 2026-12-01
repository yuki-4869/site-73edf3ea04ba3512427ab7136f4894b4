# 等間隔の標本点の一括シフト

[説明書の目次](../index.md) · [コード](../../../FPSandPolynomial/shift_sampling_points.cpp)

$f(0),f(1),\ldots,f(N-1)$ から、別の連続する点での値を一括で求めます。

## 準備

[FPS](fps.md) または [法 $10^9+7$ のFPS](fps_mod1000000007.md) を先に貼り付けます。 `codecf` は `<atcoder/convolution>` を有効にします。

## 前提

入力の長さを $N$ として多項式の次数は $N$ 未満です。空の入力は零多項式です。
出力点は `start+i` を法に合わせて解釈するので、法の境界をまたげます。`values.size()` と `count` はいずれも法以下です。
既知の点は直接コピーし、それ以外の点は等間隔Lagrange補間の和を畳み込みでまとめて計算します。FPSのNTT長制限を満たす必要があります。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `shift_sampling_points(values,start,count)` | `vector<FPS::value_type>`。 `f(start)` から順に `count` 点 | $O(M(N+Q)+N+Q+\log p)$ 時間、$O(N+Q+1)$ 領域。$Q=\text{count}$、$p$ は法、$M$ は乗算時間 |

## 使用例

```cpp
using C=FPS::value_type;
auto values=shift_sampling_points(vector<C>{0,1,4},C(-1),5);
assert((values==vector<C>{1,0,1,4,9}));
```

## 関連問題

- [Library Checker — Shift of Sampling Points of Polynomial](https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial)
- 連続する標本から一点を評価する応用例 [ABC208の解説](https://atcoder.jp/contests/abc208/editorial/2219?lang=ja)。
