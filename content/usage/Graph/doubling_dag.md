# DoublingDag

右に進む経路で、目的地にちょうど着く回数と、目的地を通り過ぎてもよい場合の最小回数を区別して求めます。

[DoublingFunctional](functional_graph.md) · [DoublingFunctionalProd](binary_lifting.md) · [DoublingDagProd](doubling_dag_prod.md)

## 引数と制約

- `to` は長さ $N$ の `vl` です。頂点は 0 始まりで、$N$ は `int` に収まるものとします。
- 各頂点から出る辺は高々 1 本です。`to[v]` は $v$ より大きい頂点番号か、終点を表す `-1` です。配列全体の単調性は不要です。
- `l` は始点、`r` は比較する整数です。0 回目の始点も候補に含め、該当する頂点や回数がないときは `-1` を返します。
- `jump` と `jump_all` の回数は `unsigned long long` で、最大 $2^{64}-1$ です。`get(v,i)` の指数は $0 \le i < 64$ です。

## 構築と再構築

個別の辺の更新には対応していません。変更後は `build` で再構築します。保持領域は構築時間と同じオーダーです。

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `DoublingDag db(to);` | `—` | 構築 | $O(N \log N)$ |
| `db.build(to)` | `void` | 再構築 | $O(N \log N)$ |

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

## 境界の読み方

経路が $0 \to 2 \to 5 \to 8$ の場合、4 にちょうど着くことはできません。4 以上には 2 回で到達し、4 以下に留まれるのは 1 回までです。

| 境界 r | distance | min_steps | max_steps | lower_bound | upper_bound | last_lt | last_le |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 4 | -1 | 2 | 1 | 5 | 5 | 2 | 2 |
| 5 | 2 | 2 | 2 | 5 | 8 | 2 | 5 |
| 9 | -1 | -1 | 3 | -1 | -1 | 8 | 8 |

## 使用例

```cpp
vl to={2,-1,5,-1,-1,8,-1,-1,-1};
DoublingDag db(to);
assert(db.jump(0,2)==5 && db.jump(0,4)==-1);
assert(db.distance(0,4)==-1 && db.min_steps(0,4)==2);
assert(db.max_steps(0,4)==1 && db.lower_bound(0,4)==5);
assert(db.last(0)==8 && db.depth(0)==3);
```
