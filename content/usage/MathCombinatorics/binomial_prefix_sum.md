# 二項係数の累積和

[説明書の目次](../index.md) · [コード](../../../MathCombinatorics/binomial_prefix_sum.cpp)

F(n,k)=Σ_{i=0}^k C(n,i)を計算し、nとkを近接状態へ動かす際に更新します。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

dn,dkはn,kの変化量。k<0ではF=0、k>=nではF=2^n。

**共通の前提**

- 共通テンプレートの `mint`・`nCr`・`rep`・`ensure_factorial`・`fac`・`finv`・`pow2` を使用します。n>=0、到達先もn>=0。階乗法によるnCrが有効な範囲（N+100<mod）とし、必要な最大nまで階乗を先に用意します。

<details>
<summary>API一覧</summary>

- [コンストラクタ](#api-1)
- [binom_prefix_sum](#api-2)
- [BinomPrefixState::value](#api-3)
- [BinomPrefixState::down_keep](#api-4)
- [BinomPrefixState::down_decrease](#api-5)
- [BinomPrefixState::up_keep](#api-6)
- [BinomPrefixState::up_increase](#api-7)
- [BinomPrefixState::shift](#api-8)
- [BinomPrefixState::shifted_value](#api-9)

</details>

## 型・テンプレート引数

```cpp
struct BinomPrefixState;
```

## この実装の注意点

nCrの内部で階乗表が不足すると表の再構築が発生するため、上記のO(1)更新は前計算済みの場合です。dn=0ではdk=0しか指定できません。

<a id="api-1"></a>

## コンストラクタ

```cpp
BinomPrefixState(ll n_,ll k_);
```

`n=n_`、`k=k_` とし、二項係数の累積和を計算して現在値に持ちます。`n_ >= 0` が必要です。

**計算量**

- `binom_prefix_sum(n,k)` と同じです。

<a id="api-2"></a>

## binom_prefix_sum

```cpp
mint binom_prefix_sum(ll n,ll k);
```

F(n,k)をmintで返します。`0 <= k < n` では二項係数の対称性を使い、先頭の `k+1` 項を足すか、末尾の `n-k` 項を総和から引きます。

**計算量**

- $k<0$ なら $O(1)$。
- $0\le k<n$ なら階乗表の前計算後に $O(\min(k+1,n-k))$。
- $k\ge n$ なら $2^n$ を返します。`pow2[n]` があれば $O(1)$、階乗表の範囲外なら繰り返し二乗法で $O(\log n)$。

<a id="api-3"></a>

## BinomPrefixState::value

```cpp
mint value() const;
```

現在のF(n,k)を返します。

**計算量**

- O(1)。

<a id="api-4"></a>

## BinomPrefixState::down_keep

```cpp
void down_keep();
```

(n,k)から(n-1,k)へ更新します。

**制約**

- n>=1

**計算量**

- O(1)。

<a id="api-5"></a>

## BinomPrefixState::down_decrease

```cpp
void down_decrease();
```

(n,k)から(n-1,k-1)へ更新します。

**制約**

- n>=1

**計算量**

- O(1)。

<a id="api-6"></a>

## BinomPrefixState::up_keep

```cpp
void up_keep();
```

(n,k)から(n+1,k)へ更新します。

**計算量**

- O(1)。

<a id="api-7"></a>

## BinomPrefixState::up_increase

```cpp
void up_increase();
```

(n,k)から(n+1,k+1)へ更新します。

**計算量**

- O(1)。

<a id="api-8"></a>

## BinomPrefixState::shift

```cpp
void shift(ll dn,ll dk);
```

(n+dn,k+dk)へ状態を更新します。

**制約**

- dn>=0なら0<=dk<=dn、dn<0ならdn<=dk<=0

**計算量**

- O(|dn|)。

<a id="api-9"></a>

## BinomPrefixState::shifted_value

```cpp
mint shifted_value(ll dn,ll dk) const;
```

状態を変更せず、shift後に得るFを返します。

**制約**

- shiftと同じ制約

**計算量**

- O(|dn|)。

## 状態の値

`state.n` と `state.k` が現在の $N,K$、`state.sum` が対応する二項係数の累積和です。いずれも $O(1)$ で参照できます。`BinomPrefixState::inv2` は遷移で使う `mint(2).inv()`。状態を移すときは `shift` などを使い、`n,k` と累積和を同時に更新します。

和の各項の積は64ビット整数でまとめて加算し、一定個数ごとに法で剰余を取ります。

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
factorial(10);
BinomPrefixState s(4,2); assert(s.value().val()==11);
s.shift(1,1); assert(s.value().val()==26);
s.shift(-1,-1); assert(s.value().val()==11);
```

## メモリ

状態はO(1)、階乗表O(最大n)。

## 使用例の確認状況

GCC 13.3.0、`-std=c++23` とACLで、掲載例のコンパイル・実行および `assert` の成功を確認しました。

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
