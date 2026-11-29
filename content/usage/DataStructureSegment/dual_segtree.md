# 双対セグメント木

## API

`DualSegTree<S,F,mapping,composition,id> seg(a);` で `vector<S>` から構築します。`S` は点の値、`F` は写像です。

| 操作 | 返り値と内容 |
| --- | --- |
| `seg.set(k,x)` | `void`。位置 `k` を `x` で上書きし、その点の過去の写像はこれ以降に作用しない |
| `seg.get(k)` | `S`。位置 `k` の値。内部の遅延タグを下ろすため非 `const` |
| `seg.apply(k,f)` | `void`。位置 `k` に `f` を適用 |
| `seg.apply(l,r,f)` | `void`。半開区間 `[l,r)` に `f` を適用。空区間も可 |

添字は0始まり。要素数は $2^{29}$ 以下です。`mapping(f,x)` は $f(x)$、`composition(f,g)` は $f\circ g$（先に `g`）、`id()` は恒等写像を返します。合成は結合則を満たし、`mapping(composition(f,g),x)==mapping(f,mapping(g,x))` になるようにします。

## 計算量

構築と領域は $O(N)$。各操作は $O(\log(N+2))$ です。

## 使用例

```cpp
using F=pair<mint,mint>;
constexpr auto mapping=[](F f,mint x){return f.first*x+f.second;};
constexpr auto composition=[](F f,F g){return F{f.first*g.first,f.first*g.second+f.second};};
constexpr auto id=[](){return F{1,0};};
DualSegTree<mint,F,mapping,composition,id> seg(vector<mint>{1,2,3});
seg.apply(0,2,{2,1});
seg.apply(1,{3,0});
if(seg.get(1)!=15)std::abort();
seg.set(1,4);
if(seg.get(1)!=4)std::abort();
```

Library Checker の対応問題  [range_affine_point_get](https://judge.yosupo.jp/problem/range_affine_point_get)
