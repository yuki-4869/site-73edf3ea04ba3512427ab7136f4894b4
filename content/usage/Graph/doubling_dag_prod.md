# DoublingDagProd

右に進む経路で、指定した位置までの累積値や予算内の最大移動回数を求めます。

[DoublingFunctional](functional_graph.md) · [DoublingFunctionalProd](binary_lifting.md) · [DoublingDag](doubling_dag.md)

## 引数と制約

- `to` は長さ $N$ の `vl` です。頂点は 0 始まりで、$N$ は `int` に収まるものとします。
- 各頂点から出る辺は高々 1 本です。`to[v]` は $v$ より大きい頂点番号か、終点を表す `-1` です。配列全体の単調性は不要です。
- `l` は始点、`r` は比較する整数です。0 回目の始点も候補に含め、該当する頂点や回数がないときは `-1` を返します。
- `jump` と `jump_all` の回数は `unsigned long long` で、最大 $2^{64}-1$ です。`get(v,i)` の指数は $0 \le i < 64$ です。
- `a` は長さ $N$ の `vector<S>` です。`a[v]` を辺 $v \to \mathrm{to}[v]$ に割り当てます。最後に到着した頂点から出る辺は数えません。
- `op(x,y)` は左から移動順に適用します。結合則を満たし、`e()` が両側単位元となる演算を使います。可換性は不要です。途中の計算も含めて `S` の範囲内に収めてください。計算量は演算・コピー・判定が定数時間の場合です。
- 終点の `a[v]` は使いません。`prod` と `query` の回数は `ll` です。

## 構築と再構築

個別の辺の更新には対応していません。変更後は `build` で再構築します。保持領域は構築時間と同じオーダーです。

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `DoublingDagProd<S,op,e> db(to,a);` | `—` | 構築 | $O(N \log N)$ |
| `db.build(to,a)` | `void` | 再構築 | $O(N \log N)$ |

## 移動と到達判定

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `db.jump(v,k)` | `ll` | v から k 回移動した頂点。終点を越えると -1 | $O(\log N)$ |
| `db.jump_all(k)` | `vl` | 全始点の jump(v,k) を添字順に返す | $O(N \log N)$ |
| `db.get(v,i)` | `ll` | $2^i$ 回後の頂点。移動できなければ -1 | $O(1)$ |
| `db.last(v)` | `ll` | 最終到達頂点。終点からなら v | $O(1)$ |
| `db.depth(v)` | `ll` | 終点までの移動回数 | $O(1)$ |
| `db.distance(l,r)` | `ll` | l から r にちょうど着く回数。到達不能なら -1 | $O(\log N)$ |
| `db.reachable(l,r)` | `bool` | l から r にちょうど着けるか | $O(\log N)$ |

## 位置を指定する探索

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `db.min_steps(l,r)` | `ll` | r 以上に着く最小移動回数 | $O(\log N)$ |
| `db.max_steps(l,r)` | `ll` | r 以下に留まる最大移動回数 | $O(\log N)$ |
| `db.lower_bound(l,r)` | `ll` | 最初の r 以上の頂点 | $O(\log N)$ |
| `db.upper_bound(l,r)` | `ll` | 最初の r より大きい頂点 | $O(\log N)$ |
| `db.last_lt(l,r)` | `ll` | 最後の r 未満の頂点 | $O(\log N)$ |
| `db.last_le(l,r)` | `ll` | 最後の r 以下の頂点 | $O(\log N)$ |

## 集約と条件探索

`max_right` は `g(e())` が真で、真から偽へ高々 1 回変わる判定を使います。`min_steps_if` は偽から真へ高々 1 回変わる判定を使い、`g(e())` が真なら `0` です。どちらも返すのは移動回数です。

移動できないときや指定した到着点が存在しないとき、`prod`、`prod_to`、`prod_lt`、`prod_le` は `e()` を返します。0 回の集約と区別するには `query` の頂点や `reachable`、`last_lt`、`last_le` を確認します。

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `db.prod(v,k)` | `S` | k 回の移動の集約値 | $O(\log N)$ |
| `db.query(v,k)` | `pair<ll,S>` | k 回後の頂点と集約値。移動不能なら `{-1,e()}` | $O(\log N)$ |
| `db.prod_to(l,r)` | `S` | r にちょうど着くまでの集約値 | $O(\log N)$ |
| `db.prod_lt(l,r)` | `S` | last_lt(l,r) に着くまでの集約値 | $O(\log N)$ |
| `db.prod_le(l,r)` | `S` | last_le(l,r) に着くまでの集約値 | $O(\log N)$ |
| `db.max_right(v,g)` | `ll` | 終点までで g が真となる最大移動回数 | $O(\log N)$ |
| `db.min_steps_if(v,g)` | `ll` | 終点までで g が真となる最小移動回数。なければ -1 | $O(\log N)$ |

## 境界の読み方

経路が $0 \to 2 \to 5 \to 8$ の場合、4 にちょうど着くことはできません。4 以上には 2 回で到達し、4 以下に留まれるのは 1 回までです。

| 境界 r | distance | min_steps | max_steps | lower_bound | upper_bound | last_lt | last_le |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 4 | -1 | 2 | 1 | 5 | 5 | 2 | 2 |
| 5 | 2 | 2 | 2 | 5 | 8 | 2 | 5 |
| 9 | -1 | -1 | 3 | -1 | -1 | 8 | 8 |

各辺の費用が順に 3、4、6 なら、`prod_lt(0,5)` は 2 までの 3、`prod_le(0,5)` は 5 までの 7 です。予算による探索は費用が非負なら単調です。

## 使用例

```cpp
constexpr auto op=[](ll a,ll b){return a+b;};
constexpr auto e=[](){return 0LL;};
vl to={2,-1,5,-1,-1,8,-1,-1,-1}, a={3,0,4,0,0,6,0,0,0};
DoublingDagProd<ll,op,e> db(to,a);
ll k=db.max_right(0,[](ll x){return x<=10;});
auto [v,sum]=db.query(0,k);
assert(k==2 && v==5 && sum==7);
assert(db.prod_to(0,8)==13 && db.prod_lt(0,5)==3);
assert(db.prod_le(0,5)==7 && db.min_steps_if(0,[](ll x){return x>=8;})==3);
```
