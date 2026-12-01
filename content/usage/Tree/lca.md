# LCA

[説明書の目次](../index.md) · [コード](../../../Tree/lca.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/182e499813c3a16d83bdb4d03a7e1c7e6de25523/Tree/lca.cpp)

木の最小共通祖先、パスの距離、k番目の頂点をダブリングで求めます。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

N=頂点数、k=上に進む辺数またはパスを進む辺数。

**共通の前提**

- 木は連結・無向・自己ループなし。頂点0..N-1。辺追加後にbuild(root)。Tは辺重みの加減算を提供し、距離の中間値がTに収まること。

<details>
<summary>API一覧</summary>

- [コンストラクタ](#api-1)
- [LCA::add_edge](#api-2)
- [LCA::build](#api-3)
- [LCA::kth_ancestor](#api-4)
- [LCA::lca](#api-5)
- [LCA::dist_edges](#api-6)
- [LCA::dist](#api-7)
- [LCA::jump](#api-8)
- [LCA::is_ancestor](#api-9)

</details>

## 型・テンプレート引数

```cpp
template<class T = long long>
struct LCA;
```

## この実装の注意点

クエリは `build` で根を指定した後に使います。辺数で数えるAPIと、辺重みを合計するAPIがあります。重み付きの場合は、根からの累積重みと `dist` の途中計算も型 `T` に収めます。

<a id="api-1"></a>

## コンストラクタ

```cpp
LCA();
explicit LCA(int n);
```

既定構築は頂点を持たない状態です。`n` を渡すと `[0,n)` に頂点を作り、倍化表を確保します。辺を手で追加する場合は `add_edge` で木を作り、`build` で根を指定します。隣接リストを直接渡す形式は [隣接リスト入力](#隣接リスト入力) を参照してください。

**計算量**　既定構築は $O(1)$。頂点数指定は時間・領域 $O(N\log N)$。

<a id="api-2"></a>

## LCA::add_edge

```cpp
void add_edge(int a, int b, T w = T{1});
```

頂点 `a` と `b` を辺重み `w` の無向辺で結びます。値を省略すると重み1です。辺の追加後は、もう一度 `build` を行ってから照会します。

**制約**　$0\le a,b<N$。**計算量**　償却 $O(1)$。

<a id="api-3"></a>

## LCA::build

```cpp
void build(int root = 0);
```

`root` を根として、各頂点の深さ・累積重み・祖先表を作り直します。別の根での前計算にも使えます。

**制約**　登録した木で $0\le\mathit{root}<N$、照会対象の頂点が根から到達可能。**計算量**　時間・領域 $O(N\log N)$。

<a id="api-4"></a>

## LCA::kth_ancestor

```cpp
int kth_ancestor(int v, long long k) const;
```

`v` から親辺を `k` 本たどった頂点番号です。`k=0` なら `v`、`k<0` または根を越える長さなら `-1` です。

**制約**　`v` は前計算済みの木の頂点。**計算量**　有効な正の `k` では $O(\operatorname{popcount}(k))$。`k=0` と範囲外の判定は定数時間。

<a id="api-5"></a>

## LCA::lca

```cpp
int lca(int a, int b) const;
```

前計算で指定した根に対し、`a` と `b` の両方の祖先で最も深い頂点を返します。一方がもう一方の祖先ならその頂点です。

**制約**　両頂点が根から到達可能。**計算量**　$O(\log N)$。

<a id="api-6"></a>

## LCA::dist_edges

```cpp
int dist_edges(int a, int b) const;
```

`a` と `b` の木上のパスに含まれる辺の本数を返します。両頂点が根から到達可能であることが必要です。時間 $O(\log N)$。

<a id="api-7"></a>

## LCA::dist

```cpp
T dist(int a, int b) const;
```

`a` と `b` の木上のパスに含まれる辺重みの和を返します。負の重みも和に含めます。両頂点が根から到達可能であることが必要です。時間 $O(\log N)$。

<a id="api-8"></a>

## LCA::jump

```cpp
int jump(int a, int b, long long k) const;
```

`a` から `b` へのパスを `k` 辺進んだ頂点を返します。`k=0` は `a`、`k=dist_edges(a,b)` は `b` です。負の `k` やパス長を超える `k` には `-1` を返します。

**制約**　両頂点が根から到達可能。**計算量**　$O(\log N)$。

<a id="api-9"></a>

## LCA::is_ancestor

```cpp
bool is_ancestor(int a, int b) const;
```

`a` が `b` の祖先なら真です。`a==b` も真です。必要な場合だけ `b` を `a` と同じ深さまで移します。

**制約**　両頂点が根から到達可能。**計算量**　$O(\log N)$。

## 取得できる情報

| 名前 | 内容 |
| --- | --- |
| `n`、`log` | 頂点数、倍化表の段数 |
| `depth[v]` | 根からの辺数 |
| `dist_root[v]` | 根からの辺重みの和 |
| `parent[k][v]` | $2^k$ 辺上の祖先。存在しなければ `-1` |
| `graph[v]` | `pair<int,T>` の `{行き先,辺重み}` の列 |

### 隣接リスト

辺の登録は `add_edge` を使い、根の変更は `build` で行います。

## 隣接リスト入力

```cpp
explicit LCA(const graph& g, int root = 0);
explicit LCA(const Graph& g, int root = 0);
```

辺を登録し、非空なら `root` を根として前計算まで行います。`graph` の各辺は重み1、`Graph` の各項目は `{行き先,重み}` です。

無向木は各辺を両方向に登録します。親から子へ向く有向木も指定できます。その場合も照会するのは、親子関係が表す木上のパスです。空リストでは照会できる頂点がありません。構築時間・領域は $O(N\log N)$。

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
LCA<ll> t(4);
t.add_edge(0,1,2); t.add_edge(1,2,3); t.add_edge(1,3,4); t.build(0);
assert(t.lca(2,3)==1 && t.dist(2,3)==7);
assert(t.jump(2,3,1)==1 && t.kth_ancestor(0,1)==-1);

{
    Graph input={{{1,4}},{{0,4},{2,7}},{{1,7}}};
    LCA from_graph(input,1);
    assert(from_graph.lca(0,2)==1);
    assert(from_graph.dist(0,2)==11);
}
```

## メモリ

O(N log N)。

## 使用例の確認状況

GCC 13.3.0、`-std=c++23` とACLで、掲載例のコンパイル・実行および `assert` の成功を確認しました。

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
