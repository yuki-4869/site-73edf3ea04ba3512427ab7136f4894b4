# 全方位木DP

[説明書の目次](../index.md) · [コード](../../../Tree/rerooting.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/182e499813c3a16d83bdb4d03a7e1c7e6de25523/Tree/rerooting.cpp)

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

子側から親側への `lift` は最初の集計で一度計算して再利用します。`lift` は同じ入力から同じ値を返す変換を指定してください。

## 隣接リスト入力

| 呼び出し | 辺データ |
| --- | --- |
| `make_rerooting<DP,E>(g,identity,merge,lift,add_vertex,edge_value=E(1))` | `graph` の全辺に同じ `edge_value` |
| `make_rerooting<DP,E>(G,identity,merge,lift,add_vertex)` | `Graph` の `{行き先,重み}` の重みを `E` に変換 |

同じ引数で `Rerooting<DP,E,Merge,Lift,AddVertex>` を直接構築することもできます。辺を両方向に登録した連結な無向木を渡し、`Graph` の両方向の重みを一致させます。
隣接リストの各行の順に `merge` するので、順序に依存する集計にも使えます。登録後に `build(root)` を呼びます。登録は $O(N+1)$ 時間・領域です。

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
auto rr=make_rerooting<ll,int>(3,0LL,
 [](ll a,ll b){return max(a,b);},
 [](ll x,int w,int from,int to){return x+w;},
 [](ll x,int v){return x;});
rr.add_edge(0,1,1); rr.add_edge(1,2,1);
auto a=rr.build(); assert((a==vl{2,1,2}));

{
    Graph input={{{1,2}},{{0,2},{2,3}},{{1,3}}};
    auto join=[](ll a,ll b){return std::max(a,b);};
    auto move_over=[](ll a,ll w,int,int){return a+w;};
    auto finish=[](ll a,int){return a;};
    auto rr=make_rerooting<ll,ll>(input,0LL,join,move_over,finish);
    assert((rr.build()==vl{5,3,5}));
}
```

## メモリ

O(N+DP情報量)。

## 使用例の確認状況

GCC 13.3.0、`-std=c++23` とACLで、掲載例のコンパイル・実行および `assert` の成功を確認しました。

検証の際の準備:

- DP型と辺情報型・演算を引数で指定

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
