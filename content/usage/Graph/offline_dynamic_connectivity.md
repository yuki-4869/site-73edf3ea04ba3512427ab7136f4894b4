# 動的連結性（オフライン）

[説明書の目次](../index.md) · [コード](../../../Graph/offline_dynamic_connectivity.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/182e499813c3a16d83bdb4d03a7e1c7e6de25523/Graph/offline_dynamic_connectivity.cpp)

時刻ごとに追加・削除される無向辺について、連結判定をオフラインでまとめて処理します。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

T=時刻数、I=辺が有効な区間数、C=連結判定クエリ数。追加時刻を含み、削除時刻を含まない [add,erase) に辺が存在します。

**共通の前提**

- N>=0、T>=1。0<=t<T、0<=u,v<N。同じ無向辺は存在中に再追加しないでください。eraseには存在する辺を指定します。solveは登録後に1回呼びます。

## 型・テンプレート引数

```cpp
struct OfflineDynamicConnectivity;
```

## この実装の注意点

元コメントのaddのO(1)表記とは異なり、辺の有効時刻はstd::mapで管理されています。時刻順にadd/eraseを登録してください。 内部変数はparent_とし、基本テンプレートのp(s)マクロに衝突しないようにしています。

## コンストラクタ

```cpp
OfflineDynamicConnectivity(ll n,ll T);
```

`n` 頂点、時刻 `[0,T)` の空グラフを作ります。`n >= 0`、`T >= 1` が必要です。各時刻の追加・削除・連結判定を登録してから `solve()` を呼びます。

**計算量**

- 時間・領域 $O(T)$。頂点用の Union-Find は `solve()` で構築します。

## OfflineDynamicConnectivity::add

```cpp
void add(ll t,ll u,ll v);
```

時刻tから無向辺u-vを有効にします。返り値なし。

**計算量**

- O(log E)（mapへの登録）。

## OfflineDynamicConnectivity::erase

```cpp
void erase(ll t,ll u,ll v);
```

時刻tから辺u-vを無効にし、その有効区間を登録します。

**計算量**

- O(log E+log T)。

## OfflineDynamicConnectivity::query

```cpp
ll query(ll t,ll u,ll v);
```

時刻tの連結判定を登録し、答え配列内のIDを返します。

**計算量**

- ならしO(1)。

## OfflineDynamicConnectivity::solve

```cpp
vector<ll> solve();
```

全クエリの答えを登録ID順の `vector<ll>` で返します。連結なら1、非連結なら0です。クエリが少ない場合は、照会時刻を含む時間セグメント木のノードだけを走査します。

**計算量**

- $O(N+T+I\log(T+1)\log(N+1)+C\log(N+1))$。照会が少ない場合は時刻の一覧を作り、最大 $O(C)$ の領域を追加で確保します。

## 登録情報と巻き戻し用の型

`n` は頂点数、`T` は時刻数、`qcnt` は連結判定の登録数です。`Query{u,v,id}` と `qs[t]` に時刻ごとの照会を保持します。`open` はまだ削除されていない辺と追加時刻、`seg` は各辺の有効期間を分けて持つ時間セグメント木です。`norm(u,v)` は端点を昇順に並べた辺キーを返し、`addseg` と `dfs` はそれぞれ辺の配置とセグメント木の走査に使います。

必要なら `OfflineDynamicConnectivity::RUF uf(n);` で、内部と同じ巻き戻し付き Union-Find を単独で利用できます。

| 操作 | 返り値・制約 | 計算量 |
| --- | --- | --- |
| `uf.root(x)` / `uf.same(u,v)` | 代表元 / 同じ成分か。添字は `[0,n)` | $O(\log(N+2))$ |
| `uf.unite(u,v)` | 成分を結合。異なる成分のときだけ履歴を積む | $O(\log(N+2))$ |
| `uf.snapshot()` | 現在の併合履歴数 | $O(1)$ |
| `uf.rollback(s)` | 同じ履歴上で取得した `s` まで戻す | 取り消した併合数に比例 |

`parent_` と `sz` は親・成分サイズの内部表、`hist` は成功した併合の履歴です。

## 隣接リスト入力

`OfflineDynamicConnectivity dc(g,T)` で `graph` / `Graph` の辺を時刻0に登録できます。以降の `erase`、`query`、`solve` は同じです。
辺を両方向に登録する無向グラフです。この版の有効辺には重複を作りません。自己ループ1本は同じ行に2項目で記し、`Graph` の重みは使いません。
構築は $O(N+T+M\log(M+2)+1)$ 時間です。$T=0$ の場合、処理する時刻はありません。

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
OfflineDynamicConnectivity dc(3,3);
dc.add(0,0,1); dc.add(1,1,2);
auto a=dc.query(1,0,2);
dc.erase(2,1,2); auto b=dc.query(2,0,2);
auto ans=dc.solve(); assert(ans[a]==1 && ans[b]==0);

{
    graph input={{1},{0,2},{1}};
    OfflineDynamicConnectivity offline(input,3);
    auto before=offline.query(0,0,2);
    offline.erase(1,1,2);
    auto after=offline.query(2,0,2);
    const auto answers=offline.solve();
    assert(answers[before] && !answers[after]);
}
```

## メモリ

O(N+T+I log T+C)。

## 使用例の確認状況

GCC 13.3.0、`-std=c++23` とACLで、掲載例のコンパイル・実行および `assert` の成功を確認しました。

検証の際の準備:

- 基本テンプレートのp(s)マクロを残したまま配置

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
