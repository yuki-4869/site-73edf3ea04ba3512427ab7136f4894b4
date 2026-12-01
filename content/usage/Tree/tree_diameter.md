# 木の直径・最遠距離

[説明書の目次](../index.md) · [コード](../../../Tree/tree_diameter.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/6a2c2c416c8c9876548fa52bd453746cc24823a1/Tree/tree_diameter.cpp)

木の直径・中心・各頂点からの最遠距離を前計算します。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

TreeDiameterは無重み、WeightedTreeDiameterは重み付き。N=頂点数。

**共通の前提**

- gは非空の連結な無向木。重み付きGraphは隣接リストのpairが{行き先,辺重み}。重みは非負。距離・累積和はllに収めます。

<details>
<summary>API一覧</summary>

- [コンストラクタ](#api-1)
- [TreeDiameter::build](#api-2)
- [TreeDiameter::get_farthest_dist](#api-3)
- [TreeDiameter::get_farthest_vertex](#api-4)
- [TreeDiameter::get_centers](#api-10)
- [TreeDiameter::on_diameter](#api-5)
- [WeightedTreeDiameter::build](#api-6)
- [WeightedTreeDiameter::get_farthest_dist](#api-7)
- [WeightedTreeDiameter::get_farthest_vertex](#api-8)
- [WeightedTreeDiameter::get_centers](#api-11)
- [WeightedTreeDiameter::on_diameter](#api-9)

</details>

## 型・テンプレート引数

```cpp
struct TreeDiameter;
struct WeightedTreeDiameter;
```

<a id="api-1"></a>

## コンストラクタ

```cpp
TreeDiameter();
```

空の状態で構築します。

**計算量**

- O(1)。

```cpp
TreeDiameter(const graph& g);
```

`g` を重みなしの無向木として前計算します。隣接頂点は `g[v]` に格納します。

**計算量**

- O(N)。

```cpp
WeightedTreeDiameter();
```

空の状態で構築します。

**計算量**

- O(1)。

```cpp
WeightedTreeDiameter(const Graph& g);
```

`g` を非負の重みを持つ無向木として前計算します。各隣接要素は `{to,weight}` です。

**計算量**

- O(N)。

<a id="api-2"></a>

## TreeDiameter::build

```cpp
void build(const graph& g);
```

指定された木から全情報を再計算します。

**計算量**

- O(N)。

<a id="api-3"></a>

## TreeDiameter::get_farthest_dist

```cpp
ll get_farthest_dist(ll v) const;
```

vから最も遠い頂点までの距離を返します。

**制約**

- 0<=v<N

**計算量**

- O(1)。

<a id="api-4"></a>

## TreeDiameter::get_farthest_vertex

```cpp
ll get_farthest_vertex(ll v) const;
```

vから最も遠い頂点を1つ返します。

**制約**

- 0<=v<N

**計算量**

- O(1)。

<a id="api-10"></a>

## TreeDiameter::get_centers

```cpp
vl get_centers() const;
```

各頂点から最も遠い頂点までの距離 `ecc[v]` を最小にする頂点を、頂点番号の昇順で返します。この頂点を木の中心と呼び、最小値は `radius` です。

非空の無重み木の中心は1個または2個です。直径の辺数が偶数なら直径経路の中央の1頂点、奇数なら中央の2頂点になります。1頂点の木では `{0}` を返します。

返り値は `centers` のコピーです。返された配列を変更しても、オブジェクト内の情報は変わりません。デフォルト構築後、まだ `build(g)` を呼んでいない場合は空の配列を返します。

**計算量**

- 中心の個数を K として O(K)、追加メモリ O(K)。無重みでは K<=2 なので O(1)。

<a id="api-5"></a>

## TreeDiameter::on_diameter

```cpp
bool on_diameter(ll v) const;
```

vが今回選ばれた直径のpathに含まれるかを返します。

**制約**

- 0<=v<N

**計算量**

- O(1)。

<a id="api-6"></a>

## WeightedTreeDiameter::build

```cpp
void build(const Graph& g);
```

指定された木から全情報を再計算します。

**計算量**

- O(N)。

<a id="api-7"></a>

## WeightedTreeDiameter::get_farthest_dist

```cpp
ll get_farthest_dist(ll v) const;
```

vから最も遠い頂点までの距離を返します。

**制約**

- 0<=v<N

**計算量**

- O(1)。

<a id="api-8"></a>

## WeightedTreeDiameter::get_farthest_vertex

```cpp
ll get_farthest_vertex(ll v) const;
```

vから最も遠い頂点を1つ返します。

**制約**

- 0<=v<N

**計算量**

- O(1)。

<a id="api-11"></a>

## WeightedTreeDiameter::get_centers

```cpp
vl get_centers() const;
```

辺の重みを距離として、`ecc[v]` を最小にする頂点をすべて頂点番号の昇順で返します。頂点を中心としたときの結果であり、辺の途中の位置は返しません。

重み0の辺がある場合、中心が3頂点以上になることもあります。例えば、すべての辺の重みが0なら全頂点を返します。

返り値は `centers` のコピーです。未構築時は空の配列を返し、`build(g)` 後は再構築した木の中心を返します。

**計算量**

- 中心の個数を K として O(K)、追加メモリ O(K)。K<=N。

<a id="api-9"></a>

## WeightedTreeDiameter::on_diameter

```cpp
bool on_diameter(ll v) const;
```

vが今回選ばれた直径のpathに含まれるかを返します。

**制約**

- 0<=v<N

**計算量**

- O(1)。

## 取得できる情報

| 名前 | 内容 |
| --- | --- |
| `diameter` | 直径の長さ |
| `s,t` | 直径の両端 |
| `path` | s→tの頂点列 |
| `dist_s[v],dist_t[v]` | 両端からの距離 |
| `ecc[v]` | vからの最遠距離 |
| `farthest[v]` | 最遠頂点の1つ |
| `radius` | 頂点を中心とする最小の最遠距離 |
| `centers` | その半径を達成する頂点 |
| `diameter_pos[v]` | 今回選んだ直径上の位置、直径外は-1 |

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
graph g={{1},{0,2},{1}}; TreeDiameter t(g);
assert(t.diameter==2 && t.get_farthest_dist(1)==1);
assert(t.get_centers()==vl{1});

graph path={{1},{0,2},{1,3},{2}};
TreeDiameter two(path);
assert((two.get_centers()==vl{1,2}));

Graph weighted(3);
weighted[0].push_back({1,0}); weighted[1].push_back({0,0});
weighted[1].push_back({2,0}); weighted[2].push_back({1,0});
WeightedTreeDiameter w(weighted);
assert((w.get_centers()==vl{0,1,2}));
```

重み付き・重みなしのどちらも走査領域を使い回し、直径の経路を復元する走査でのみ親を保存します。

## メモリ

O(N)。

## 使用例の確認状況

GCC 13.3.0、`-std=c++23` とACLで、掲載例のコンパイル・実行および `assert` の成功を確認しました。

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
