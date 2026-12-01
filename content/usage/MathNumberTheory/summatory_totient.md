# トーティエント関数の累積和

Euler のトーティエント関数 $\varphi$ の累積和を求めます。先に [線形篩](linear_sieve.md) を貼ります。

## API

### summatory_totient

```cpp
template<class T> T summatory_totient(long long n);
```

$\sum_{i=1}^{n}\varphi(i)$ を `T` で返します。`n=0` は0で、$\varphi(1)=1$ です。$n^{2/3}$ 程度まで前計算し、残りの値は $\lfloor n/k\rfloor$ の昇順に求めます。各値を計算するときは整数除算の商が同じ範囲をまとめ、計算済みの値を添字で直接参照します。三角数の計算に法上の2の逆元は不要です。

**制約**

- $0\le n\le 10^{10}$。`T` は正確な整数演算用の `__int128` または `modint` など。

**計算量**　時間・領域 $O(n^{2/3})$。$n=0$ なら定数時間で0を返します。

## 使用例

```cpp
if(summatory_totient<mint>(10)!=32 || summatory_totient<__int128>(0)!=0)std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/sum_of_totient_function)
