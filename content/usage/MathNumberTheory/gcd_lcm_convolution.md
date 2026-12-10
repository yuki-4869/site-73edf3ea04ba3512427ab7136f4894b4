# GCD・LCM畳み込み

[実装](../../../MathNumberTheory/gcd_lcm_convolution.cpp)

重み付きの添字ペアを、最大公約数または最小公倍数ごとに集計します。

## 前提・制約

[約数・倍数ゼータ／メビウス変換](divisor_multiple_transforms.md) を先に貼り付けます。2列は同じ長さ $N+1$ で添字 $1,\ldots,N$ を使用。入力の添字0は無視し、出力の添字0は0。LCMが $N$ を超えるペアは除外します。型 T は零で初期化でき、加減算と乗算の代入演算を持ちます。変換途中を含む値が型の範囲内に収まるようにします。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `gcd_convolution(a,b)` | vector<T>。$c[g]=\sum_{\gcd(i,j)=g} a_i b_j$。 | 時間 $O(1+N\log\log(N+3))$、領域 $O(N+1)$ |
| `lcm_convolution(a,b)` | vector<T>。$c[l]=\sum_{\operatorname{lcm}(i,j)=l} a_i b_j$。 | 時間 $O(1+N\log\log(N+3))$、領域 $O(N+1)$ |

## アルゴリズム

GCDでは、$d$ が両方の添字を割るペアの総和を、各列の倍数ゼータ変換後の要素積で求めます。倍数メビウス変換で「ちょうど $d$」に戻します。LCMでは、両方の添字が $d$ を割るペアを集約するので、約数側の変換を使います。引数は値渡しで、呼び出し元の配列を書き換えません。

## 使用例

```cpp
vl a={0,0,2,0,0,0,0},b={0,0,0,3,0,0,0};
assert(gcd_convolution(a,b)[1]==6);
assert(lcm_convolution(a,b)[6]==6);
```

## 練習問題

- [Library Checker — Gcd Convolution](https://judge.yosupo.jp/problem/gcd_convolution)
- [Library Checker — Lcm Convolution](https://judge.yosupo.jp/problem/lcm_convolution)

## 参考

- [maspypy/library — nt/gcd_convolution.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/nt/gcd_convolution.hpp)
- [maspypy/library — nt/lcm_convolution.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/nt/lcm_convolution.hpp)
