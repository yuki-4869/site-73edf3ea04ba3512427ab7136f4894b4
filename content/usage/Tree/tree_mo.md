# 木上のMo法（頂点・辺のパスクエリ）

[説明書の目次](../index.md) · [実装](../../../Tree/tree_mo.cpp)

静的な木で「頂点 $u$ から $v$ までのパスに何種類の色が現れるか」といったクエリをまとめて処理します。パスの両端で頂点や辺を1個ずつ追加・削除できれば、クエリごとにパス全体を走査せずに集計を使い回せます。

| 集計したい対象 | 使うライブラリ |
| --- | --- |
| 配列の区間 | [Mo法](../Search/mo.md) |
| 根付き木の各部分木 | [DSU on Tree](dsu_on_tree.md) |
| 任意の2頂点を結ぶパス | `TreeMo` |

クエリを並べ替えるため、すべての始点と終点を先に決められる場合に使います。点更新とパスの区間積をオンラインで処理したい場合は、[Heavy-Light Decomposition](hld.md) とセグメント木の組合せも検討してください。

## 前提・制約

- 頂点数を $N$、登録中のクエリ数を $Q$ とします。$1\le N\le 2^{30}$、$0\le Q\le\mathrm{INT\_MAX}$ です。頂点とクエリIDは0-indexedです。
- `g` は連結な無向木の隣接リストです。各辺を両方向に1回ずつ登録します。自己ループ・多重辺は使えません。`Graph` では両方向に同じ重みを入れます。
- 頂点番号やサイズが範囲外の場合、無向木の条件を満たさない場合、両方向の重みが異なる場合は、メッセージを出さずに停止します。

## 構築方法

[共通設定](../common.md) に従い、基本テンプレートの型定義の後、`main` の外に実装を貼り付けます。`ll`、`vl`、`pll`、`graph`、`Graph` を使います。別途 `Mo` や `LCA` を貼り付ける必要はありません。

1. `TreeMo mo(g);` で木を渡します。
2. `mo.add_query(u,v)` でパスをすべて登録します。色の指定など、クエリごとに異なる情報は返されたIDで配列に保存します。
3. 集計を空にし、頂点なら `run`、辺なら `run_edges` を呼びます。`output(id)` の中で `ans[id]` に保存すれば、後で登録順に出力できます。

## コンストラクタ

```cpp
explicit TreeMo(const graph& g,ll root=0);
explicit TreeMo(const Graph& g,ll root=0);
```

`root` を根として、再帰を使わずに木を巡回し、頂点の初回訪問位置と巡回列を作ります。根は処理順に影響しますが、パスの向きは常にクエリの始点から終点です。構築後、入力への参照は保持しません。

- `graph` の `g[u]` には隣接頂点 `v` を入れます。各辺の重みを1として扱います。
- `Graph` の `g[u]` には `{v,w}` を入れます。`w` は `ll` の全範囲を使えます。辺IDを入れて外部配列から色や長さを引くこともできます。

**計算量**　時間・領域ともに $O(N)$。

## add_query

```cpp
int add_query(ll u,ll v);
```

始点 `u` から終点 `v` までの単純パスを登録し、登録順のIDを返します。同じパスを複数回登録しても別のIDになります。`u==v` なら頂点は `u` の1個、辺は0本です。

**計算量**　ならし $O(1)$ 時間。クエリ1件につき $O(1)$ 領域。

## size・clear

```cpp
int size() const;
void clear();
```

| 操作 | 動作・返り値 | 時間 |
| --- | --- | --- |
| `size()` | 登録中のクエリ数を返す | $O(1)$ |
| `clear()` | 木を残して全クエリを削除。次のIDは0。返り値なし | $O(Q)$ |

どちらも追加領域は $O(1)$ です。`clear()` 後もクエリ用配列の容量を再利用します。

## run

```cpp
template<class Add,class Remove,class Output>
void run(Add&& add,Remove&& remove,Output&& output) const;

template<class AL,class AR,class RL,class RR,class Output>
void run(AL&& al,AR&& ar,RL&& rl,RR&& rr,Output&& output) const;
```

**両端を含む頂点列**を集計します。引数が3個なら `add(v)` で頂点を加え、`remove(v)` で取り除きます。`v` は頂点番号 `int` です。出現回数のように左右を区別しない集計に使います。

引数が5個なら、パスを始点から終点に読んだときの左端と右端を区別できます。

| 操作 | 左端（始点側） | 右端（終点側） |
| --- | --- | --- |
| 頂点を追加 | `al(v)` | `ar(v)` |
| 頂点を削除 | `rl(v)` | `rr(v)` |

`output(id)` の時点で、指定した順の頂点列が揃っています。返り値はありません。計算量は `run_edges` と共通です。

## run_edges

```cpp
template<class Add,class Remove,class Output>
void run_edges(Add&& add,Remove&& remove,Output&& output) const;

template<class AL,class AR,class RL,class RR,class Output>
void run_edges(AL&& al,AR&& ar,RL&& rl,RR&& rr,Output&& output) const;
```

パスの**辺列**を集計します。操作の順番は `run` と同じで、追加・削除の引数が `int from,int to,ll w` の3個になります。`w` は構築時に渡した重みです。

- 引数が3個なら `add(from,to,w)`、`remove(from,to,w)` を左右共通で使います。
- 引数が5個なら左追加、右追加、左削除、右削除の順に渡します。
- `from` と `to` はパスを左から右にたどるときの辺の始点と終点です。**削除時も追加時と同じ向き**です。例えば `2→1→3` の左端の辺を外すときは `(2,1,w)` が渡ります。

`output(id)` の時点で、指定した順の辺列が揃っています。返り値はありません。

### 実行時の共通仕様

- 開始時の集計を空にします。追加と削除は互いに逆の操作にしてください。クエリ間の移動中には、回答対象に含まれない頂点や辺も一時的に出入りします。
- `output(int id)` は各IDでちょうど1回呼ばれます。呼び出し順は登録順とは限りません。コールバックの返り値は使いません。
- 実行中に登録内容を変更しないでください。終了時に集計は空に戻り、クエリは残ります。同じクエリに `run` と `run_edges` の両方を実行できます。
- $Q=0$ ならコールバックを呼ばず、$O(1)$ 時間・追加領域で終了します。

### 実行時間・領域

1回の実行で、並べ替えに $O(Q\log(Q+1))$ 時間、追加・削除は合計 $O(N\sqrt{Q})$ 回、`output` は $Q$ 回です。各コールバックが $O(1)$ なら、時間は $O(N\sqrt{Q}+Q\log(Q+1))$、追加領域は $O(N+Q)$ です。利用者側の集計や答えの保存領域は別途必要です。

## 使用例

### パス上の色の種類数

色ごとに出現回数を持ち、回数が0から1になるときに種類数を増やし、1から0になるときに減らします。

```cpp
graph g={{1},{0,2,3},{1,4},{1},{2}};
vl color={0,1,1,2,0};
TreeMo mo(g);
mo.add_query(3,4);
mo.add_query(2,2);
mo.add_query(4,0);

vl freq(3),ans(mo.size());
ll kinds=0;
mo.run([&](int v){if(++freq[color[v]]==1)++kinds;},
       [&](int v){if(--freq[color[v]]==0)--kinds;},
       [&](int id){ans[id]=kinds;});
assert((ans==vl{3,1,2}));
assert(kinds==0);
```

最初のパスは $3\to1\to2\to4$ です。色は順に $2,1,1,0$ なので、答えは3です。

### 向きで費用が変わる辺

番号が小さい頂点から大きい頂点へ進む費用を $w$、逆向きを $2w$ とします。

```cpp
Graph g={{{1,5}},{{0,5},{2,8},{3,2}},{{1,8}},{{1,2}}};
TreeMo mo(g,1);
mo.add_query(2,3);
mo.add_query(3,2);
mo.add_query(1,1);
vl ans(mo.size());
ll sum=0;
auto cost=[](int a,int b,ll w){return a<b?w:2*w;};
mo.run_edges([&](int a,int b,ll w){sum+=cost(a,b,w);},
             [&](int a,int b,ll w){sum-=cost(a,b,w);},
             [&](int id){ans[id]=sum;});
assert((ans==vl{18,12,0}));
```

### 頂点の並びを保つ

左右別の操作で両端キューを管理します。`output` で列全体をコピーする場合は、その長さに比例する時間が別途かかります。

```cpp
TreeMo mo(graph{{1},{0,2,3},{1},{1}});
mo.add_query(2,3);
mo.add_query(3,2);
deque<int> path;
vvl ans(mo.size());
mo.run([&](int v){path.push_front(v);},
       [&](int v){path.push_back(v);},
       [&](int){path.pop_front();},
       [&](int){path.pop_back();},
       [&](int id){ans[id].assign(path.begin(),path.end());});
assert((ans==vvl{{2,1,3},{3,1,2}}));
assert(path.empty());
mo.clear();
assert(mo.size()==0);
```

## 計算方法

深さ優先探索で子へ移るたび、親へ戻るたびに、移動先の頂点を記録します。根を先頭に含めた長さ $2N-1$ の巡回列では、隣り合う2項が必ず辺でつながっています。

各クエリを始点と終点の初回訪問位置の組に変換します。**2つの位置の大小は入れ替えません。** 左の位置が右の位置を越えても、両位置が指す頂点をつなぐ単純パスは一意です。

始点を隣の頂点へ移すとき、その頂点が現在のパスの2番目なら先頭を削除します。それ以外なら新しい始点を先頭に追加します。木には閉路がないため、これだけで新しい単純パスが得られます。終点も同様です。共通祖先を別途足し引きする必要はありません。

始点の位置を幅 $B=\max(1,\lfloor(2N-1)/\sqrt{Q}\rfloor)$ のブロックに分け、ブロックごとに終点の位置を昇順・降順と交互に並べます。始点は同じブロック内で高々 $B-1$ ずつ移動し、終点は各ブロックを一方向に走査します。これにより両端の移動回数を合計 $O(N\sqrt{Q})$ に抑えます。

## 練習問題

[AtCoder ABC133 F — Colorful Tree](https://atcoder.jp/contests/abc133/tasks/abc133_f) では、`Graph` の重みに辺IDを入れ、`run_edges` でパスの全長、色ごとの長さの和と本数を管理できます。色 $x$ の辺の長さをすべて $y$ とみなす場合の答えは `total-sum[x]+cnt[x]*y` です。
