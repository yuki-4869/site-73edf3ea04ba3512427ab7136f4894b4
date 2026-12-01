# 非可換群の重み付きUnion-Find

[C++コード](../../../DataStructureBasic/group_union_find.cpp)

可逆行列や置換など、積の順序が重要なポテンシャルをUnion-Findで管理します。

## 前提条件

頂点は0始まりです。`op(a,b)` は群の積 $ab$、`identity()` は単位元、`inverse(a)` は逆元を返します。`T` はコピーと等値比較が可能な型です。

`merge(u,v,w)` が課す条件は $P_u^{-1}P_v=w$ です。Library Checker の $a_u=a_vx$ を登録する場合は `merge(v,u,x)` と呼びます。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `GroupUnionFind<T,op,identity,inverse> uf(N=0)` | 単独成分 $N$ 個で初期化 | $O(N+1)$ |
| `uf.leader(v)` | `int`。成分の代表頂点 | 償却 $O(\alpha(N))$ |
| `uf.same(u,v)` | `bool`。同じ成分か | 償却 $O(\alpha(N))$ |
| `uf.size(v)` | `int`。成分サイズ | 償却 $O(\alpha(N))$ |
| `uf.weight(v)` | `T`。現在の代表を $r$ とした $P_r^{-1}P_v$ | 償却 $O(\alpha(N))$ |
| `uf.diff(u,v)` | `optional<T>`。$P_u^{-1}P_v$。未確定なら `nullopt` | 償却 $O(\alpha(N))$ |
| `uf.merge(u,v,w)` | `optional<int>`。条件を登録し、更新後の代表を返す。矛盾時は `nullopt` | 償却 $O(\alpha(N))$ |
| `uf.groups()` | `vector<vector<int>>`。成分ごとの頂点集合 | $O(N\alpha(N)+1)$ |

## 計算方法

各辺に「親から子への相対値」を持ち、経路圧縮でも根からの積を向きどおりに合成します。併合の向きを逆にする場合は相対値の逆元を使います。計算量は群演算・比較を $O(1)$ とした値で、領域は $O(N+1)$ です。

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
