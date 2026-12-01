# 双対セグメント木

半開区間に写像をかけ、必要な点の値だけ取得するときに使います。`DualSegTree<S,F,mapping,composition,id>` の `S` は各点の値、`F` は写像です。`mapping(f,x)` は $f(x)$ を返し、`composition(f,g)` は **先に `g`、後に `f`** を適用する写像を返します。`id()` は恒等写像で、合成は結合的、`mapping(composition(f,g),x)==mapping(f,mapping(g,x))` を満たします。

## API

### コンストラクタ

```cpp
explicit DualSegTree(const vector<S>& a);
```

`a` の値を初期値とし、全点の写像を恒等写像に初期化します。空配列も渡せます。

**制約**

- `a.size() <= (1 << 29)`

**計算量**　時間・領域 $O(N+1)$

### set

```cpp
void set(int k,S x);
```

位置 `k` を `x` に上書きします。その点に対する過去の更新を加味した値が `x` に置き換わります。

**制約**

- `0 <= k < N`

**計算量**　$O(\log(N+2))$

### get

```cpp
S get(int k);
```

今までの写像を適用した位置 `k` の値を返します。経路上に保留されたタグを更新順に合成し、値への写像は高々1回です。既存の宣言に合わせて非 `const` です。

**制約**

- `0 <= k < N`

**計算量**　$O(\log(N+2))$

### apply

```cpp
void apply(int k,F f);
void apply(int l,int r,F f);
```

一点版は `k`、区間版は `[l,r)` の各点に `f` を適用します。空区間では値を変更しません。

**制約**

- `0 <= k < N` または `0 <= l <= r <= N`。

**計算量**　両版とも $O(\log(N+2))$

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
