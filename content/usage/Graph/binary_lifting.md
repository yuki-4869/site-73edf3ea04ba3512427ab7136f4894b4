# DoublingFunctionalProd

各頂点の移動先が1つのグラフで、サイクルを何周したかも含めて移動の値を順に集約します。

[DoublingFunctional](functional_graph.md) · [DoublingDag](doubling_dag.md) · [DoublingDagProd](doubling_dag_prod.md)

## 引数と制約

- `to` は長さ $N$ の `vl` です。頂点は 0 始まりで、$N$ は `int` に収まるものとします。
- 各頂点から出る辺は 1 本です。$0 \le \mathrm{to}[v] < N$ を満たす必要があります。自己ループも使えます。
- `distance` と `meet` は 0 回目を含みます。始点が同じなら両方とも `0` です。
- `jump` と `jump_all` の回数は `unsigned long long` で、最大 $2^{64}-1$ です。`get(v,i)` の指数は $0 \le i < 64$ です。
- `get(v,i)` は $2^i \le N$ なら定数時間で、それを超えても `jump` を使って求められます。
- `a` は長さ $N$ の `vector<S>` です。`a[v]` を辺 $v \to \mathrm{to}[v]$ に割り当てます。最後に到着した頂点から出る辺は数えません。
- `op(x,y)` は左から移動順に適用します。結合則を満たし、`e()` が両側単位元となる演算を使います。可換性は不要です。途中の計算も含めて `S` の範囲内に収めてください。計算量は演算・コピー・判定が定数時間の場合です。
- 表中の `U` は `unsigned long long`、`LL` は基本テンプレートの符号付き 128 ビット整数です。`min_steps_if` は最大回数と失敗時の `-1` を区別できます。

## 構築と再構築

`K` は事前に集約表を作る移動回数の上限です。省略すると 1 回分だけ用意し、必要になった段を追加します。指定した場合も、より大きい照会に合わせて拡張します。

集約表の段数を $B$ とします。最大で 64 段です。表の計算量に加え、初めて使う段ごとに $O(N)$ の時間と領域が必要です。例えば最大 $10^{18}$ 回までの集約を先に用意するなら `K=1000000000000000000ULL` とします。

個別の辺の更新には対応していません。変更後は `build` で再構築します。保持領域は構築時間と同じオーダーです。

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `DoublingFunctionalProd<S,op,e> db(to,a);` | `—` | 構築。集約表は後から拡張 | $O(N \log N)$ |
| `DoublingFunctionalProd<S,op,e> db(to,a,K);` | `—` | 構築 | $O(N (\log N + B))$ |
| `db.build(to,a)` | `void` | 再構築。集約表は後から拡張 | $O(N \log N)$ |
| `db.build(to,a,K)` | `void` | 再構築 | $O(N (\log N + B))$ |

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

## 集約と条件探索

`max_right` は `g(e())` が真で、真から偽へ高々 1 回変わる判定を使います。`min_steps_if` は偽から真へ高々 1 回変わる判定を使い、`g(e())` が真なら `0` です。どちらも返すのは移動回数です。

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `db.prod(v,k)` | `S` | k 回の移動の集約値 | $O(B)$ |
| `db.query(v,k)` | `pair<ll,S>` | k 回後の頂点と集約値 | $O(B)$ |
| `db.prod_all(k)` | `vector<S>` | 全始点の prod(v,k) を添字順に返す | $O(N B)$ |
| `db.max_right(v,limit,g)` | `U` | limit 回以内で g が真となる最大移動回数 | $O(B)$ |
| `db.min_steps_if(v,limit,g)` | `LL` | limit 回以内で g が真となる最小移動回数。なければ -1 | $O(B)$ |

## 以前のクラス名を使う場合

`BinaryLifting<T>` では単位元を値で渡します。`jump`、`prod`、`query` と `to[i][v]`、`dat[i][v]` を利用できます。初期化時に 64 段すべてを計算するため、加算では特に型の上限に注意してください。

| 呼び出し | 返り値 | 内容 | 計算量 |
| --- | --- | --- | --- |
| `FunctionalGraph fg(to);` | `—` | サイクル分解のみ。上記のサイクル情報を取得可能 | $O(N)$ |
| `fg.build(to)` | `void` | サイクル分解の再構築 | $O(N)$ |
| `BinaryLifting<T> bl(to,a,unit,combine);` | `—` | 従来の集約形式。64段を構築 | $O(64N)$ |

## サイクルに入った後の移動

入口までの距離を $D$、サイクル長を $L$ とします。$k \ge D$ のとき、移動先は $D+(k-D)\bmod L$ 回進んだ頂点と一致します。集約値は周回によって変わるため、`prod` と `query` は元の回数で計算します。

同時に出発した 2 人の入口までの距離が異なるとき、出会える最初の候補は両者がサイクルに入った時刻です。その時刻に別の頂点にいれば、以後も同じ間隔を保ちます。

## 使用例

```cpp
constexpr auto op=[](ll a,ll b){return a+b;};
constexpr auto e=[](){return 0LL;};
vl to={1,2,0}, a={2,3,5};
DoublingFunctionalProd<ll,op,e> db(to,a,10);
auto [v,sum]=db.query(0,4);
assert(v==1 && sum==12);
assert(db.prod(0,3)==10);
assert(db.max_right(0,10,[](ll x){return x<=12;})==4);
assert(db.min_steps_if(0,10,[](ll x){return x>=13;})==5);
```
