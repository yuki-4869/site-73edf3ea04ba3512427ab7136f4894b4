# Codeforces用テンプレート

[説明書の目次](../index.md) · [コード](../../../Templates/codeforces.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/c0846f43d27346ece1d2e356361d55f861f132af/Templates/codeforces.cpp)

競技プログラミングの共通型・入出力・数学補助関数・最短距離をまとめたテンプレートです。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

Nはvector長または二項係数の上側。ll=long long、LL=__int128。

**共通の前提**

- GNU C++とACL modint（通常版はACL全体）が必要。llの中間計算のオーバーフローは自動検知しません。mintはmodint998244353。

<details>
<summary>API一覧</summary>

- [vec2](#api-1)
- [vec3](#api-2)
- [vec4](#api-3)
- [sz](#api-4)
- [operator<<](#api-5)
- [operator>>](#api-6)
- [chmin](#api-7)
- [chmax](#api-8)
- [LB](#api-9)
- [UB](#api-10)
- [vec_min](#api-11)
- [vec_max](#api-12)
- [vec_sum](#api-13)
- [cin_vl](#api-14)
- [cin_vs](#api-cin-vs)
- [cin_vvl](#api-15)
- [cin_xy](#api-16)
- [cin_xyz](#api-17)
- [Cin_vl](#api-18)
- [cin_pairs](#api-19)
- [cin_tuples](#api-20)
- [cout_vl](#api-21)
- [Cout_vl](#api-22)
- [cout_vvl](#api-23)
- [Swap](#api-24)
- [ceil_div](#api-25)
- [floor_div](#api-26)
- [isqrt](#api-27)
- [sort_unique_vec](#api-28)
- [compress](#api-29)
- [prefix_sum](#api-30)
- [prefix_sum2](#api-31)
- [range_sum](#api-32)
- [run_length](#api-33)
- [argmin](#api-34)
- [argmax](#api-35)
- [in_vec](#api-36)
- [even](#api-37)
- [odd](#api-38)
- [grid_id](#api-39)
- [grid_xy](#api-40)
- [gcd](#api-41)
- [lcm](#api-42)
- [Exp](#api-43)
- [powmod](#api-44)
- [square](#api-45)
- [Uni_erase](#api-46)
- [OutIn](#api-47)
- [Random](#api-48)
- [YesNo](#api-49)
- [vl_n](#api-50)
- [vl_N](#api-51)
- [factorial](#api-52)
- [ensure_factorial](#api-53)
- [nCr](#api-54)
- [nPr](#api-55)

- [dijkstra](#dijkstra)
- [Pow2](#pow2-table)
- [popcount](#popcount)
- [p](#print-line)
- [ce・cld・cerr_vl・cerr_vvl・cerr_ver](#debug-output)

</details>

## この実装の注意点

solveの処理を記入して使用します。名前にatcoder抜きやCodeforcesが含まれていてもACL modint依存は残っています。Graphはvector<vector<pair<ll,ll>>>の重み付き隣接リストです。基本テンプレートと型を統一しています。

`code`・`codet`・`codecf` は、先頭に対応するGitHubコードページへのリンクを置き、共通関数・定数・型定義を同じ順序で配置しています。

使用するライブラリに応じてACLのヘッダーを追加してください。以下は追加できるヘッダーの例です。

```cpp
#include <atcoder/fenwicktree>
#include <atcoder/segtree>
#include <atcoder/lazysegtree>
#include <atcoder/string>
#include <atcoder/math>
#include <atcoder/convolution>
#include <atcoder/dsu>
#include <atcoder/maxflow>
#include <atcoder/mincostflow>
#include <atcoder/scc>
#include <atcoder/twosat>
```

ACLの依存を提出ファイルに展開するときは、`source.cpp` を提出するファイル名に置き換えます。

```sh
python /home/yuki4869/expander.py source.cpp
```

`solve()` に処理を追記し、最後に閉じ括弧を加えてください。

<a id="api-1"></a>

## vec2

```cpp
template<class T=ll>
auto vec2(ll n,ll m,std::type_identity_t<T> x=T());
```

n×mの二次元vectorをxで初期化して返します。型を省略したときの要素型は、`vec2(n, m, -1)` のように初期値を指定しても `ll` です。初期値を省略すると `T()` で初期化します。

**計算量**

- O(nm)。

<a id="api-2"></a>

## vec3

```cpp
template<class T=ll>
auto vec3(ll n,ll m,ll l,std::type_identity_t<T> x=T());
```

n×m×lの三次元vectorをxで初期化して返します。型を省略したときの要素型は、`vec3(n, m, l, -1)` のように初期値を指定しても `ll` です。初期値を省略すると `T()` で初期化します。

**計算量**

- O(nml)。

<a id="api-3"></a>

## vec4

```cpp
template<class T=ll>
auto vec4(ll a,ll b,ll c,ll d,std::type_identity_t<T> x=T());
```

a×b×c×dの四次元vectorをxで初期化して返します。型を省略したときの要素型は、`vec4(a, b, c, d, -1)` のように初期値を指定しても `ll` です。初期値を省略すると `T()` で初期化します。

**計算量**

- O(abcd)。

<a id="api-4"></a>

## sz

```cpp
inline ll sz(const T& x);
```

コンテナのsizeをllへ変換して返します。

**計算量**

- O(1)。

<a id="api-5"></a>

## operator<<

```cpp
ostream& operator<<(ostream& os,const mint& x);
ostream& operator<<(ostream& os,LL x);
```

`mint` は `val()` の値、`LL = __int128` は符号付きの十進表記を `os` に出力します。`LL` の最小値と最大値にも対応します。どちらも `os` を返します。

`LL` は `cout << x`、`p(x)`、`ce(x)` で出力できます。`vector<LL>` は `cout_vl` や `cout_ver` に渡せます。

**計算量**　`mint` は $O(1)$。`LL` の変換は十進桁数を $D$ として時間 $O(D)$、追加領域 $O(1)$。

<a id="api-6"></a>

## operator>>

```cpp
istream& operator>>(istream& is,mint& x);
```

整数を読みmintへ変換します。

**計算量**

- O(1)。

<a id="api-7"></a>

## chmin

```cpp
inline bool chmin(T& a,const T& b);
```

b<aならa=bとしtrue、変更なしはfalse。

**計算量**

- 比較・代入の時間。

<a id="api-8"></a>

## chmax

```cpp
inline bool chmax(T& a,const T& b);
```

a<bならa=bとしtrue、変更なしはfalse。

**計算量**

- 比較・代入の時間。

<a id="api-9"></a>

## LB

```cpp
ll LB(const vector<T>& v,const U& a);
```

ソート済みvectorでa以上となる最初の添字を返します。存在しなければsize。

**制約**

- 昇順でソート済み

**計算量**

- O(log N)。

<a id="api-10"></a>

## UB

```cpp
ll UB(const vector<T>& v,const U& a);
```

ソート済みvectorでaより大きい最初の添字を返します。

**制約**

- 昇順でソート済み

**計算量**

- O(log N)。

<a id="api-11"></a>

## vec_min

```cpp
T vec_min(const vector<T>& v);
```

vectorの最小値を返します。

**制約**

- 非空

**計算量**

- O(N)。

<a id="api-12"></a>

## vec_max

```cpp
T vec_max(const vector<T>& v);
```

vectorの最大値を返します。

**制約**

- 非空

**計算量**

- O(N)。

<a id="api-13"></a>

## vec_sum

```cpp
T vec_sum(const vector<T>& v);
```

vectorの要素の和を返します。

**計算量**

- O(N)。

<a id="api-14"></a>

## cin_vl

```cpp
vector<T> cin_vl(ll n);
```

n個の値を標準入力から読みvector<T>で返します。T省略時ll。

**計算量**

- O(n)。

<a id="api-cin-vs"></a>

## cin_vs

```cpp
vs cin_vs(ll n);
```

空白や改行で区切られた文字列を標準入力から `n` 個読み、`vs`（`vector<string>`）で返します。`cin_vl<string>(n)` と同じ動作です。`n = 0` では入力を読まず空の配列を返します。

```cpp
ll n;
cin >> n;
vs s = cin_vs(n);
```

**計算量**

- `O(n + L)`。ここで `L` は読み取る文字と読み飛ばす空白の総数です。

<a id="api-15"></a>

## cin_vvl

```cpp
vector<vector<T>> cin_vvl(ll h,ll w);
```

h×w個の値を標準入力から読み二次元vectorで返します。

**計算量**

- O(hw)。

<a id="api-16"></a>

## cin_xy

```cpp
pair<vector<T>,vector<T>> cin_xy(ll n);
```

n行の2値を読み、2本のvectorとして返します。

**計算量**

- O(n)。

<a id="api-17"></a>

## cin_xyz

```cpp
tuple<vector<T>,vector<T>,vector<T>> cin_xyz(ll n);
```

n行の3値を読み、3本のvectorとして返します。

**計算量**

- O(n)。

<a id="api-18"></a>

## Cin_vl

```cpp
vector<vector<T>> Cin_vl(ll n,ll k);
```

n行k列の値を読み、列ごとのk本のvectorで返します。

**計算量**

- O(nk)。

<a id="api-19"></a>

## cin_pairs

```cpp
vector<pair<T,T>> cin_pairs(ll n);
```

n個のpairを入力します。

**計算量**

- O(n)。

<a id="api-20"></a>

## cin_tuples

```cpp
vector<tuple<T,T,T>> cin_tuples(ll n);
```

n個の3値tupleを入力します。

**計算量**

- O(n)。

<a id="api-21"></a>

## cout_vl

```cpp
void cout_vl(const vector<T>& a,char sep=' ',char end='\n');
```

vectorを区切りsepと末尾endで出力します。

**計算量**

- O(N)。

<a id="api-22"></a>

## Cout_vl

```cpp
void Cout_vl(const vector<T>& a,const vector<T>& b);
```

2本の同じ長さのvectorを、各行に2値ずつ出力します。

**制約**

- 2本の長さが一致

**計算量**

- O(N)。

<a id="api-23"></a>

## cout_vvl

```cpp
void cout_vvl(const vector<vector<T>>& a);
```

二次元vectorを行ごとに出力します。

**計算量**

- 全要素数に比例。

<a id="api-24"></a>

## Swap

```cpp
void Swap(vector<vector<T>>& v,ll& h,ll& w);
```

h×w行列を転置し、h,wも交換します。

**計算量**

- O(hw)。

<a id="api-25"></a>

## ceil_div

```cpp
ll ceil_div(ll a,ll b);
```

整数a/bの切り上げを返します。負数にも対応する意図です。

**制約**

- b!=0、符号反転・加算がllに収まる

**計算量**

- O(1)。

<a id="api-26"></a>

## floor_div

```cpp
ll floor_div(ll a,ll b);
```

整数a/bの切り下げを返します。

**制約**

- b!=0、符号反転・加算がllに収まる

**計算量**

- O(1)。

<a id="api-27"></a>

## isqrt

```cpp
ll isqrt(ll n);
```

floor(sqrt(n))を返します。

**制約**

- n>=0

**計算量**

- 浮動小数の初期近似と補正に依存、通常定数程度。

<a id="api-28"></a>

## sort_unique_vec

```cpp
vector<T> sort_unique_vec(vector<T> v);
```

コピーした列をソート・重複除去して返します。

**計算量**

- O(N log N)。

<a id="api-29"></a>

## compress

```cpp
vector<ll> compress(const vector<T>& v);
```

各要素をソート・重複除去した列内の添字へ圧縮します。

**計算量**

- O(N log N)。

<a id="api-30"></a>

## prefix_sum

```cpp
vector<T> prefix_sum(const vector<T>& v);
```

長さN+1の累積和を返します。0番目は0。

**計算量**

- O(N)。

<a id="api-31"></a>

## prefix_sum2

```cpp
vector<vector<T>> prefix_sum2(const vector<vector<T>>& a);
```

二次元の累積和を返します。上端と左端に0行・0列を追加します。

**制約**

- 非空の長方形行列

**計算量**

- O(hw)。

<a id="api-32"></a>

## range_sum

```cpp
T range_sum(const vector<T>& s,ll l,ll r);
```

累積和sから[l,r)の和s[r]-s[l]を返します。

**計算量**

- O(1)。

<a id="api-33"></a>

## run_length

```cpp
vector<pair<T,ll>> run_length(const vector<T>& v);
vector<pair<char,ll>> run_length(const string& s);
```

連続する同値を {値,連続数} の列へ圧縮して返します。

**計算量**

- O(N)。

<a id="api-34"></a>

## argmin

```cpp
ll argmin(const vector<T>& v);
```

最小値を持つ最初の添字を返します。

**制約**

- 非空

**計算量**

- O(N)。

<a id="api-35"></a>

## argmax

```cpp
ll argmax(const vector<T>& v);
```

最大値を持つ最初の添字を返します。

**制約**

- 非空

**計算量**

- O(N)。

<a id="api-36"></a>

## in_vec

```cpp
bool in_vec(const vector<T>& v,const T& x);
```

ソート済みvectorにxがあるかを返します。

**制約**

- ソート済み

**計算量**

- O(log N)。

<a id="api-37"></a>

## even

```cpp
bool even(ll x);
```

xが偶数かを返します。

**計算量**

- O(1)。

<a id="api-38"></a>

## odd

```cpp
bool odd(ll x);
```

xが奇数かを返します。

**計算量**

- O(1)。

<a id="api-39"></a>

## grid_id

```cpp
ll grid_id(ll x,ll y,ll w);
```

幅wの座標(x,y)をx*w+yへ変換します。

**計算量**

- O(1)。

<a id="api-40"></a>

## grid_xy

```cpp
pll grid_xy(ll id,ll w);
```

idを{行,列}={id/w,id%w}へ戻します。

**制約**

- w>0

**計算量**

- O(1)。

<a id="api-41"></a>

## gcd

```cpp
ll gcd(ll a,ll b);
```

整数a,bの最大公約数を返します。

**計算量**

- O(log(max(|a|,|b|)))。

<a id="api-42"></a>

## lcm

```cpp
ll lcm(ll a,ll b);
```

最小公倍数a/gcd(a,b)*bを返します。

**制約**

- gcd(a,b)!=0、結果がllに収まる

**計算量**

- gcdと同じ。

<a id="api-43"></a>

## Exp

```cpp
ll Exp(ll x,ll y);
```

xをyで割り続け、y進表記の桁数-1を返します。

**制約**

- x>=1、y>=2

**計算量**

- O(log_y x)。

<a id="api-44"></a>

## powmod

```cpp
ll powmod(ll x,ll k,ll m);
```

128bitの中間積でx^k mod mを計算します。

**制約**

- k>=0、m>0

**計算量**

- O(log k)。

<a id="api-45"></a>

## square

```cpp
T square(T x);
```

x*xを返します。

**計算量**

- 乗算の時間。

<a id="api-46"></a>

## Uni_erase

```cpp
void Uni_erase(vector<T>& v);
```

vectorをその場でソート・重複除去します。

**計算量**

- O(N log N)。

<a id="api-47"></a>

## OutIn

```cpp
inline bool OutIn(ll x,ll n);
inline bool OutIn(ll x,ll y,ll h,ll w);
inline bool OutIn(ll x,ll y,ll z,ll a,ll b,ll c);
```

指定された添字が0以上で各サイズ未満かを返します。

**計算量**

- O(1)。

<a id="api-48"></a>

## Random

```cpp
ll Random(ll l,ll r);
```

半開区間[l,r)の一様乱数を返します。

**制約**

- l<r

**計算量**

- 乱数生成器に依存。

<a id="api-49"></a>

## YesNo

```cpp
void YesNo(bool x);
```

trueならYes、falseならNoを出力します。

**計算量**

- O(1)。

<a id="api-50"></a>

## vl_n

```cpp
vl vl_n(ll n);
```

0..n-1のvector<ll>を返します。

**計算量**

- O(n)。

<a id="api-51"></a>

## vl_N

```cpp
vl vl_N(ll n);
```

1..nのvector<ll>を返します。

**計算量**

- O(n)。

<a id="api-52"></a>

## factorial

```cpp
void factorial(ll N=1000000LL);
```

N+100までの階乗・逆階乗を作ります。版によって2の累乗表も作ります。既存表は再構築します。

**制約**

- 0<=N、N+100<mod

**計算量**

- O(N+log mod)。

<a id="api-53"></a>

## ensure_factorial

```cpp
void ensure_factorial(ll N);
```

表が不足している場合にfactorial(N)を呼びます。

**計算量**

- 足りる場合O(1)、不足時factorialと同じ。

<a id="api-54"></a>

## nCr

```cpp
mint nCr(ll N,ll r);
```

C(N,r)をmintで返します。N<0/r<0/r>Nでは0。必要なら階乗表を前計算します。

**計算量**

- 前計算済みならO(1)、不足時O(N+log mod)。

<a id="api-55"></a>

## nPr

```cpp
mint nPr(ll N,ll r);
```

N!/(N-r)!をmintで返します。範囲外では0。

**計算量**

- 前計算済みならO(1)、不足時O(N+log mod)。

<a id="dijkstra"></a>

## dijkstra・dijkstra_dist（単一始点・複数始点・初期距離指定）

返り値は頂点番号順に距離を並べた `vl` です。**未到達の判定には `dist[v]==dijkstra_inf` を使います。** `dijkstra_inf` は `3000000000000000000LL` です。汎用定数の `inf` は引き続き `LLONG_MAX` です。

| 呼び出し | 初期距離 |
| --- | --- |
| `dijkstra(g,s)` | 頂点 `s` だけが 0 |
| `dijkstra(g,vl{0,2})` | 頂点 0 と 2 がともに 0 |
| `dijkstra_dist(g,dist)` | すべての頂点に `dist[v]` を指定 |

`dijkstra_dist` は、頂点 $v$ ごとに $\min_s (\mathrm{dist}[s]+\mathrm{cost}(s,v))$ を求めます。ここで $\mathrm{cost}(s,v)$ は $s$ から $v$ への最短距離です。始点にしたくない頂点には `dijkstra_inf` を入れます。初期距離を与えた頂点も、他の始点を経由した方が短ければ更新されます。

```cpp
Graph g={{{1,5}},{{2,7}},{},{}};
vl dist(g.size(),dijkstra_inf);
dist[0]=2;
dist[1]=10;
auto ans=dijkstra_dist(g,dist);
assert((ans==vl{2,7,14,dijkstra_inf}));
```

頂点 1 は、頂点 0 からの移動で $2+5=7$ に改善します。頂点 2 の距離は $7+7=14$、頂点 3 は未到達です。`dist` は値渡しなので元の配列は変わりません。元の値が不要なら `dist=dijkstra_dist(g,move(dist));` でコピーを省けます。

**関数一覧**

```cpp
vl dijkstra(const graph& g,integral auto s);
vl dijkstra(const graph& g,const vl& starts);
vl dijkstra_dist(const graph& g,vl dist);
vl dijkstra(const Graph& g,integral auto s);
vl dijkstra(const Graph& g,const vl& starts);
vl dijkstra_dist(const Graph& g,vl dist);
```

**制約・添字**

- `N=g.size()`。頂点番号は 0 以上 `N` 未満。引数 `dist` と返り値はともに `N` 項です。1-indexed で使う場合はグラフ、初期距離ともに先頭に 1 要素余分に用意します。
- `graph` は行き先の列で、各辺の重みは 1 です。`Graph` は `{行き先, 非負重み}` の列です。無向辺は両方向に登録します。自己ループ・多重辺も使えます。
- `starts` の重複は無視します。始点が空なら全要素が `dijkstra_inf` になります。`initializer_list` 専用の関数はなく、波括弧で列挙した場合は `vl` に変換されます。
- 初期距離には負の値も指定できます。初期距離が `dijkstra_inf` 以上の頂点は始点になりません。最短距離が `dijkstra_inf` 以上になる場合も返り値は `dijkstra_inf` です。辺の重みとの加算で `ll` を超える候補は無視します。

**計算量**

$M$ は登録した辺の総数、$K$ は始点リストの長さ（単一始点では 1）です。追加メモリには返り値を含みます。

| グラフ・関数 | 時間 | 追加メモリ |
| --- | --- | --- |
| `graph` で `dijkstra` | $O(N+M+K)$ | $O(N)$ |
| `graph` で `dijkstra_dist` | $O(M+N\log(N+2))$ | $O(N)$ |
| `Graph` で `dijkstra` | $O(K+(N+M)\log(N+M+2))$ | $O(N+M)$ |
| `Graph` で `dijkstra_dist` | $O((N+M)\log(N+M+2))$ | $O(N+M)$ |

重み 1 かつ始点の距離がすべて 0 のときは `dijkstra` の BFS を使うと線形時間です。`dijkstra_dist` は初期距離の小さい順に処理するため、`graph` でもヒープを使います。重みが 1 なら各頂点は最初に緩和された時点で最短距離が決まるため、辺を通じたヒープへの追加は高々 $N$ 回です。波括弧から始点列を作る場合は別途 $O(K)$ の一時メモリが必要です。

<a id="pow2-table"></a>

## Pow2（2の累乗の前計算済み配列）

```cpp
const vl Pow2;
```

`Pow2[i]` は `2^i`（`0<=i<=60`）です。61個の値をすべて `ll` 型の整数リテラルとして展開し、`code`（`template.cpp`）の128行目に配置しています。`codet`・`codecf` では行数より共通宣言の順序を優先します。利用時の前計算関数の呼び出しは不要です。

`Pow2[0]=1LL`、`Pow2[60]=1152921504606846976LL` です。全要素が `ll` の正数範囲内に収まります。

| 操作 | 返り値 | 制約 | 計算量 |
| --- | --- | --- | --- |
| `Pow2[i]` | `const ll&`（値は `2^i`） | `0<=i<=60` | `O(1)` |
| `Pow2.size()` | `size_t`、常に61 | なし | `O(1)` |

配列は読み取り専用です。法を取らない整数値を保持し、追加メモリは固定長61項です。

```cpp
ll p=Pow2[10];
assert(p==1024LL);
assert(Pow2.size()==61 && Pow2[60]==1152921504606846976LL);
```

## popcount

`popcount(x)` は整数 `x` のビット表現に含まれる 1 の個数を `int` で返します。計算時間・追加領域はともに $O(1)$ です。定数式でも使えます。

| 引数の型 | 例 | 戻り値 |
| --- | --- | --- |
| `int` | `popcount(13)` | `3` |
| `ll`（64 ビット） | `popcount(-1LL)` | `64` |
| `LL`（符号付き 128 ビット） | `popcount(LL(-1))` | `128` |
| `__uint128_t`（符号なし 128 ビット） | `popcount(__uint128_t(1)<<127)` | `1` |

負数は引数の型と同じ幅の符号なし整数に変換して数えます。演算後の式を渡すと、その式の型が基準になります。例えば `1LL` は 64 ビットです。上位 64 ビットに 1 を立てるときはシフト前に `LL(1)` や `__uint128_t(1)` を使います。

```cpp
LL mask=(LL(1)<<100)|3;
assert(popcount(mask)==3);
static_assert(popcount(~__uint128_t(0))==128);
```

通常の符号なし整数には `std::popcount` を使います。128 ビットの場合は上位・下位 64 ビットの結果を加算します。符号付き整数を含めて呼び出すときは `popcount(x)` と書きます。

<a id="print-line"></a>

## 出力関数・マクロ

| 呼び出し | 動作 |
| --- | --- |
| `p(x)` | 従来どおり `cout << x << '\n'` |
| `p2(a,b)`, `p3(a,b,c)`, `p4(a,b,c,d)` | 空白区切りで1行出力 |
| `pld(x)` | 数値を固定小数点、小数点以下12桁で1行出力 |
| `pld2(a,b)`, `pld3(a,b,c)`, `pld4(a,b,c,d)` | 数値を空白区切り、小数点以下12桁で1行出力 |
| `pe(x)` | `cout << x << endl`。改行してフラッシュ |
| `pe2(a,b)`, `pe3(a,b,c)`, `pe4(a,b,c,d)` | 空白区切りで改行し、最後に1回フラッシュ |
| `cout_ver(a)` | `vector<T>` の各要素を1行ずつ出力。空なら何も出力しない |

`pld` 系は各引数を1回評価し、`long double` に変換して出力します。出力後は元の書式フラグと精度を復元します。`pe` 系の引数も各1回評価します。改行だけの `p` 系と異なり、`pe` 系はインタラクティブ問題向けに出力をフラッシュします。

`cout_ver(const vector<T>& a)` は入力を変更しません。時間計算量は `O(N+出力文字数)`、追加メモリは `O(1)` です。各要素は `cout << a[i]` で出力可能である必要があります。

```cpp
p(1.25L);                  // 1.25（初期設定）
pld(1.25L);                // 1.250000000000
pld2(1,2.5);               // 1.000000000000 2.500000000000
pe2("?",3);               // ? 3 と改行を出力してフラッシュ
cout_ver(vl{3,1,4});       // 3、1、4をそれぞれ別の行へ出力
LL wide=LL(1)<<64;
cout << wide << '\n';      // 18446744073709551616
p(-wide);                 // -18446744073709551616
```

<a id="debug-output"></a>

## デバッグ出力

以下は標準エラー出力 `cerr` に書き込みます。

| 呼び出し | 動作 | 返り値 |
| --- | --- | --- |
| `ce(x)` | 値を出力して改行 | `ostream&` |
| `ce2(a,b)`, `ce3(a,b,c)`, `ce4(a,b,c,d)` | 値を空白区切りで出力して改行 | `ostream&` |
| `cld(x, ...)` | 値を小数点以下12桁の固定小数点で空白区切りに出力して改行 | `ostream&` |
| `cld2(a,b)`, `cld3(a,b,c)`, `cld4(a,b,c,d)` | 指定個数の値を `cld` と同じ書式で出力 | `ostream&` |
| `cerr_vl(a, sep=' ', end='\n')` | `vector<T>` の要素を `sep` で区切り、最後に `end` を出力 | `void` |
| `cerr_vvl(a)` | `vector<vector<T>>` の各行を `cerr_vl` で出力 | `void` |
| `cerr_ver(a)` | `vector<T>` の各要素を1行ずつ出力 | `void` |

`ce` 系とベクター出力は、`LL` や `mint` など `cerr << x` で出力できる型に対応します。`cld` 系は数値を `long double` に変換し、出力後に `cerr` の書式フラグと精度を復元します。

空のベクターを `cerr_vl` に渡すと末尾文字だけを出力します。`cerr_vvl` では空の行も改行で表します。時間計算量は要素数と出力文字数に比例し、二次元ベクターでは行数も含みます。追加領域は $O(1)$ です。

```cpp
vl a={3,1,4};
ce2("size",sz(a));          // size 3
cld2(1,2.5L);               // 1.000000000000 2.500000000000
cerr_vl(a,',');              // 3,1,4
cerr_vvl(vvl{{3,1},{4}});    // 3 1 と 4 を別々の行に出力
cerr_ver(a);                 // 3、1、4をそれぞれ別の行に出力
```

## 取得できる情報

| 名前 | 内容 |
| --- | --- |
| `ll` | long long |
| `LL` | __int128 |
| `mint` | modint998244353 |
| `vl` | vector<ll> |
| `graph` | vector<vector<ll>> |
| `Graph` | vector<vector<pair<ll,ll>>>、各辺は (行き先, 重み) |
| `rep(i,n)` | 0<=i<nのループ |
| `all(v)` | begin,endのpair |
| `fac,finv` | 階乗と逆階乗の表 |
| `Pow2` | `const vl`、`2^0`〜`2^60` の61項 |

### 頻出の型エイリアス

| エイリアス | 対応する型 |
| --- | --- |
| `ll`, `LL`, `ld`, `mint` | `long long`、`__int128`、`long double`、`modint998244353` |
| `pll`, `tu`, `tu4` | `ll` の組、3要素タプル、4要素タプル |
| `vl`, `vvl`, `vb`, `vvb` | 整数列、整数の二次元配列、真偽値列、真偽値の二次元配列 |
| `vs`, `vld`, `vc`, `vmi` | 文字列、`ld`、`char`、`mint` を要素とする `vector` |
| `vp`, `vt`, `graph`, `Graph` | `vector<pll>`、`vector<tu>`、重みなし隣接リスト、`{行き先,重み}` の隣接リスト |
| `rpq<T>`, `inverse_priority_queue` | 最小値を先に取り出す優先度付きキュー。後者は `rpq<ll>` |

### 定数・方向配列・乱数器

| 名前 | 内容 |
| --- | --- |
| `dijkstra_inf` | `3000000000000000000LL`。最短距離の未到達を表す値 |
| `Inf`, `Inf9`, `inf18`, `inf` | $2^{31}-1$、$10^9$、$10^{18}$、`LLONG_MAX`。番兵として使う場合は後続の加減算を範囲内に収める |
| `mod` | `998244353` |
| `dx,dy` | 4近傍の座標差。添字が対応する組を使う |
| `dx8,dy8` | 斜めを含む8近傍の座標差 |
| `rng` | 時刻で初期化する `mt19937_64`。再現したいときは `rng.seed(value)` |

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
auto grid = vec2(2, 3, -1);
static_assert(std::is_same_v<decltype(grid), vvl>);
assert(grid[1][2] == -1);
auto labels = vec2<string>(2, 3, "empty");
assert(labels[1][2] == "empty");
vl a={3,1,3}; assert(vec_sum(a)==7);
assert((compress(a)==vl{1,0,1}));
assert(ceil_div(-5,2)==-2 && floor_div(-5,2)==-3);
factorial(10); assert(nCr(5,2).val()==10);
assert(Pow2.size()==61 && Pow2[0]==1LL && Pow2[60]==1152921504606846976LL);
static_assert(popcount(0)==0 && popcount(13)==3);
static_assert(popcount(-1LL)==64 && popcount(LL(-1))==128);
static_assert(popcount((LL(1)<<100)|3)==3 && popcount(__uint128_t(1)<<127)==1);
graph g={{1},{2},{},{}};
assert((dijkstra(g,0)==vl{0,1,2,dijkstra_inf}));
assert((dijkstra(g,vl{0,2})==vl{0,1,0,dijkstra_inf}));
Graph wg={{{1,5},{2,20}},{{2,7}},{},{}};
assert((dijkstra(wg,0)==vl{0,5,12,dijkstra_inf}));
assert((dijkstra(wg,vl{0,2})==vl{0,5,0,dijkstra_inf}));
vl init={10,3,dijkstra_inf,dijkstra_inf};
assert((dijkstra_dist(g,init)==vl{10,3,4,dijkstra_inf}));
assert((dijkstra_dist(wg,init)==vl{10,3,10,dijkstra_inf}));
```

## メモリ

入力や補助表のサイズに依存。

## 使用例の確認状況

GNU C++23とACLで、掲載例のコンパイル・実行を確認しています。4種類のテンプレートで境界条件を検査し、通常の始点指定は Floyd–Warshall 法、初期距離指定は Bellman–Ford 法とランダムに比較します。

検証の際の準備:

- 共通定義を使い、mainに使用例を記入

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
