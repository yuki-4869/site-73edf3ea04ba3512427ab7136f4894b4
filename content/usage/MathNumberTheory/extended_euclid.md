# 拡張ユークリッド互除法

[説明書の目次](../index.md) · [コード](../../../MathNumberTheory/extended_euclid.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/453ac9bf4aec23eb1c5a7ebdf6aef5778fc1c2f7/MathNumberTheory/extended_euclid.cpp)

Bézout係数、逆元、一次不定方程式、一次合同式を計算します。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

a,b,c=方程式の係数、mod=正の法。

**共通の前提**

- mod>0。solveはa,bの少なくとも一方が非0。計算結果と返却する係数がlong longに収まること。

## ext_euclid::extgcd

```cpp
Result extgcd(ll a,ll b);
```

`Result{g,x,y}` を返し、$ax+by=g$ を満たします。`g` は非負の最大公約数です。商と剰余は通常64ビット整数で計算し、`LLONG_MIN` を含む場合は128ビット整数を使います。係数の途中計算は常に128ビットです。

**計算量**

- O(log(max(|a|,|b|)))。

## ext_euclid::bezout

```cpp
pair<ll,ll> bezout(ll a,ll b);
```

extgcdのx,yだけをpairで返します。

**計算量**

- extgcdと同じ。

## ext_euclid::inverse

```cpp
optional<ll> inverse(ll a,ll mod);
```

aのmod逆元を [0,mod) で返し、存在しなければnullopt。

**計算量**

- O(log mod)。

## ext_euclid::solve

```cpp
optional<Diophantine> solve(ll a,ll b,ll c);
```

a*x+b*y=cの解がなければnullopt。存在すればDiophantine{x,y,dx,dy,g}。一般解は `(x+dx*t,y+dy*t)` です。`a=LLONG_MIN` でも、最大公約数・解・刻み幅が `long long` に収まる場合に使えます。

**計算量**

- extgcdと同じ。

## ext_euclid::congruence

```cpp
optional<Congruence> congruence(ll a,ll b,ll mod);
```

a*x≡b (mod mod)の解がなければnullopt。存在すれば `Congruence` の `x` と `mod` に解の代表と周期が入ります。全解は整数 `t` に対する `x + mod * t` です。

**計算量**

- O(log mod)。

## ext_euclid::divide_mod

```cpp
optional<ll> divide_mod(ll a,ll b,ll mod);
```

逆元が存在すればa/b mod modを [0,mod) で返し、存在しなければnullopt。

**計算量**

- O(log mod)。

## nullopt の扱い

`inverse` と `divide_mod` は必要な逆元がなければ、`solve` と `congruence` は解がなければ `nullopt` です。例えば法6で2の逆元は存在しませんが、合同式 `2x ≡ 4 (mod 6)` には解があります。合同式の解を求めたい場合は `congruence` を選びます。

```cpp
auto inv = ext_euclid::inverse(2,6);
cout << inv.value_or(-1) << '\n';      // -1
assert(!ext_euclid::divide_mod(4,2,6));
auto sol = ext_euclid::congruence(2,4,6);
if (sol) cout << sol->x << ' ' << sol->mod << '\n';  // 2 3
assert(!ext_euclid::solve(6,9,1));
```

<!-- optional-reference -->

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
auto r=ext_euclid::extgcd(30,18);
assert(r.g==6 && 30*r.x+18*r.y==6);
assert(ext_euclid::inverse(3,7).value()==5);
auto s=ext_euclid::solve(6,9,3); assert(s && 6*s->x+9*s->y==3);
```

## メモリ

O(1)。

## 使用例の確認状況

GCC 13.3.0、`-std=c++23` とACLで、掲載例のコンパイル・実行および `assert` の成功を確認しました。

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
