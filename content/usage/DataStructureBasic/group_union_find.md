# 非可換群の重み付きUnion-Find

[C++コード](../../../DataStructureBasic/group_union_find.cpp)

可逆行列や置換など、積の順序が重要なポテンシャルをUnion-Findで管理します。

## 前提条件

頂点は `0..N-1` です。`T` を群の要素型とし、`op(a,b)` が積 $ab$、`identity()` が単位元、`inverse(a)` が逆元を返すように指定します。`T` はコピー・代入・等値比較ができる型です。

頂点 $v$ のポテンシャルを $P_v$ とします。記録する関係は $P_u^{-1}P_v=w$ です。たとえば加法群なら `merge(u,v,w)` は `P[v]-P[u]=w` を表します。Library Checker の $a_u=a_vx$ は `merge(v,u,x)` で登録します。

## API

### コンストラクタ

```cpp
GroupUnionFind<T, op, identity, inverse> uf(int n = 0);
```

$n$ 頂点を互いに独立とし、各代表に単位元を設定します。$n\ge 0$。時間・領域は $O(N)$。

### merge / diff

```cpp
std::optional<int> uf.merge(int u, int v, const T& w);
std::optional<T> uf.diff(int u, int v);
```

`merge` は $P_u^{-1}P_v=w$ を登録します。別成分なら併合し、新しい代表の番号を返します。同じ成分で関係が一致する場合も現在の代表を返します。矛盾するときは `nullopt` で、成分の分割と既存の関係は保たれます。

`diff` は同じ成分なら $P_u^{-1}P_v$、別成分なら `nullopt` を返します。逆向きの関係は逆元になり、非可換群では積の順序にも意味があります。

**制約**　両頂点が有効範囲内。**計算量**　各操作は償却 $O(\alpha(N))$。

### 頂点と成分の照会

| 呼び出し | 返り値 |
| --- | --- |
| `uf.leader(v)` | `int`。含まれる成分の現在の代表 |
| `uf.same(u,v)` | `bool`。同じ成分なら真 |
| `uf.size(v)` | `int`。含まれる成分の頂点数 |
| `uf.weight(v)` | `T`。現在の代表を $r$ とした $P_r^{-1}P_v$ |
| `uf.groups()` | `vector<vector<int>>`。代表の番号順に並べた成分。各成分内は頂点番号順 |

`groups()` の時間・返り値領域はそれぞれ $O(N\alpha(N))$、$O(N)$。他の照会は償却 $O(\alpha(N))$。`weight` の値は併合による代表の変更で変わり得ます。

## 計算方法

親から子への相対値を記録し、経路圧縮時にも根までの積を順に合成します。サイズによって併合の向きを反転する場合は相対値の逆元を使います。$\alpha$ は逆アッカーマン関数です。群演算・比較は定数時間として計算しています。

経路圧縮済みの頂点では群の積を省きます。`groups()` は代表ごとに頂点数を取得し、必要な出力領域を先に確保します。

異なる成分を併合するとき、引数の頂点がその成分の代表であれば相対値は単位元です。その側の積や逆元を省きます。どちらの頂点も代表なら、向きを決める前の相対値はそのまま `w` です。

## nullopt の扱い

`merge` が空なら制約が矛盾しています。成功時は代表番号が `0` でも `if (root)` に入ります。`diff` が空なら2頂点はまだ別成分です。加法群で差が `0` の場合と区別できます。

```cpp
auto add = [](ll a,ll b){ return a+b; };
auto zero = [](){ return 0LL; };
auto neg = [](ll a){ return -a; };
GroupUnionFind<ll,add,zero,neg> uf(3);
auto root = uf.merge(0,1,0);
if (root) cout << *root << '\n';
auto d = uf.diff(0,1);
assert(d && *d == 0);
assert(!uf.diff(0,2));              // 別成分
assert(!uf.merge(0,1,5));           // 差が 0 と確定済み
```

<!-- optional-reference -->

## 使用例

```cpp
using Perm=array<int,3>;
auto op=[](const Perm& a,const Perm& b){return Perm{a[b[0]],a[b[1]],a[b[2]]};};
auto id=[](){return Perm{0,1,2};};
auto inv=[](const Perm& a){
    Perm r{};
    for(int i=0;i<3;++i)r[a[i]]=i;
    return r;
};
GroupUnionFind<Perm,op,id,inv> uf(3);
Perm a={1,0,2},b={0,2,1};
assert(uf.merge(0,1,a)&&uf.merge(1,2,b));
assert(uf.diff(0,2)==op(a,b));
assert(uf.diff(0,2)!=op(b,a));
assert(!uf.merge(0,2,op(b,a)));
```

## 関連問題

- [Library Checker — Unionfind with Potential (Non-Commutative Group)](https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group)
