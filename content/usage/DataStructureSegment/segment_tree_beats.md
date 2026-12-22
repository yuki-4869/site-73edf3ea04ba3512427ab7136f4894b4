# Segment Tree Beats

[説明書の目次](../index.md) · [コード](../../../DataStructureSegment/segment_tree_beats.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/55706fcfe116b97a9d8d283c62304bdf63c71631/DataStructureSegment/segment_tree_beats.cpp)

区間の `chmin`・`chmax`・`clamp`・加算・代入に対応します。和や極値を一つだけ求めるなら `sum`・`min`・`max`、第2極値や個数もまとめて求めるなら `prod` を使います。

独自の集約や更新を定義するときは、[汎用 Segment Tree Beats（fail 対応）](segtree_beats.md) の実装例を参照してください。

型エイリアスとコードの置き方は [共通設定](../common.md) を参照してください。

**制約**

- 配列長を $N$ とします。添字は 0 始まり、区間は半開区間 `[l,r)` です。$0\le l\le r\le N$、$0\le i<N$ としてください。
- `INF = 1LL << 60` です。配列の値・代入値・更新の上下限は `-INF` より大きく `INF` より小さい値にします。`clamp` には `lo <= hi` が必要です。
- 区間和、遅延加算、値の差と個数の積など、中間演算も `long long` に収めてください。

<details>
<summary>API一覧</summary>

- [コンストラクタ](#api-1)
- [SegBeats::init](#api-2)
- [SegBeats::size](#api-3)
- [SegBeats::empty](#api-4)
- [SegBeats::chmin](#api-5)
- [SegBeats::chmax](#api-6)
- [SegBeats::add](#api-7)
- [SegBeats::assign](#api-8)
- [SegBeats::clamp](#api-9)
- [SegBeats::set](#api-10)
- [SegBeats::prod](#api-11)
- [SegBeats::all_prod](#api-12)
- [SegBeats::get](#api-13)
- [SegBeats::sum](#api-14)
- [SegBeats::min](#api-15)
- [SegBeats::max](#api-16)
- [SegBeats::second_min](#api-17)
- [SegBeats::second_max](#api-18)
- [SegBeats::count_min](#api-19)
- [SegBeats::count_max](#api-20)
- [SegBeats::argmin](#api-21)
- [SegBeats::argmax](#api-22)
- [SegBeats::first_ge](#api-23)
- [SegBeats::last_ge](#api-24)
- [SegBeats::first_le](#api-25)
- [SegBeats::last_le](#api-26)
- [SegBeats::all_sum](#api-27)
- [SegBeats::all_min](#api-28)
- [SegBeats::all_max](#api-29)

</details>

## 型・テンプレート引数

```cpp
struct SegBeats;
```

## この実装の注意点

- `chmin`・`chmax`・`clamp` は操作列に対して償却 $O(\log^2 N)$ です。1 回の更新で多数のノードを訪れる場合があります。
- 第2極値は重複を除いた第2位です。同じ極値が複数あるとき、`argmin`・`argmax` は最左の位置を返します。
- 空区間では和と個数は 0、最小値と第2最小値は `INF`、最大値と第2最大値は `-INF`、極値の位置は `INT_MAX`、位置検索の結果は `-1` です。
- 高速化に伴い `Node` の末尾に `dirty` を追加しました。`Node` 全体を構造化束縛していた場合は、`t.sum` などのメンバ名で参照できます。`argmin`・`argmax` の返り値は従来どおり 2 要素です。

<a id="api-1"></a>

## コンストラクタ

```cpp
SegBeats();
```

空の状態で構築します。

**計算量**

- O(1)。

```cpp
SegBeats(int n);
```

値0を `n` 個持つ木を作ります。負の長さは指定できません。

**計算量**

- O(N)。

```cpp
SegBeats(const vector<ll>&a);
```

初期配列 `a` を葉として構築します。要素値はページ上部の数値範囲に収めます。

**計算量**

- O(N)。

<a id="api-2"></a>

## SegBeats::init

```cpp
void init(const vector<ll>&a);
```

配列aから木を再構築します。

**計算量**

- O(N)。

<a id="api-3"></a>

## SegBeats::size

```cpp
int size()const;
```

管理している要素数を返します。

**計算量**

- O(1)。

<a id="api-4"></a>

## SegBeats::empty

```cpp
bool empty()const;
```

管理要素が0ならtrue。

**計算量**

- O(1)。

<a id="api-5"></a>

## SegBeats::chmin

```cpp
void chmin(int l,int r,ll x);
```

[l,r)をmin(A[i],x)に更新

**計算量**

- 償却O(log^2 N)。

<a id="api-6"></a>

## SegBeats::chmax

```cpp
void chmax(int l,int r,ll x);
```

[l,r)をmax(A[i],x)に更新

**計算量**

- 償却O(log^2 N)。

<a id="api-7"></a>

## SegBeats::add

```cpp
void add(int l,int r,ll x);
```

[l,r)にx加算

**計算量**

- O(log N)。

<a id="api-8"></a>

## SegBeats::assign

```cpp
void assign(int l,int r,ll x);
```

[l,r)をxに代入

**計算量**

- O(log N)。

<a id="api-9"></a>

## SegBeats::clamp

```cpp
void clamp(int l,int r,ll lo,ll hi);
```

`[l,r)` の各値を `min(max(A[i],lo),hi)` に置き換えます。上下限を 1 回の走査で適用し、`lo == hi` なら区間代入を行います。

**計算量**

- 償却O(log^2 N)。

<a id="api-10"></a>

## SegBeats::set

```cpp
void set(int i,ll x);
```

A[i]=xに変更

**計算量**

- O(log N)。

<a id="api-11"></a>

## SegBeats::prod

```cpp
Node prod(int l,int r);
```

[l,r)の全情報を返す

**計算量**

- O(log N)。

<a id="api-12"></a>

## SegBeats::all_prod

```cpp
Node all_prod()const;
```

全体の全情報を返す

**計算量**

- O(1)。

<a id="api-13"></a>

## SegBeats::get

```cpp
ll get(int i);
```

A[i]を返す

**計算量**

- O(log N)。

<a id="api-14"></a>

## SegBeats::sum

```cpp
ll sum(int l,int r);
```

[l,r)の和を返す

**計算量**

- O(log N)。

<a id="api-15"></a>

## SegBeats::min

```cpp
ll min(int l,int r);
```

[l,r)の最小値を返す

**計算量**

- O(log N)。

<a id="api-16"></a>

## SegBeats::max

```cpp
ll max(int l,int r);
```

[l,r)の最大値を返す

**計算量**

- O(log N)。

<a id="api-17"></a>

## SegBeats::second_min

```cpp
ll second_min(int l,int r);
```

第2最小値、無ければINF

**計算量**

- O(log N)。

<a id="api-18"></a>

## SegBeats::second_max

```cpp
ll second_max(int l,int r);
```

第2最大値、無ければ-INF

**計算量**

- O(log N)。

<a id="api-19"></a>

## SegBeats::count_min

```cpp
int count_min(int l,int r);
```

最小値の個数を返す

**計算量**

- O(log N)。

<a id="api-20"></a>

## SegBeats::count_max

```cpp
int count_max(int l,int r);
```

最大値の個数を返す

**計算量**

- O(log N)。

<a id="api-21"></a>

## SegBeats::argmin

```cpp
pair<ll,int> argmin(int l,int r);
```

区間の {最小値,その最左位置} を返します。

空区間の場合、位置は `INT_MAX` です。

**計算量**

- O(log N)。

<a id="api-22"></a>

## SegBeats::argmax

```cpp
pair<ll,int> argmax(int l,int r);
```

区間の {最大値,その最左位置} を返します。

空区間の場合、位置は `INT_MAX` です。

**計算量**

- O(log N)。

<a id="api-23"></a>

## SegBeats::first_ge

```cpp
int first_ge(int l,int r,ll x);
```

最左のA[i]>=xを返す、無ければ-1

**計算量**

- O(log N)。

<a id="api-24"></a>

## SegBeats::last_ge

```cpp
int last_ge(int l,int r,ll x);
```

最右のA[i]>=xを返す、無ければ-1

**計算量**

- O(log N)。

<a id="api-25"></a>

## SegBeats::first_le

```cpp
int first_le(int l,int r,ll x);
```

最左のA[i]<=xを返す、無ければ-1

**計算量**

- O(log N)。

<a id="api-26"></a>

## SegBeats::last_le

```cpp
int last_le(int l,int r,ll x);
```

最右のA[i]<=xを返す、無ければ-1

**計算量**

- O(log N)。

<a id="api-27"></a>

## SegBeats::all_sum

```cpp
ll all_sum()const;
```

全体の和を返す

**計算量**

- O(1)。

<a id="api-28"></a>

## SegBeats::all_min

```cpp
ll all_min()const;
```

全体の最小値を返す

**計算量**

- O(1)。

<a id="api-29"></a>

## SegBeats::all_max

```cpp
ll all_max()const;
```

全体の最大値を返す

**計算量**

- O(1)。

## Node の集約と遅延情報

`prod(l,r)` と `all_prod()` は `SegBeats::Node` を返します。

| メンバ | 内容 |
| --- | --- |
| `sum`, `len`, `lidx` | 区間和、長さ、左端の添字 |
| `mn1`, `mn2`, `mnc`, `mnid` | 最小値、第2最小値、最小値の個数、最小値の最左位置 |
| `mx1`, `mx2`, `mxc`, `mxid` | 最大値、第2最大値、最大値の個数、最大値の最左位置 |

`add`, `setv`, `has_set`, `dirty` は遅延伝播に使う内部情報です。`dirty` が偽なら子への伝播を省略します。値を読むときは `st` を直接参照せず、公開関数を使ってください。

## 更新を打ち切れる条件

更新区間に完全に含まれるノードに `chmin(l,r,x)` を適用する場合を考えます。

- `mx1 <= x` なら値は変わりません。
- `mn1 >= x` なら全要素が `x` になるため、区間代入だけで済みます。
- 残りのうち `mx2 < x` なら、最大値の要素だけを更新できます。それ以外は子に降ります。

`chmax` では最小値と最大値、不等号の向きを入れ替えます。

## 使用例

```cpp
SegBeats seg(vl{1,5,3});
seg.chmin(0,3,4);              // {1,4,3}
seg.add(0,2,2);                // {3,6,3}
seg.clamp(0,3,4,5);            // {4,5,4}
assert(seg.sum(0,3)==13);
assert(seg.min(0,3)==4 && seg.max(0,3)==5);
auto t=seg.prod(0,3);
assert(t.mn1==4 && t.mnc==2 && t.mn2==5);
auto [x,i]=seg.argmin(0,3);
assert(x==4 && i==0);
assert(seg.first_ge(0,3,5)==1);

seg.chmin(0,3,2);              // {2,2,2}
seg.add(1,3,3);                // {2,5,5}
assert(seg.sum(0,2)==7 && seg.count_max(0,3)==2);
```

## メモリ

$O(N)$ です。$\max(1,N)$ 以上の最小の 2 のべき乗を $B$ とすると、`st.size()` は $2B$ です。たとえば $N=200000$、`sizeof(SegBeats::Node)==88` の環境では、ノード配列は 524288 個で 44 MiB です。
