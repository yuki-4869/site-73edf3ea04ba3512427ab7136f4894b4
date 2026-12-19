# 重心分解

[説明書の目次](../index.md) · [コード](../../../Tree/centroid_decomposition.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/f4a98d99d416ec37db1d81de6b46852e9418585d/Tree/centroid_decomposition.cpp)

木の各成分から重心を取り除き、次の成分で選ぶ重心をその子にします。重心木には元の頂点が 1 回ずつ現れます。**頂点重みは分割の基準、辺重みは距離の基準**です。独立に指定できます。

| 求めるもの | 呼び出し方 |
| --- | --- |
| 元の木での 2 頂点間の距離 | `cd.dist(u,v)` |
| 重心木での最深共通祖先 | `cd.lca(u,v)` |
| 重心 `c` の担当頂点を列挙 | `for(ll v:cd.vertices(c))` |
| `c` を除いたときの各成分 | `for(ll b:cd.children(c))` で回し、`cd.vertices(b)` を参照 |
| 頂点 `v` が属する成分の ID | `cd.branch(c,v)` |
| 祖先重心と距離、成分 ID をまとめて走査 | `cd.for_each_ancestor(v,f)` |

重心を 1 回求めたいときは [木の重心](tree_centroid.md) を使えます。[基本テンプレート](../common.md) に追加のヘッダーは不要です。

## 型・前提

- `graph` は `vector<vl>`、`Graph` は `vector<vector<pll>>` です。`Graph` の各要素は `{隣接頂点, 辺重み}` です。
- 入力は頂点番号が $0,\ldots,N-1$ の連結な無向木です。各辺を両方向に 1 回ずつ登録します。空の木と 1 頂点にも対応し、`N <= INT_MAX` とします。
- 頂点重み `w` は空なら全点 1、指定するなら非負の `ll` を $N$ 個与えます。総和 $W$ は `ll` に収めてください。成分の重みが 0 になったら頂点数で分割します。
- `build_weighted` では同じ辺の両向きに同じ重みを登録します。負辺も使えます。距離は一意な単純パスの辺重みの和です。祖先までの各距離と問い合わせの答えは `ll` に収めてください。
- 重心が複数ある場合の選び方と子の順序は未規定です。木の形や重みを変更したときは再構築します。不正な木、範囲外の頂点、不正な重み、検出したオーバーフローではメッセージを出さず停止します。

## 構築方法

```cpp
CentroidDecomposition cd;         // 空
CentroidDecomposition a(g);       // 頂点数で分割、距離は辺数
CentroidDecomposition b(g,w);     // 頂点重みで分割、距離は辺数
cd.build_weighted(wg);            // 頂点数で分割、距離は辺重みの和
cd.build_weighted(wg,w);          // 頂点重みで分割、距離は辺重みの和
```

`g` には `graph` と `Graph` のどちらも渡せます。**従来どおり、コンストラクタと通常の `build` は `Graph` を渡しても辺数を返します。** 辺重みを使うときは `build_weighted` に `Graph` を渡します。

$H$ を自分自身を含む祖先列の最大長とします（空なら 1）。空の既定構築は $O(1)$、分解の時間・領域は $O(1+NH)$ です。

- 頂点数で分割する場合は $H=O(\log(N+2))$ です。
- 頂点重みで分割する場合は、正の総重みが各段階で半分以下になります。重みが 0 の成分では頂点数が半分以下になるので $H=O(\log(W+2)+\log(N+2))$ です。

## build

```cpp
void cd.build(g);
void cd.build(g,w);
void cd.build_weighted(wg);
void cd.build_weighted(wg,w);
```

再構築には新しい木の構築に加え、旧データの破棄が必要です。入力は変更せず、構築後に保持しません。返された参照や `span` は再構築・代入・移動・破棄の後に使えません。別途保持している集計も作り直します。

## size

`cd.size()` は頂点数を `ll`、`cd.empty()` は空かどうかを `bool` で返します。ともに $O(1)$ です。

## parent

`cd.parent(v)` は重心木の親、`cd.root()` は重心木の根を `ll` で返します。根の親と空の木の根は `-1` です。ともに $O(1)$ です。

## depth

`cd.depth(v)` は重心木上の深さを `ll` で返します。根は 0、計算量は $O(1)$ です。

## ancestors

```cpp
const vector<pll>& cd.ancestors(ll v) const;
ll cd.ancestor_dist(ll c,ll v) const;
void cd.for_each_ancestor(ll v,F&& f) const;
```

`ancestors(v)` は根から順に `{重心 c, 元の木での距離 dist(c,v)}` を並べた配列です。長さは `depth(v)+1`、末尾は `{v,0}` です。参照の取得は $O(1)$、全走査やコピーは $O(H)$ です。

`ancestor_dist(c,v)` は `c` が `v` の祖先（自身を含む）のときに限り、元の木での距離を $O(1)$ で返します。

`for_each_ancestor(v,f)` は同じ順序で `f(c,距離,branch(c,v))` を各祖先につき 1 回呼びます。コールバックが定数時間なら全体で $O(H)$ です。

## 担当頂点と所属成分

`c` を重心として選んだ時点の連結成分を「担当頂点」と呼びます。これは重心木で `c` を根とした部分木の頂点集合です。以下の取得はすべて $O(1)$ です。列挙には要素数に比例する時間がかかります。

| 関数 | 返り値 | 内容 |
| --- | --- | --- |
| `cd.order()` | `const vl&` | 重心木の先行順。親が子より先に現れる |
| `cd.range(c)` | `pll` | `order()` での担当区間 `[l,r)`。先頭は `c` |
| `cd.vertices(c)` | `span<const ll>` | `order()` の担当区間をコピーせずに参照 |
| `cd.component_size(c)` | `ll` | 担当頂点数 |
| `cd.component_weight(c)` | `ll` | 担当頂点の重みの総和。重み省略時は頂点数 |
| `cd.children(c)` | `span<const ll>` | 重心木での子一覧 |
| `cd.is_ancestor(c,v)` | `bool` | `v` が担当頂点に含まれるか。自身も含む |
| `cd.branch(c,v)` | `ll` | `v` を含む子の頂点番号。`v==c` または担当外なら `-1` |

例えばパス $0-1-2-3-4-5-6$ を頂点数で分解すると、根は 3、子は 1 と 5 です。`branch(3,0)` と `branch(3,2)` はともに 1 になります。`vertices(1)` を回せば、その成分の頂点 0, 1, 2 を列挙できます。

## lca と dist

```cpp
ll cd.lca(ll u,ll v) const;
ll cd.dist(ll u,ll v) const;
```

`lca` は重心木の最深共通祖先 $c$ を返します。祖先列の共通部分の末尾を二分探索するので $O(\log(H+1))$ です。

$c$ は元の木の $u$ から $v$ への単純パス上にあります。片方が $c$ 自身でなければ、$c$ を取り除いたときに初めて両者が別の成分に分かれるためです。`dist` は保存した 2 つの距離の和 $d(u,c)+d(v,c)$ を同じ計算量で返します。追加の LCA ライブラリは不要です。

## 使用例

```cpp
graph g={{1},{0,2},{1,3},{2,4},{3,5},{4,6},{5}};
CentroidDecomposition cd(g);
assert(cd.root()==3 && cd.lca(0,2)==1 && cd.dist(0,6)==6);
assert(cd.branch(3,0)==1 && cd.branch(3,4)==5);
assert(cd.component_size(1)==3 && cd.ancestor_dist(3,0)==3);
for(ll u:cd.children(3))assert(cd.parent(u)==3);
for(ll v:cd.vertices(1))assert(0<=v && v<=2);
auto [l,r]=cd.range(1);
assert(cd.order()[l]==1 && r-l==3);
cd.for_each_ancestor(0,[&](ll c,ll d,ll b){
    assert(d==cd.dist(c,0) && b==cd.branch(c,0));
});
Graph wg={{{1,7}},{{0,7},{2,4}},{{1,4}}};
cd.build(wg);
assert(cd.dist(0,2)==2);
cd.build_weighted(wg);
assert(cd.dist(0,2)==11);
cd.build_weighted(wg,vl{8,1,1});
assert(cd.root()==0 && cd.component_weight(0)==10 && cd.dist(0,2)==11);
```

## 応用 1　最も近い有効頂点

各重心について、有効にした担当頂点までの距離の最小値を保持します。追加・問い合わせはそれぞれ $O(H)$ です。以下は辺数距離の例です。非負の辺重みでも使えますが、負辺があると迂回した候補が真の距離を下回り得ます。削除には別途、重心ごとの多重集合などが必要です。

```cpp
graph g={{1},{0,2,3},{1},{1,4},{3}};
CentroidDecomposition cd(g);
vl best(cd.size(),inf);
auto mark=[&](ll v){
    for(auto [c,d]:cd.ancestors(v))best[c]=min(best[c],d);
};
auto nearest=[&](ll v){
    ll ans=inf;
    for(auto [c,d]:cd.ancestors(v))if(best[c]!=inf)ans=min(ans,best[c]+d);
    return ans==inf?-1:ans;
};
assert(nearest(2)==-1);
mark(0);
mark(4);
assert(nearest(2)==2 && nearest(3)==1);
```

## 応用 2　有効頂点までの距離の総和

頂点 $v$ から見て、重心 $c$ の担当頂点のうち $v$ と同じ成分にいる頂点の寄与を引きます。すると各有効頂点 $u$ が、$c$ が $u,v$ の最深共通祖先となる段階でちょうど 1 回だけ加算されます。

`subsum[b]` に足すのは**親の重心からの距離**です。成分 ID の `b` は重心木で一意の親を持つので、長さ $N$ の配列で管理できます。追加・削除・問い合わせは各 $O(H)$ です。追加に `+1`、追加済みの頂点の削除に `-1` を渡し、中間演算が `ll` に収まる範囲で使います。

```cpp
graph g={{1},{0,2},{1,3},{2,4},{3,5},{4,6},{5}};
CentroidDecomposition cd(g);
vl cnt(cd.size()),sum(cd.size()),subcnt(cd.size()),subsum(cd.size());
auto add_vertex=[&](ll v,ll delta){
    cd.for_each_ancestor(v,[&](ll c,ll d,ll b){
        cnt[c]+=delta;
        sum[c]+=delta*d;
        if(b!=-1){
            subcnt[b]+=delta;
            subsum[b]+=delta*d;
        }
    });
};
auto distance_sum=[&](ll v){
    ll ans=0;
    cd.for_each_ancestor(v,[&](ll c,ll d,ll b){
        ans+=sum[c]+cnt[c]*d;
        if(b!=-1)ans-=subsum[b]+subcnt[b]*d;
    });
    return ans;
};
add_vertex(0,1);
add_vertex(2,1);
add_vertex(6,1);
assert(distance_sum(1)==7);    // 1+1+5
add_vertex(2,-1);
assert(distance_sum(1)==6);    // 1+5
```

## アルゴリズム

最初に元の木を反復 DFS で先行順に並べます。各成分を連続区間として扱い、逆順に部分木サイズまたは重みを集計します。全体の半分を超える部分木のうち最も深い頂点が重心になります。

重心を根とする元の部分木を区間の先頭へ移すと、各子側と親側の成分がそれぞれ連続します。親側は元の先行順を保ちます。この操作を繰り返して重心木の先行順を得ます。

距離は重心から元の親をたどって成分の根まで埋め、その後に先行順で残りの頂点へ伝えます。深さごとの作業配列を再利用し、各頂点の祖先列は長さが確定した時点で一度だけ確保します。

## 確認結果

専用テスト `tests/centroid_decomposition_test.cpp` では、小規模な全ラベル付き木、ランダム木、辺重み・頂点重みの併用、重み 0 の成分、負辺、再構築、20 万頂点のパスと星を検証します。重心の除去後に成分を直接たどり、所属成分と担当区間、単純パスの距離を照合します。

## 参考

- [Hong Kong Olympiad in Informatics — Graph (V)](https://assets.hkoi.org/training2024/g-v.pdf)：重心分解の性質と構築を扱う講義資料です。
