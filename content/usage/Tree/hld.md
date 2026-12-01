# Heavy-Light Decomposition

[説明書の目次](../index.md) · [コード](../../../Tree/hld.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/6a2c2c416c8c9876548fa52bd453746cc24823a1/Tree/hld.cpp)

木のパスをO(log N)個の連続区間に分け、セグメント木などと組み合わせます。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

in[v]はEuler順、out[v]は部分木区間の右端。edge=trueは辺を集約するモード。

**共通の前提**

- 頂点番号は $[0,N)$ です。分解の対象は $N\ge 1$ の連結な無向木です。辺の値を集計する場合は、深い側の頂点の `in` 位置に置きます。

<details>
<summary>API一覧</summary>

- [コンストラクタ](#api-1)
- [HLD::add_edge](#api-2)
- [HLD::build](#api-3)
- [HLD::lca](#api-4)
- [HLD::dist_edges](#api-5)
- [HLD::kth_ancestor](#api-6)
- [HLD::jump](#api-7)
- [HLD::is_ancestor](#api-8)
- [HLD::subtree](#api-9)
- [HLD::path](#api-10)
- [HLD::path_ordered](#api-11)

</details>

## 型・テンプレート引数

```cpp
struct HLD;
```

## この実装の注意点

非可換演算ではpath_orderedを使用し、反転方向の集約値も用意してください。

<a id="api-1"></a>

## コンストラクタ

```cpp
HLD();
```

空の状態で構築します。

**計算量**

- O(1)。

```cpp
explicit HLD(int n);
```

`[0,n)` に `n` 頂点を作ります。`add_edge` で木を作り、`build` で根を指定します。

**計算量**

- O(N)。

```cpp
template<class Edge>
explicit HLD(const vector<vector<Edge>>& g, int root = 0);
```

基本テンプレートの `graph` または `Graph` を渡すと、隣接リストを取り込んで `root` を根とするHL分解まで行います。構築直後から `lca` や `path` を使えます。

- `graph` の要素は隣接頂点番号です。`Graph` の要素は `{行き先, 重み}` です。分解には行き先を使い、`dist_edges` はパスの辺数を返します。
- 各無向辺を双方の隣接リストに1回ずつ入れます。`0 <= root < g.size()` とし、頂点数・頂点番号は `int` に収まる必要があります。

**計算量**

- 時間・領域ともに $O(N)$。

<a id="api-2"></a>

## HLD::add_edge

```cpp
void add_edge(int a, int b);
```

無向辺 `a-b` を双方の隣接リストに追加します。辺を追加して木を作った後に `build` を呼びます。

**制約**

- 0<=a,b<N

**計算量**

- ならしO(1)。

<a id="api-3"></a>

## HLD::build

```cpp
void build(int root = 0);
```

`root` を根としてHL分解します。構築済みの木を別の根で分解し直す場合にも使えます。

**計算量**

- O(N)。

<a id="api-4"></a>

## HLD::lca

```cpp
int lca(int a, int b) const;
```

a,b の最小共通祖先

**計算量**

- O(log N)。

<a id="api-5"></a>

## HLD::dist_edges

```cpp
int dist_edges(int a, int b) const;
```

a-b 間の辺数

**計算量**

- O(log N)。

<a id="api-6"></a>

## HLD::kth_ancestor

```cpp
int kth_ancestor(int v, int k) const;
```

v から k 個上の祖先、存在しなければ -1

**計算量**

- O(log N)。

<a id="api-7"></a>

## HLD::jump

```cpp
int jump(int a, int b, int k) const;
```

a→b のパスを k 辺進んだ頂点、存在しなければ -1

**計算量**

- O(log N)。

<a id="api-8"></a>

## HLD::is_ancestor

```cpp
bool is_ancestor(int a, int b) const;
```

aがbの祖先か（自分自身を含む）を返します。

**計算量**

- O(1)。

<a id="api-9"></a>

## HLD::subtree

```cpp
pair<int, int> subtree(int v, bool edge = false) const;
```

vの部分木に対応する[l,r)を返します。edge=trueならv自身の位置を除き、部分木内部の辺だけを表します。

**計算量**

- O(1)。

<a id="api-10"></a>

## HLD::path

```cpp
std::vector<std::pair<int,int>> path(int a, int b, bool edge = false) const;
```

木上の `a`–`b` パスを、Euler順の半開区間 `[l,r)` の列に分けます。`edge=false` は頂点を集計する指定、`edge=true` は各辺を深い側の頂点の位置で集計する指定です。辺版ではLCAの位置を除くため、`a==b` の辺パスは空配列です。

区間の順序やその中の進行方向を必要とする場合は `path_ordered` を使います。区間数と時間はいずれも $O(\log N)$。

<a id="api-11"></a>

## HLD::path_ordered

```cpp
std::vector<std::tuple<int,int,bool>> path_ordered(int a, int b, bool edge = false) const;
```

`a` から `b` の順に区間 `{l,r,reversed}` を返します。`reversed=false` は `l` から `r-1`、`true` は `r-1` から `l` の順です。非可換な集約では `reversed` に応じて区間内の積の方向も変えます。

`edge` の意味は `path` と同じです。区間数と時間はいずれも $O(\log N)$。

## 取得できる情報

| 名前 | 内容 |
| --- | --- |
| `n` | 頂点数 |
| `in[v],out[v]` | 部分木の半開区間 |
| `rev[i]` | Euler位置から頂点への逆写像 |
| `parent[v]` | 親（根は-1） |
| `depth[v]` | 根からの辺数 |
| `size[v]` | 部分木頂点数 |
| `head[v]` | heavy pathの先頭 |
| `heavy[v]` | heavy child。葉なら `-1` |

### 隣接リスト

`HLD::graph[v]` の各要素は `int` の隣接頂点番号です。

`path` は求めた区間を固定長の一時配列に集め、返り値用の領域を一度だけ確保します。

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
graph g = {{1}, {0, 2, 3}, {1}, {1}};
Graph G = {{{1, 5}}, {{0, 5}, {2, 8}, {3, 13}}, {{1, 8}}, {{1, 13}}};
HLD h(g), hw(G, 1);
assert(h.lca(2,3)==1 && h.dist_edges(2,3)==2);
assert(hw.parent[1]==-1 && hw.lca(2,3)==1 && hw.dist_edges(2,3)==2);
int len=0; for(auto [l,r]:h.path(2,3)) len+=r-l;
assert(len==3);
auto [l,r]=h.subtree(1); assert(r-l==3);
```

[Trie](../String/trie_lowercase.md) から作った木は `HLD h(trie.to_graph());` または `HLD h(trie.to_weighted_graph());` で渡せます。

## メモリ

O(N)。

## 使用例の確認状況

`code`・`codet`・`codecf` との組み合わせと掲載例をC++23でコンパイル・実行しました。

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
