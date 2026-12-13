# DoublingFunctional

各頂点の移動先が1つのグラフで、k回後の頂点や2人が同時に移動して初めて出会う時刻を求めます。

[DoublingFunctionalProd](binary_lifting.md) · [DoublingDag](doubling_dag.md) · [DoublingDagProd](doubling_dag_prod.md)

## 引数と制約

- `to` は長さ $N$ の `vl` です。頂点は 0 始まりで、$N$ は `int` に収まるものとします。
- 各頂点から出る辺は 1 本です。$0 \le \mathrm{to}[v] < N$ を満たす必要があります。自己ループも使えます。
- `distance` と `meet` は 0 回目を含みます。始点が同じなら両方とも `0` です。
- `jump` と `jump_all` の回数は `unsigned long long` で、最大 $2^{64}-1$ です。`get(v,i)` の指数は $0 \le i < 64$ です。
- `get(v,i)` は $2^i \le N$ なら定数時間で、それを超えても `jump` を使って求められます。

## 構築と再構築

個別の辺の更新には対応していません。変更後は `build` で再構築します。保持領域は構築時間と同じオーダーです。

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `DoublingFunctional db(to);` | `—` | 構築 | $O(N \log N)$ |
| `db.build(to)` | `void` | 再構築 | $O(N \log N)$ |

## 移動と到達判定

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `db.jump(v,k)` | `ll` | v から k 回移動した頂点 | $O(\log N)$ |
| `db.jump_all(k)` | `vl` | 全始点の k 回後の頂点を添字順に返す | $O(N \log N)$ |
| `db.get(v,i)` | `ll` | $2^i$ 回後の頂点（表の範囲内なら定数時間） | $O(\log N)$ |
| `db.distance(u,v)` | `ll` | u から初めて v に着く回数。到達不能なら -1 | $O(\log N)$ |
| `db.reachable(u,v)` | `bool` | u から v に到達できるか | $O(\log N)$ |
| `db.meet(u,v)` | `ll` | 2人が同時に進み初めて一致する時刻。会えなければ -1 | $O(\log N)$ |
| `db.orbit_size(v)` | `ll` | v を含めて到達できる異なる頂点数 | $O(1)$ |

## サイクル情報

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `db.is_cycle(v)` | `bool` | v 自身がサイクル上にあるか | $O(1)$ |
| `db.get_cycle_id(v)` | `ll` | 最終的に入るサイクルの番号 | $O(1)$ |
| `db.get_cycle_len(v)` | `ll` | そのサイクルの頂点数 | $O(1)$ |
| `db.get_dist(v)` | `ll` | 最初にサイクルに入るまでの辺数 | $O(1)$ |
| `db.get_root(v)` | `ll` | 最初に到達するサイクル上の頂点 | $O(1)$ |
| `db.get_cycle_pos(v)` | `ll` | 入口のサイクル内の位置（0 始まり） | $O(1)$ |

分解結果は直接参照できます。構築後に書き換えると前計算と矛盾するため、読み取り専用として扱います。

| メンバ | 内容 |
| --- | --- |
| `n`, `to[v]`, `rev[v]` | 頂点数、次の頂点、逆向き隣接リスト |
| `indeg[v]`, `on_cycle[v]` | 流入木を除いた後の入次数と、サイクル上かどうか |
| `cycle_id[v]`, `cycle_len[c]` | 到達するサイクルの番号と、サイクル c の長さ |
| `cycle_pos[v]` | v 自身のサイクル内位置。サイクル外なら `-1` |
| `dist[v]`, `root_cycle[v]`, `root_pos[v]` | 入口までの距離、入口の頂点とその位置 |

## 以前のクラス名を使う場合

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `FunctionalGraph fg(to);` | `—` | サイクル分解のみ。上記のサイクル情報を取得可能 | $O(N)$ |
| `fg.build(to)` | `void` | サイクル分解の再構築 | $O(N)$ |

## サイクルに入った後の移動

入口までの距離を $D$、サイクル長を $L$ とします。$k \ge D$ のとき、移動先は $D+(k-D)\bmod L$ 回進んだ頂点と一致します。これにより移動先の表は $O(\log N)$ 段で済みます。

同時に出発した 2 人の入口までの距離が異なるとき、出会える最初の候補は両者がサイクルに入った時刻です。その時刻に別の頂点にいれば、以後も同じ間隔を保ちます。

## 使用例

```cpp
vl to={1,2,3,2,1};
DoublingFunctional db(to);
assert(db.jump(0,1000000000000000000ULL)==2);
assert(db.get_root(0)==2 && db.get_cycle_len(0)==2);
assert(db.distance(0,3)==3 && db.distance(3,0)==-1);
assert(db.meet(0,4)==1 && db.meet(2,3)==-1);
```
