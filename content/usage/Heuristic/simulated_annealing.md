# 焼き鈍し法・山登り法

スコアを最大化する焼きなましです。近傍の差分だけを先に求め、手を受理したときに状態を更新します。最小化したいときは、符号反転が可能な型を使って評価値を反転します。温度を変える型と、整数スコアで悪化量ごとの確率を再利用する型があります。

## API

### AnnealingSchedule

```cpp
AnnealingSchedule(double start, double finish);
double operator()(double progress) const;
```

始温度と終温度を指定します。`schedule(progress)` は経過率を $[0,1]$ に収めて温度を求めます。両端が正のとき対数空間で補間し、片端が0なら線形補間します。

**制約**

- 両温度は有限かつ非負。経過率に NaN は不可。

**計算量**　構築と評価は $O(1)$

### AnnealingLossTable

```cpp
explicit AnnealingLossTable(std::size_t max_loss, double temperature = 0);
void set_temperature(double temperature);
double temperature() const;
std::size_t max_loss() const;
```

`[1,max_loss]` の整数悪化量について受理確率を前計算します。温度変更は同じサイズの表を再計算します。`temperature()` と `max_loss()` は表の設定を返します。

**制約**

- 温度は有限かつ非負。

**計算量**　悪化量0から `max_loss` を含む表の長さを $L$ として、構築と温度変更は $O(L)$、取得は $O(1)$

### probability

```cpp
long double probability(std::uint64_t loss) const;
```

正の悪化量 $L$ の受理確率は $\exp(-L/T)$。表の外は式をその場で評価します。悪化量0なら1、正の悪化量で温度0なら0です。

**計算量**　$O(1)$

### Annealing / 状態の取得

```cpp
Annealing(State initial_state, Score initial_score);
const State& state() const;
Score score() const;
const State& best_state() const;
Score best_score() const;
```

初期状態とそのスコアで構築します。`State` は独立にコピーできる型を使います。現在状態・最良状態は `const State&`、スコアは値として取得します。最良状態はより高いスコアになったときに更新されます。

**計算量**　構築は状態のコピー1回。取得 $O(1)$。

### try_move

```cpp
template<class Sample, class Apply> bool try_move(Score delta, double temperature, Sample&& sample, Apply&& apply);
template<class Sample, class Apply> bool try_move(Score delta, const AnnealingLossTable& table, Sample&& sample, Apply&& apply) requires (std::signed_integral<Score> && sizeof(Score) <= sizeof(std::uint64_t));
```

`delta` は変更後から変更前を引いた差分です。非負なら受理し、負なら温度に従って判定します。受理時だけ `apply(State&)` を1回呼び、`true` を返します。`sample()` は悪化判定で使う $[0,1)$ の乱数を返します。

**制約**

- 差分と更新後のスコアは `Score` に収まること。浮動小数点では有限値を使う。
- 表を渡す版は符号付きの64ビット以下の整数スコア。温度を直接渡す場合は有限かつ非負。

**計算量**　コールバックの時間に加え $O(1)$。最良更新時には状態をコピーします。

## 使用例

1の個数を最大化するビット列で、1点反転の差分を渡します。 `sample` には [高速乱数](random.md) の `real()` も使えます。

```cpp
mt19937_64 engine(42);
auto sample = [&] { return generate_canonical<double,53>(engine); };
ahc::Annealing search(vector<int>(100,0), 0LL);
ahc::AnnealingSchedule temperature(2.0, 0.01);
for (int iter=0; iter<10000; ++iter) {
    int idx = uniform_int_distribution<int>(0,99)(engine);
    long long delta = search.state()[idx] ? -1 : 1;
    search.try_move(delta, temperature(iter / 9999.0),
        sample,
        [idx](auto& state) { state[idx] ^= 1; });
}
auto answer = search.best_state();
```

## 受理確率の前計算

悪化量の範囲が狭い整数スコアで、同じ温度で近傍をまとめて試すときに使います。温度を更新するごとに表を作り直すため、1試行ごとに温度を変える場合は温度を直接渡します。悪化量が表の範囲外でも、その場で同じ受理確率を計算します。表の使用領域はO(max_loss)です。

乱数の返り値が `double` または `float` なら、真の閾値以上で最小の `double` を前計算して比較します。乱数の取り得る値を考えると、元の `long double` の閾値を使った厳密な不等号と受理結果が一致します。 `probability()` は引き続き `long double` の確率を返し、その他の乱数の型でも従来の比較を使います。

```cpp
ahc::AnnealingLossTable loss_table(1);
for (int batch=0; batch<100; ++batch) {
    loss_table.set_temperature(temperature(batch / 99.0));
    for (int step=0; step<100; ++step) {
        int idx = uniform_int_distribution<int>(0,99)(engine);
        long long delta = search.state()[idx] ? -1 : 1;
        search.try_move(delta, loss_table, sample,
            [idx](auto& state) { state[idx] ^= 1; });
    }
}
```
