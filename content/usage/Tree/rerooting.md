# 全方位木DP

[説明書の目次](../index.md) · [コード](../../../Tree/rerooting.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/3aea479b07d8c63bcf2d531bc104f7768bd114f2/Tree/rerooting.cpp)

各頂点を根とした木DPの答えを、1回の全方位DPで計算します。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

DP=方向ごとの情報、E=辺情報、merge(DP,DP)=結合、lift(DP,E,from,to)=辺を渡す変換、add_vertex(DP,v)=頂点自身を加える操作。

**共通の前提**

- N>=1、無向木。mergeは結合則を満たしidentityは単位元。liftとadd_vertexは型DPを返すこと。

## 型・テンプレート引数

```cpp
template<
    class DP,
    class E,
    class Merge,
    class Lift,
    class AddVertex
>
struct Rerooting;
```

## この実装の注意点

隣接リストの登録順で `merge` を行うため、結合が可換である必要はありません。無向辺の両向きで異なる変換を使う場合は、`lift(dp,data,from,to)` の `from,to` で移動方向を扱います。

## コンストラクタ

```cpp
Rerooting( int n, DP identity, Merge merge, Lift lift, AddVertex add_vertex );
```

`n` 頂点を作り、結合の単位元 `identity`、結合 `merge`、辺を越える変換 `lift`、頂点を含める変換 `add_vertex` を保存します。先に無向木の辺を追加してから `build` を呼びます。

**計算量**

- O(N)。

## Rerooting::add_edge

```cpp
int add_edge(int a, int b, const E& data);
```

端点 `a,b` と辺データ `data` を登録し、0始まりの辺IDを返します。端点は `[0,n)` です。

**計算量**

- ならしO(1)。

## Rerooting::build

```cpp
vector<DP> build(int root = 0);
```

全頂点についてDPを求め、`answer` のコピーを返します。`root` は内部の探索根です。親側と子側の寄与を隣接リストの登録順に結合し、前方・後方の累積に使う配列を頂点間で再利用します。

**計算量**

- O(N×各コールバックの計算時間)。

## make_rerooting

```cpp
auto make_rerooting( int n, DP identity, Merge merge, Lift lift, AddVertex add_vertex );
```

ラムダ等の型からRerootingオブジェクトを構築して返します。DPとEは明示し、それ以外は推論します。

**計算量**

- O(N)。

## 取得できる情報

| 名前 | 内容 |
| --- | --- |
| `answer[v]` | vを根とした答え |
| `subdp[v]` | 最後に指定した `root` で根付けたときの、`v` の部分木側DP |
| `Edge{to,id,data}`, `graph[v]` | 行き先、辺ID、辺データを持つ無向木の隣接リスト |
| `n`, `edge_count` | 頂点数と登録辺の数 |
| `parent[v]`, `parent_edge[v]` | 探索根に対する親・親辺。根ではどちらも `-1` |
| `order` | `build` 時に親が子より先に並ぶ探索順 |

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
auto rr=make_rerooting<ll,int>(3,0LL,
 [](ll a,ll b){return max(a,b);},
 [](ll x,int w,int from,int to){return x+w;},
 [](ll x,int v){return x;});
rr.add_edge(0,1,1); rr.add_edge(1,2,1);
auto a=rr.build(); assert((a==vl{2,1,2}));
```

## メモリ

O(N+DP情報量)。

## 使用例の確認状況

GCC 13.3.0、`-std=c++23` とACLで、掲載例のコンパイル・実行および `assert` の成功を確認しました。

検証の際の準備:

- DP型と辺情報型・演算を引数で指定

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
