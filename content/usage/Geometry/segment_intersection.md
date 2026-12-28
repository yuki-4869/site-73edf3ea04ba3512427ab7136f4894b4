# 線分の交差判定・交点（整数座標）

[説明書の目次](../index.md) · [実装](../../../Geometry/segment_intersection.cpp)

整数座標の2線分について、共有点の有無を判定します。1点で交わるときは交点の座標を分数で、線分が重なるときは共通部分の両端を返せます。判定から交点の計算まで整数だけを使います。

- 移動経路が壁に触れる場合も通行不可なら、`segments_intersect` を使います。
- 端点での接触や同一直線上の重なりを除き、互いの内部で横切る場合だけ数えるなら、`segment_relation` の返り値が `SegmentRelation::Cross` かを調べます。

## 前提・制約

点は `pll`（`pair<ll,ll>`）の `{x,y}` です。端点 `a,b` の線分 $AB$ と端点 `c,d` の線分 $CD$ は両端を含みます。端点を逆順に渡しても結果は同じです。長さ0の線分は1点として扱います。

全入力座標の絶対値の最大値を $M$ とします。**判定と交点の取得で座標の上限が異なります。** 範囲外の入力ではメッセージを出さずに停止します。

| 操作 | 制約 |
| --- | --- |
| `point_on_segment`、`segment_relation`、`segments_intersect` | $M\le 10^{18}$ |
| `segment_intersection` | $M\le 10^{12}$ |

## 構築方法

[共通設定](../common.md) に従い、基本テンプレートの型定義の後、`main` の外に実装を貼り付けます。`ll`、`LL`（符号付き128ビット整数）、`pll` を使います。追加のヘッダーや前計算は不要です。各関数を直接呼び出せます。

## point_on_segment

```cpp
bool point_on_segment(pll a,pll b,pll q);
```

点 `q` が線分 $AB$ 上にあるとき `true` を返します。端点は含みますが、延長線上にあるだけの点は含みません。`a==b` のときは `q==a` に限り `true` です。

**計算量**　時間・追加領域ともに $O(1)$。

## segment_relation

```cpp
enum class SegmentRelation { Disjoint, Touch, Cross, Overlap };
SegmentRelation segment_relation(pll a,pll b,pll c,pll d);
```

線分 $AB$ と $CD$ の位置関係を `SegmentRelation` として返します。

| 返り値 | 共通部分 |
| --- | --- |
| `Disjoint` | 共有点なし |
| `Touch` | 1点だけ。少なくとも一方の端点である |
| `Cross` | 1点だけ。両方の線分の内部にある |
| `Overlap` | 正の長さを持つ線分 |

一方の端点が他方の途中にあるT字の接触は `Touch` です。同じ線分を2本渡すと、長さが正なら `Overlap`、長さ0なら `Touch` になります。

**計算量**　時間・追加領域ともに $O(1)$。

## segments_intersect

```cpp
bool segments_intersect(pll a,pll b,pll c,pll d);
```

線分 $AB$ と $CD$ が1点でも共有すれば `true` を返します。`segment_relation(a,b,c,d)!=SegmentRelation::Disjoint` と同じ判定です。

**計算量**　時間・追加領域ともに $O(1)$。

## segment_intersection

```cpp
struct SegmentIntersection {
    struct Point { LL x,y,den; };
    SegmentRelation kind;
    Point first,last;
};
SegmentIntersection segment_intersection(pll a,pll b,pll c,pll d);
```

線分 $AB$ と $CD$ の共通部分を求めます。`kind` は `segment_relation` と同じ分類です。`first`、`last` は次のように決まります。

| `kind` | `first` と `last` |
| --- | --- |
| `Disjoint` | 両方とも `{0,0,0}`。分母が0なので座標として使えません |
| `Touch`、`Cross` | 両方とも同じ交点 |
| `Overlap` | 重なった区間の両端。$(x,y)$ の辞書順で小さい点が `first`、大きい点が `last` |

有効な点 `{x,y,den}` の座標は $(x/\mathrm{den},y/\mathrm{den})$ です。分母は正で、3つの整数の最大公約数は1です。したがって **`den==1` のとき、かつそのときに限り両座標が整数** です。例えば $(1/2,1/3)$ は `{3,2,6}` で表します。

**計算量**　約分を含めて時間 $O(\log(M+2))$、追加領域 $O(1)$。

## 使用例

```cpp
using R=SegmentRelation;
pll a={0,0},b={3,3},c={0,3},d={3,0};
assert(segments_intersect(a,b,c,d));
auto r=segment_intersection(a,b,c,d);
assert(r.kind==R::Cross);
auto [x,y,den]=r.first;
assert(x==3&&y==3&&den==2);

assert(point_on_segment(a,b,{1,1}));
assert(!point_on_segment(a,b,{4,4}));
assert(segment_relation(a,b,{1,1},{1,0})==R::Touch);
assert(segment_relation(a,b,{4,4},{4,4})==R::Disjoint);

auto s=segment_intersection({5,0},{0,0},{2,0},{7,0});
assert(s.kind==R::Overlap);
assert(s.first.x==2&&s.last.x==5);
assert(s.first.den==1&&s.last.den==1);
```

最初の2線分は $(3/2,3/2)$ で交わります。小数で出力する場合は分母が正であることを確認し、基本テンプレートで `pld2((ld)x/den,(ld)y/den);` と書きます。整数のまま `x/den` を計算すると小数部分が失われます。最後の例の共通部分は $(2,0)$ から $(5,0)$ までです。

## 計算方法

### 位置関係

各線分の端点を辞書順に並べます。線分上の点は必ずその両端の間にあるので、辞書順の区間が離れていれば共有点はありません。同一直線上ではこの区間の共通部分だけで判定できます。縦の線分では $y$ 座標の順になります。

それ以外は外積の符号を使います。$C,D$ が直線 $AB$ の同じ側にあるか、$A,B$ が直線 $CD$ の同じ側にある場合、線分は交わりません。両方で端点が厳密に反対側なら `Cross`、残る1点接触は `Touch` です。外積の絶対値は高々 $8M^2$ です。外積同士を直接掛けるとオーバーフローするため、符号を $-1,0,1$ に変換してから比較します。

### 交点

同一直線上の場合は共通区間の両端を使います。それ以外で1点を共有するとき、$A,B$ から直線 $CD$ までの距離の比を、次の外積の絶対値の比で求めます。

$$
u=|(D-C)\times(A-C)|,\qquad v=|(D-C)\times(B-C)|.
$$

交点は $AB$ を $u:v$ に内分するので、位置ベクトルは $(vA+uB)/(u+v)$ です。分子の各成分の絶対値は高々 $16M^3$ で、$M\le 10^{12}$ なら `LL` に収まります。最後に2つの分子と共通分母をまとめて約分します。

## 練習問題

- [CSES — Line Segment Intersection](https://cses.fi/problemset/task/2190) では、`segments_intersect` で共有点の有無を判定できます。
- [AOJ CGL_2_C — 交点](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_2_C&lang=ja) では、`segment_intersection` の `first` を小数に変換して出力できます。
