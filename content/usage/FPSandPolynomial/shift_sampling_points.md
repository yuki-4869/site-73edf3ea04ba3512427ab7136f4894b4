# 等間隔の標本点の一括シフト

[説明書の目次](../index.md) · [コード](../../../FPSandPolynomial/shift_sampling_points.cpp)

$f(0),f(1),\ldots,f(N-1)$ から、別の連続する点での値を一括で求めます。

## 準備

[FPS](fps.md) または [法 $10^9+7$ のFPS](fps_mod1000000007.md) を先に貼り付けます。 `codecf` は `<atcoder/convolution>` を有効にします。

## 前提

係数列の代わりに多項式の値 `values[i]=f(i)` を使います。値の個数を $N$ とすると、$N>0$ の場合は次数 $N$ 未満の多項式に対応します。空配列は零多項式です。

## API

### shift_sampling_points

```cpp
std::vector<FPS::value_type> shift_sampling_points(
    const std::vector<FPS::value_type>& values,
    FPS::value_type start, int count);
```

`f(start), f(start+1), ..., f(start+count-1)` の値を順に返します。`start` とその加算は `FPS::value_type` 上で行うため、法をまたぐと標本点も巡回します。`count=0` なら空です。

**制約**　法 $p$ に対して $0\le N,\mathit{count}\le p$。使うFPSの畳み込みサイズの範囲に収めます。

**計算量**　$Q=\mathit{count}$、係数列の長さ $D$ の畳み込み時間を $\mathcal M(D)$ とすると、時間 $O(\mathcal M(N+Q)+N+Q+\log p)$、領域 $O(N+Q)$。

既知の標本点は値をそのまま使います。未知の標本点はLagrange補間で計算します。連続する未知点が4点以下なら必要な係数だけを直接計算し、それより長い区間では畳み込みを使います。

## 使用例

```cpp
using C=FPS::value_type;
auto values=shift_sampling_points(vector<C>{0,1,4},C(-1),5);
assert((values==vector<C>{1,0,1,4,9}));
```

## 関連問題

- [Library Checker — Shift of Sampling Points of Polynomial](https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial)
- 連続する標本から一点を評価する応用例 [ABC208の解説](https://atcoder.jp/contests/abc208/editorial/2219?lang=ja)。
