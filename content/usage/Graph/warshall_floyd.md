# ワーシャル–フロイド法（辺追加対応）

[説明書の目次](../index.md) · [実装](../../../Graph/warshall_floyd.cpp)

重み付き有向グラフの全点対最短路を求めます。始点と終点が変わる多数の距離クエリに $O(1)$ で答えられます。構築後に辺を1本追加すると、全頂点対の距離と経路の復元情報を $O(N^2)$ で更新します。

負辺も使えます。負閉路があっても、始点からその閉路を経由して終点へ進める場合だけを「下限なし」と判定します。始点が1つで辺の追加がない場合は、[ベルマン–フォード法](bellman_ford.md) も使えます。

## 前提・制約

- 頂点数を $N$、初期辺数を $M$ とします。$0\le N\le\mathrm{INT\_MAX}$ で、頂点は0-indexedです。頂点数や頂点番号が範囲外なら、メッセージを出さずに停止します。
- `Graph` の `g[u]` にある `{v,w}` は、頂点 $u$ から $v$ への重み $w$ の有向辺を表します。自己ループ・多重辺も使えます。無向辺は両向きに入れます。
- 重みには `ll` の全範囲を使えます。距離は符号付き128ビット整数 `LL` で計算します。同じ辺を何度も通ってよく、各頂点から自分自身への重み0の空の経路も考えます。
- 距離と次の頂点を記録するため、各頂点対に `LL` と `int` を1個ずつ使います。各型が16バイトと4バイトの環境では、表の要素だけで約 $20N^2$ バイトです。

## コンストラクタ

```cpp
explicit WarshallFloyd(ll n);
explicit WarshallFloyd(const Graph& g);
```

[共通設定](../common.md) に従い、基本テンプレートの共通定義の後、`main` の外に貼り付けます。`Graph`、`ll`、`LL`、`vl` を使います。追加のヘッダーは不要です。

| 呼び出し | 構築する状態 | 時間 | 領域 |
| --- | --- | --- | --- |
| `WarshallFloyd fw(n);` | 頂点数 `n`、辺なし。自分自身への距離は0、ほかは未到達 | $O(N^2)$ | $O(N^2)$ |
| `WarshallFloyd fw(g);` | `g` の全辺を読み、全頂点対の最短路を計算 | $O(N^3+M)$ | $O(N^2)$ |

初期辺が多いときは、まとめて `Graph` に入れてから構築します。入力グラフは変更せず、構築後に参照を保持しません。

## add_edge

```cpp
bool add_edge(ll u,ll v,ll w);
```

重み `w` の有向辺 $u\to v$ を1本追加します。いずれかの頂点対で距離または状態が変われば `true`、すべて変わらなければ `false` を返します。更新後すぐに照会できます。

既存の辺より軽い辺を並行して追加すれば重みの減少も扱えます。辺の削除や重みの増加には対応しません。無向辺は `fw.add_edge(u,v,w);` と `fw.add_edge(v,u,w);` をそれぞれ呼びます。負の無向辺は往復すると負閉路になります。

**計算量**　最悪 $O(N^2)$ 時間、追加領域 $O(1)$。すでに $u$ から $v$ へ重み $w$ 以下で到達できる場合は $O(1)$ で `false` を返します。

## has_negative_cycle

```cpp
bool has_negative_cycle() const;
```

グラフ内のどこかに負閉路があれば `true` を返します。特定の頂点対への影響は `state(s,t)` で調べます。時間・追加領域ともに $O(1)$ です。

## state

```cpp
enum class State { unreachable, finite, negative_infinity };
State state(ll s,ll t) const;
```

始点 `s` から終点 `t` への距離の状態を `WarshallFloyd::State` として返します。

| 返り値 | 意味 |
| --- | --- |
| `State::unreachable` | 終点へ到達できない |
| `State::finite` | 有限の最短距離がある |
| `State::negative_infinity` | 負閉路を経由して終点へ進めるため、重みの合計をいくらでも小さくできる |

**計算量**　時間・追加領域ともに $O(1)$。

## distance

```cpp
optional<LL> distance(ll s,ll t) const;
```

`s` から `t` への最短距離が有限ならその値を返します。未到達または下限なしなら `nullopt` です。負辺がある場合は `-1` も正しい有限距離になり得ます。

**計算量**　時間・追加領域ともに $O(1)$。

## path

```cpp
optional<vl> path(ll s,ll t) const;
```

有限の最短距離を達成する経路を1つ、`s` と `t` を含む順序付きの頂点列として返します。多重辺の間では最小重みの辺を使えます。`s==t` で距離が有限なら `{s}` を返します。未到達または下限なしなら `nullopt` です。

**計算量**　返す頂点数を $K$ として、時間・返り値を含む領域ともに $O(K)$。`nullopt` の場合はともに $O(1)$。

## nullopt の扱い

`distance(s,t)` と `path(s,t)` は、未到達または負閉路の影響で距離に下限がないときに `nullopt` を返します。`state(s,t)` でその頂点対の状態を確認します。別の場所に負閉路があっても、距離が有限の組はあります。

```cpp
Graph g(3);
g[0] = {{1,2}};
g[1] = {{1,-1}};
WarshallFloyd fw(g);
for (int t : {0,1,2}) {
    auto d = fw.distance(0,t);
    if (d) cout << *d << '\n';        // 0 から 0 への距離は 0
    else if (fw.state(0,t) == WarshallFloyd::State::unreachable) cout << "INF\n";
    else cout << "-INF\n";
}
assert(fw.path(0,0) && !fw.path(0,1) && !fw.path(0,2));
```

<!-- optional-reference -->

## 使用例

```cpp
Graph g(4);
g[0]={{1,5},{2,12}};
g[1]={{2,-2}};
WarshallFloyd fw(g);
assert(fw.distance(0,2)==3);
assert((fw.path(0,2)==vl{0,1,2}));
assert(fw.state(0,3)==WarshallFloyd::State::unreachable);

bool changed=fw.add_edge(2,3,4);
assert(changed && fw.distance(0,3)==7);
fw.add_edge(2,1,1);
assert(fw.has_negative_cycle());
assert(fw.state(0,3)==WarshallFloyd::State::negative_infinity);
assert(!fw.distance(0,3) && !fw.path(0,3));
assert(fw.distance(0,0)==0);
```

最初の辺追加で $0\to1\to2\to3$ を重み7で通れるようになります。次に $2\to1$ を追加すると、$1\to2\to1$ を1周するたびに重みが1減ります。この閉路から頂点3には進めますが、頂点0に戻る道はないので、$0$ から $0$ への最短距離は0のままです。

## 計算方法

### 初期グラフ

ワーシャル–フロイド法（Floyd–Warshall）で、中継点として使える頂点を順に増やします。頂点 $k$ を使えるようにするとき、$i\to k$ と $k\to j$ がともに到達可能なら、現在の距離と両者の距離の和を比較します。$k$ から $k$ への距離が負なら、この頂点を経由できる対をすべて下限なしにします。片方の区間がすでに下限なしの場合も同様です。

### 辺を追加するとき

追加前の距離を $D$ とします。新しい辺 $u\to v$ を使う場合、$i\to u$ と $v\to j$ がともに到達可能であることが必要です。距離が有限に定まるなら、同じ辺を2回使う間にできる閉路を取り除けるため、次の候補だけを調べます。

$$
D'(i,j)=\min\{D(i,j),\ D(i,u)+w+D(v,j)\}.
$$

$v$ から $u$ に戻れて $D(v,u)+w<0$ なら、新しい辺を何度でも通って重みを減らせます。上の到達条件を満たす対はすべて下限なしです。新しい辺の前後のどちらかがすでに下限なしの場合も、その影響を伝えます。

## 練習問題

- [AOJ GRL_1_C — 全点対間最短経路](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_C&lang=ja) では、最初に `has_negative_cycle()` でグラフ全体を判定できます。
- [AtCoder ABC375 F — Road Blocked](https://atcoder.jp/contests/abc375/tasks/abc375_f) では、最後まで残る道路から構築します。クエリを逆順に処理すると、通行止めを両方向の辺追加として扱えます。
