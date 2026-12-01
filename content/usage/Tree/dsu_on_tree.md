# DSU on Tree

[説明書の目次](../index.md) · [コード](../../../Tree/dsu_on_tree.cpp)

部分木の頂点を追加・削除するコールバックで、全頂点の部分木クエリをまとめて処理します。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

add(v)=頂点を追加、del(v)=頂点を削除、answer(v)=部分木全体が入った状態で答えを保存。

**共通の前提**

- 頂点0始まり、N>=1。gは各辺を両方向に登録した無向木で、`graph` または `Graph`。辺重みは使いません。構築時とrun時に同じrootを指定。add/delは対になる操作で、run前の管理状態は空にします。

## 型・テンプレート引数

```cpp
struct DSUonTree;
```

## この実装の注意点

再帰DFSを使います。長いパス状の木では実行環境のスタック上限に注意してください。

## コンストラクタ

```cpp
DSUonTree(graph g,ll root=0);
DSUonTree(const Graph& g,ll root=0);
```

無向木 `g` を `root` で根付け、Euler 順・部分木サイズ・heavy child を前計算します。

**計算量**

- $O(N)$。`graph` は値渡しです。元のリストが不要なら `DSUonTree(std::move(g),root)` で渡せます。`Graph` は隣接頂点を取り出して内部に保持します。

## DSUonTree::run

```cpp
template<class Add, class Del, class Ans>
void run(Add add, Del del, Ans answer, ll root = 0);
```

| コールバック | 呼ばれるとき |
| --- | --- |
| `add(v)` | 頂点 `v` を集計に入れる |
| `del(v)` | 頂点 `v` を集計から外す |
| `answer(v)` | 集計に `v` の部分木全体が入った時点。ここで答えを保存する |

**制約**　構築時と同じ根を指定し、開始前の集計を空にします。`add` と `del` は互いに逆の処理です。終了時には木全体が集計に残るため、再実行する場合は先に空に戻します。コールバックは値渡しです。出力や集計を共有する場合は外部変数を参照キャプチャできます。

**計算量**　`add` と `del` の呼び出しは合計 $O(N\log N)$ 回、`answer` は各頂点で1回です。

## 取得できる情報

| 名前 | 内容 |
| --- | --- |
| `tin[v],tout[v]` | 部分木のEuler半開区間 |
| `euler[i]` | Euler順の頂点 |
| `heavy[v]` | 最も大きい子部分木の根 |
| `sz[v]` | 部分木頂点数 |

### 探索時の表

`g,n` は入力の木と頂点数、`timer` は Euler 順で登録した頂点数です。`dfs1(v,p)` が構築中に重い子と区間を計算し、`dfs2(v,p,keep,add,del,answer)` が `run` の処理を再帰で進めます。`keep` はサブツリーの状態を親へ残す指定です。通常はコンストラクタと `run` で初期化・実行します。

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
Graph g={{{1,8},{2,4}},{{0,8}},{{0,4}}};
DSUonTree d(g,1);
ll cnt=0; vl ans(3);
d.run([&](ll v){cnt++;},[&](ll v){cnt--;},[&](ll v){ans[v]=cnt;},1);
assert((ans==vl{2,3,1}));
```

## メモリ

O(N)。

## 使用例の確認状況

C++23とACLで、`graph` 版と `Graph` 版のコンパイル・実行を確認しました。

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
