# 長方形加算・点取得

座標平面で長方形に重みを加え、点に集まった重みの和を求めます。問い合せる点だけを最初に登録します。登録後の `add` と `get` は任意の順に呼べます。`T` は ACL の Fenwick 木が使える整数型または `modint` などを指定し、整数の途中計算と符号反転は型に収めます。`codecf` では `<atcoder/fenwicktree>` を追加します。

## API

### コンストラクタ

```cpp
explicit RectangleAddPointGet(vector<pll> query_points);
```

`query_points` に照会点 `{x,y}` を列挙します。重複可で、長方形の位置は後から指定できます。

**制約**

- 登録点数は `INT_MAX` 以下。

先に点を $x$ で圧縮し、$y$ の昇順に点を処理します。各Fenwick木の座標列に昇順・重複なしで追加できるため、座標列を木ごとにソートする処理が省けます。

**計算量**　登録点数 $P$ として時間・領域 $O(P\log(P+2))$。

### add

```cpp
void add(ll left,ll bottom,ll right,ll top,T weight);
```

半開長方形 `[left,right) × [bottom,top)` に `weight` を加えます。幅または高さが0なら寄与はありません。

**制約**

- `left <= right`、`bottom <= top`

**計算量**　$O(\log^2(P+2))$

### get

```cpp
T get(ll x,ll y);
```

点 `(x,y)` を含む、これまでに追加した長方形の重みの合計を返します。点が左辺・下辺上なら含み、右辺・上辺上なら含みません。

**制約**

- 構築時に登録した点を指定。

**計算量**　$O(\log^2(P+2))$

構築時に、登録点ごとに各Fenwick木で使う接頭辞の長さも保存します。`get` では各木の中で同じ座標を二分探索せず、保存した長さを使います。保存領域は全体で $O(P\log(P+2))$ です。

## 使用例

```cpp
RectangleAddPointGet<ll> data({{1,1},{2,2},{3,0}});
data.add(0,0,3,3,5);
if(data.get(1,1)!=5)std::abort();
data.add(1,1,2,2,-2);
if(data.get(1,1)!=3||data.get(2,2)!=5||data.get(3,0)!=0)std::abort();
```

Library Checker の対応問題  [rectangle_add_point_get](https://judge.yosupo.jp/problem/rectangle_add_point_get)
