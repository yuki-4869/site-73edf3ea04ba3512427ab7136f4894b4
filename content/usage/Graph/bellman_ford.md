# ベルマン–フォード法（負閉路判定・経路復元）

[説明書の目次](../index.md) · [コード](../../../Graph/bellman_ford.cpp)

負の重みを含むことがある有向グラフで、1つの始点から各頂点までの最短距離を求めます。始点から到達できる負閉路を経由して重みの合計をいくらでも小さくできる頂点も判定できます。距離が有限なら、実際にその距離で通れる頂点列を復元できます。

## 型・前提

- `Graph` は `vector<vector<pair<ll,ll>>>` です。`g[u]` 内の `{v,w}` は $u$ から $v$ への重み $w$ の有向辺を表します。頂点番号は0-indexedです。
- 頂点数 $N$ は1以上、$N$ と辺数 $M$ は `INT_MAX` 以下です。始点・辺の行き先・照会の頂点は $0$ 以上 $N$ 未満とします。制約に反する入力ではメッセージなしで停止します。
- 自己ループと多重辺を使えます。重みは `ll` の全範囲を取り、距離は `LL = __int128` で計算します。
- 最短距離を考える際は、同じ辺や頂点を繰り返し通って構いません。負閉路が影響するためには、始点からその閉路に到達でき、さらに閉路から照会先まで進める必要があります。始点自身への長さ0の経路も考えます。

## 構築方法

実装を基本テンプレートの共通定義の後、`main` の外に貼り付けます。型エイリアスは `Graph`、`ll`、`LL`、`vl`、`vb` を使います。追加のincludeやACLへの依存はありません。

## API

### コンストラクタ

```cpp
BellmanFord(const Graph& g,ll source);
```

グラフ `g` と始点 `source` を受け取り、全頂点の状態と、有限の最短距離を持つ頂点の復元情報を前計算します。入力グラフは変更・保持しません。始点を変える場合は構築し直します。

構築時間は最悪 $O(N+NM)$、入力を除いた領域は $O(N)$ です。距離の更新が起きない周回で緩和を切り上げます。

### state

```cpp
enum class State { unreachable, finite, negative_infinity };
State state(ll vertex) const;
```

照会先 `vertex` について `BellmanFord::State` の値を返します。

| 返り値 | 意味 |
| --- | --- |
| `State::unreachable` | 始点から到達できない |
| `State::finite` | 有限の最短距離がある |
| `State::negative_infinity` | 始点から負閉路を経て到達でき、距離に下限がない |

時間・追加領域は $O(1)$ です。

### distance

```cpp
optional<LL> distance(ll vertex) const;
```

`vertex` の状態が `finite` なら最短距離を返し、`unreachable` または `negative_infinity` なら `nullopt` を返します。2種類の `nullopt` は `state(vertex)` で区別できます。時間・追加領域は $O(1)$ です。

### path

```cpp
optional<vl> path(ll vertex) const;
```

`vertex` の状態が `finite` なら、始点と `vertex` を両方含む最短路の頂点列を1つ返します。`path(source)` で有限なら始点だけの列です。`unreachable` または `negative_infinity` なら `nullopt` を返します。

頂点列の連続する2頂点間に多重辺があるときは、その向きの最小重みの辺を選ぶと最短距離になります。返す頂点数を $K$ として時間と返り値を含む追加領域は $O(K)$、`nullopt` の場合はどちらも $O(1)$ です。

## nullopt の扱い

`distance(v)` と `path(v)` は、未到達でも負閉路の影響で下限がない場合でも `nullopt` になります。空の理由は `state(v)` で判定します。有限距離に `-1` があり得るため、`value_or(-1)` でまとめると区別できません。

```cpp
Graph g(4);
g[0] = {{1,-1},{2,0}};
g[2] = {{2,-1}};
BellmanFord bf(g,0);
for (int v : {1,2,3}) {
    auto d = bf.distance(v);
    if (d) cout << *d << '\n';       // 頂点 1 は -1
    else if (bf.state(v) == BellmanFord::State::unreachable) cout << "INF\n";
    else cout << "-INF\n";
}
assert(bf.path(1) && !bf.path(2) && !bf.path(3));
```

<!-- optional-reference -->

## 使用例

```cpp
Graph g(5);
g[0]={{1,4},{2,1}};
g[1]={{3,-8}};
g[2]={{2,-1}};
BellmanFord bf(g,0);
assert(bf.distance(3)==-4);
assert((bf.path(3)==vl{0,1,3}));
assert(bf.state(2)==BellmanFord::State::negative_infinity);
assert(bf.state(4)==BellmanFord::State::unreachable);
```

頂点2には負の自己ループがあり、頂点3へはそこから進めないため、頂点3の最短距離は有限のままです。

## アルゴリズム

始点から始め、直前の周回で距離が改善した頂点だけを次の走査対象にします。同じ周回で何度改善しても次のリストへの登録は1回です。対象が尽きるか、$N-1$ 周で緩和を終えます。各周回の後には、その回数以下の辺で到達する経路がすべて考慮されています。負閉路に影響されない頂点への最短距離は、頂点を繰り返さない高々 $N-1$ 辺の経路で実現できるため、この時点で確定しています。

最後の周回で距離が改善した頂点（初期状態では始点）の出辺を調べ、さらに緩和できる辺の行き先からグラフを探索して、負閉路の影響範囲を求めます。始点から到達可能な負閉路では、すべての辺について距離の改善が起こらないと仮定すると、辺の不等式を一周分足したときに閉路の重みが非負となり矛盾します。したがって各負閉路には、探索の開始点になる頂点があります。

有限の最短路は、確定した距離について $d[u]+w=d[v]$ を満たす辺だけを使って始点から探索し、各頂点を最初に訪ねたときの親を記録して復元します。

## 練習問題

[AtCoder ABC061 D — Score Attack](https://atcoder.jp/contests/abc061/tasks/abc061_d)。得点の符号を反転して最短距離に帰着します。終点の状態が `negative_infinity` なら、元の得点はいくらでも大きくできます。
