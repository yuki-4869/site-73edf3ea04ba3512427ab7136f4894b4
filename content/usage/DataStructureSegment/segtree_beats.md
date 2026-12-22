# 汎用 Segment Tree Beats

[説明書の目次](../index.md) · [コード](../../../DataStructureSegment/segtree_beats.cpp) · [確認対象の公開版](https://github.com/yuki-4869/Algorithm/blob/2cf14de6001ab88236281e33817f9af220ca072e/DataStructureSegment/segtree_beats.cpp)

**区間全体の情報から更新後の答えを確定できるときだけ、一括更新する**ための遅延セグメント木です。確定できないときは `mapping` が `fail=true` を返します。子への伝播と親の再計算は木が引き受けます。

基本テンプレート `code`・`codet`・`codecf` の `main` または `solve` より前に本体を貼ります。追加のヘッダーや専用版の Beats は不要です。初期化から動かせる [3 つの実装例](#使用例) はそれぞれ単独で関数内に貼れます。

| やりたいこと | 選び方 |
| --- | --- |
| 区間加算と区間和など、必ず一括更新できる | [通常の遅延セグ木](lazy_segtree_wrappers.md) |
| `chmin`・`chmax`・加算・代入と和や極値をすぐ使いたい | [専用版 SegBeats](segment_tree_beats.md) |
| 剰余・除算・平方根・ビット演算の専用実装を使いたい | [専用版の拡張](segment_tree_beats_extra.md) |
| 問題固有の集約や更新を定義したい。一括更新できない場合がある | このページの `segtree_beats` |

## 最初に覚えること

```cpp
using Seg=segtree_beats<S,op,e,F,mapping,composition,id>;
Seg seg(v);            // v は vector<S>。各要素を葉の状態に変換しておく
seg.apply(l,r,f);      // [l,r) に更新 f を適用
S ans=seg.prod(l,r);   // [l,r) の集約
```

宣言順は [ACL の lazy_segtree](https://atcoder.github.io/ac-library/production/document_ja/lazysegtree.html) と同じです。`S` に公開メンバ `bool fail=false;` を追加します。`F` には各要素に対する命令を持たせます。

| 定義 | 設計するときの問い |
| --- | --- |
| `S` | 答えに加え、まとめて更新できるかを何で判定するか |
| `S op(S a,S b)` | 左区間 `a` と右区間 `b` をこの順に連結した情報は何か |
| `S e()` | 空区間を表し、どちらから連結しても相手を変えない値は何か |
| `F` | 1 要素への更新をどんな固定長のデータで表すか |
| `S mapping(F f,S s)` | `s` から更新後の全メンバが決まるか。決まらないときは失敗を返す |
| `F composition(F f,F g)` | 先に `g`、次に `f` を適用する命令をどう 1 個にまとめるか |
| `F id()` | 何もしない命令は何か |

`op` は結合的であればよく、交換可能である必要はありません。`S` と `F` はコピーできる型を使います。`F` の比較演算子は不要です。テンプレート引数に関数名やキャプチャのないラムダを渡せます。

### fail にする基準

例えば区間の各要素を $a_i\gets\min(a_i,6)$ とし、和を求めます。`[8,8,2]` と `[8,5,5]` は、どちらも長さ 3、和 18、最大値 8 です。更新後の和は順に 14、16 です。同じ集約から 2 通りの結果が出るので、この情報だけで一括更新すると誤ります。

そこで「最大値の個数」と「最大値を除いた最大値」を追加します。これで最大値だけが動くケースを判別できます。各ノードで次の順に考えます。

1. **何も変わらない**なら、元の `s` をそのまま返す。
2. **すべてのメンバが更新できる**なら、更新済みの `s` を返す。
3. それ以外は `s.fail=true; return s;` とする。木が子に降りる。

選択に迷った場合、内部ノードで余分に失敗しても正しさは保てます。一方、誤った成功は検出できません。**葉では必ず成功**させます。`e()`、初期値、`set` の引数、`op` の結果は常に `fail=false` としてください。

### 失敗した更新の伝わり方

親の集約にはすでに更新 `g` が反映され、子には未反映とします。ここで新しい命令 `f` を与えます。

1. 最新の親の情報に対し `mapping(f,s)` を試します。
2. 未伝播の命令は `composition(f,g)` にまとめます。古い命令がなければ `f` をそのまま使います。
3. 成功なら集約を更新して停止します。失敗なら戻り値の `fail` 以外を捨て、合成済みの命令を左右の子に適用します。子でも失敗すれば同じ処理を繰り返します。
4. 両方の子が確定したら `op(左,右)` で親を作り直します。親の命令はもう保留されていません。

**失敗する更新も合成できる必要があります。** `mapping` の中で木を直接操作したり、`op` に失敗を処理させたりする必要はありません。正しく定義すれば、`get` や `prod` が失敗状態を返すことはありません。

## API と計算量

添字は 0 始まり、区間は半開区間 `[l,r)` です。$0\le n\le 2^{30}$ かつメモリに収まるサイズを使います。$0\le p<n$、$0\le l\le r\le n$ です。`max_right` の始点と `min_left` の終点には $0$ から $n$ までを指定できます。

$H=1+\lceil\log_2(\max(1,n))\rceil$、$K$ を**その操作中の遅延伝播も含めて** `mapping` が失敗した回数とします。各演算・コピー・述語が定数時間の場合です。

| 呼び出し | 戻り値と処理 | 時間 |
| --- | --- | --- |
| `Seg seg;` | 空の配列 | $O(1)$ |
| `Seg seg(int n)` | `e()` を $n$ 個並べる | $O(n+1)$ |
| `Seg seg(const vector<S>& v)` | `v` を葉として構築 | $O(n+1)$ |
| `seg.size()` / `seg.empty()` | `int` 要素数 / `bool` 空か | $O(1)$ |
| `seg.set(p,x)` | `void`、1 点を `S x` に上書き | $O(H+K)$ |
| `seg.get(p)` | `S`、1 点の現在値 | $O(H+K)$ |
| `seg.prod(l,r)` | `S`、左からの区間積。空なら `e()` | $O(H+K)$ |
| `seg.all_prod()` | `S`、全体の積。空なら `e()` | $O(1)$ |
| `seg.apply(p,f)` | `void`、1 点に `F f` を適用 | $O(H+K)$ |
| `seg.apply(l,r,f)` | `void`、区間の各点に `F f` を適用。空なら何もしない | $O(H+K)$ |
| `seg.max_right(l,g)` / `seg.max_right<g>(l)` | `int`、`g(seg.prod(l,r))` が真である最大の `r` | $O(H+K)$ |
| `seg.min_left(r,g)` / `seg.min_left<g>(r)` | `int`、`g(seg.prod(l,r))` が真である最小の `l` | $O(H+K)$ |

- `Seg seg(n)` の初期値は `e()` です。`e().len==0` のとき、長さ $n$ のゼロ列は `Seg seg(vector<S>(n,leaf(0)));` で作ります。
- `set` は葉の状態を直接入れ替えます。`apply` は現在値を使って更新します。例えば `5` を `7` に上げるには、`chmin` ではなく `set(p,leaf(7))` を使います。
- `g(e())` は真で、区間を伸ばすと真から偽に高々 1 回だけ変わる述語を使います。同じ入力に対して結果を変えないでください。キャプチャ付きラムダは第 2 引数に渡せます。
- `size`・`empty`・`all_prod` は `const` です。ほかの取得や探索は内部の保留命令を子へ伝えることがあります。
- 範囲外、葉での失敗、`g(e())==false` などの検出時にはメッセージを出さず停止します。演算のオーバーフローは呼び出し側で防ぎます。

## 使用例

3 例とも本体を貼った上で、使うコードブロックを 1 つ選んで `main` または `solve` に入れます。各例で `S`・`F` の意味が異なります。複数を一緒に試すときはそれぞれを `{ }` で囲んでください。

### 例1　区間 chmin と区間和・最大値・最大値の個数

区間内の各要素を上限 `cap` 以下に切り詰めます。`mx` は最大値、`second` は **`mx` より真に小さい値の最大値**、`cnt` は `mx` の個数です。例えば `[8,3,8,5]` なら `mx=8, second=5, cnt=2` です。

| 条件 | 処理 | 理由 |
| --- | --- | --- |
| `mx <= cap` | 変化なし | 全要素が上限以下 |
| `second < cap < mx` | 和から `(mx-cap)*cnt` を引き、`mx=cap` | 最大値だけが変わり、順位は保たれる |
| `cap <= second` かつ `cap < mx` | `fail=true` | 複数の値の変化や、同じ値への合流が起こる |

**等号が落とし穴です。** `cap==second` では和だけなら計算できますが、新しい最大値の個数や次の第 2 最大値まで確定できません。例えば `[6,3,6,5]` に上限 5 を適用すると、最大値の個数は 2 から 3 に変わり、第 2 最大値は 5 から 3 に変わります。

`LLONG_MIN` を「第 2 最大値なし」の番兵に使うため、配列の値と上限はこれより大きくします。和・差・積・更新途中の値も `ll` に収めます。上限を順に 2 回かけた結果は、小さい方の上限を 1 回かけた結果と同じです。

```cpp
struct S{
    ll sum,mx,second;
    int cnt;
    bool fail=false;
};
using F=ll;
auto e=[](){return S{0,LLONG_MIN,LLONG_MIN,0};};
auto leaf=[](ll x){return S{x,x,LLONG_MIN,1};};
auto op=[](S a,S b){
    if(a.mx<b.mx)swap(a,b);
    a.sum+=b.sum;
    if(a.mx==b.mx){
        a.cnt+=b.cnt;
        a.second=max(a.second,b.second);
    }else a.second=max(a.second,b.mx);
    return a;
};
auto mapping=[](F cap,S s){
    if(s.mx<=cap)return s;
    if(cap<=s.second){s.fail=true;return s;}
    s.sum-=(s.mx-cap)*s.cnt;
    s.mx=cap;
    return s;
};
auto composition=[](F f,F g){return min(f,g);};
auto id=[](){return LLONG_MAX;};
using Seg=segtree_beats<S,op,e,F,mapping,composition,id>;
vector<S> v;
for(ll x:vl{8,3,8,5})v.push_back(leaf(x));
Seg seg(v);
seg.apply(0,4,6);                     // [6,3,6,5]
assert(seg.all_prod().sum==20);
seg.apply(0,4,5);                     // [5,3,5,5]
assert(seg.prod(0,3).sum==13 && seg.all_prod().cnt==3);
auto ok=[](S s){return s.sum<=8;};
assert(seg.max_right(0,ok)==2 && seg.min_left(4,ok)==3);
seg.apply(1,2LL);                     // [5,2,5,5]
seg.set(3,leaf(7));                   // [5,2,5,7]
assert(seg.get(1).mx==2 && seg.all_prod().sum==19);
```

**2 回の更新を追う**

| 段階 | 根の状態 `(sum,mx,second,cnt)` | 子に渡す命令 |
| --- | --- | --- |
| 初期状態 | `(24,8,5,2)` | なし |
| 上限 6 | `(20,6,5,2)` | 根に 6 を保留。子の配列はまだ `[8,3]` と `[8,5]` |
| 上限 5 | `5==second` なので失敗 | `min(5,6)=5` を左右へ |
| 左右を更新 | 左は `[5,3]`、右はさらに葉に降りて `[5,5]` | 右では `5==second` で再度失敗 |
| 根を再計算 | `(18,5,3,3)` | なし |

このとき `max_right(0,ok)` は和が 8 以下の最長の接頭辞 `[0,2)` の右端 2 を返します。`min_left(4,ok)` は `[3,4)` の左端 3 を返します。和でこの探索をする例では全要素が非負という条件が必要です。負数を含む場合でも、例えば `s.mx<=limit` なら延長に対して単調です。

**計算量の根拠**　各ノード内にある異なる値の種類数を全部足します。初期値は各段で高々 $n$、全体で $O(nH)$ です。完全に覆われたノードで失敗すると、少なくとも最大値と第 2 最大値が同じ値になるので、種類数が 1 以上減ります。部分的に更新されるノードでは新たに上限値が加わるだけで、増加は 1 以下です。そのようなノードは各段に高々 2 個です。点代入も各祖先で増加は 1 以下です。親で成功した制限はその子でも成功するので、後の伝播に別の失敗は残りません。構築を含めた $q$ 操作の合計は $O((n+q)H)$ です。

### 例2　区間切り捨て除算・代入と区間和

非負整数列に対して `F{false,d}` で $a_i\gets\lfloor a_i/d\rfloor$、`F{true,x}` で $a_i\gets x$ を行います。$d\ge1$、$x\ge0$ とし、値と区間和は `ll` に収めます。

除算後に最小値と最大値の商が等しければ、その間にある全要素も同じ商です。例えば `[8,9]` を 2 で割った結果は一括で `[4,4]` と確定できます。`[8,9,14,15]` では商が 4 と 7 に分かれるため、左右で処理します。

**合成は順序が重要です。** 古い命令を `g`、新しい命令を `f` とすると、次の 3 通りで表現できます。

| `g` | `f` | `composition(f,g)` |
| --- | --- | --- |
| 任意 | 代入 $x$ | 代入 $x$ |
| 代入 $x$ | 除算 $d$ | 代入 $\lfloor x/d\rfloor$ |
| 除算 $a$ | 除算 $b$ | 除算 $ab$ |

最後の行は $\lfloor\lfloor x/a\rfloor/b\rfloor=\lfloor x/(ab)\rfloor$ によります。積は `LL` で計算します。積が `LLONG_MAX` を超えたら、許されたどの値も商が 0 になるので「0 を代入」に置き換えられます。

```cpp
struct S{
    ll sum,lo,hi;
    int len;
    bool fail=false;
};
struct F{bool assign;ll x;};
auto e=[](){return S{0,0,0,0};};
auto leaf=[](ll x){return S{x,x,x,1};};
auto op=[](S a,S b){
    if(!a.len)return b;
    if(!b.len)return a;
    return S{a.sum+b.sum,min(a.lo,b.lo),max(a.hi,b.hi),a.len+b.len};
};
auto mapping=[](F f,S s){
    if(!s.len||(!f.assign&&f.x==1))return s;
    ll y=f.assign?f.x:s.lo/f.x;
    if(!f.assign&&y!=s.hi/f.x){s.fail=true;return s;}
    return S{y*s.len,y,y,s.len};
};
auto composition=[](F f,F g){
    if(f.assign)return f;
    if(g.assign)return F{true,g.x/f.x};
    LL d=LL(g.x)*f.x;
    if(d>LLONG_MAX)return F{true,0};
    return F{false,ll(d)};
};
auto id=[](){return F{false,1};};
using Seg=segtree_beats<S,op,e,F,mapping,composition,id>;
vector<S> v;
for(ll x:vl{8,9,14,15})v.push_back(leaf(x));
Seg seg(v);
seg.apply(0,4,F{false,2});         // [4,4,7,7]
assert(seg.all_prod().sum==22);
seg.apply(0,4,F{true,17});
seg.apply(0,4,F{false,3});         // [5,5,5,5]
assert(seg.prod(1,3).sum==10);
seg.apply(1,3,F{true,20});         // [5,20,20,5]
seg.apply(0,4,F{false,4});         // [1,5,5,1]
assert(seg.all_prod().sum==12 && seg.get(2).lo==5);
```

17 を代入して 3 で割ると、子に渡すのは 5 の代入です。合成を逆にすると 17 の代入になってしまいます。`all_prod()` は根の正しい結果だけを返すので、**更新を重ねてから部分区間を読む**と、合成順のミスを見つけやすくなります。

**計算量の根拠**　値の上限を $V$ とします。全要素が同じノードのポテンシャルを 0、それ以外を最大値のビット長とします。失敗が起きるのは $d\ge2$ で商が複数あるときです。このノードの最大値は少なくとも半減し、ポテンシャルは 1 以上減ります。代入で全体を覆うと 0 になり、増加する可能性があるのは部分的に覆うノードだけです。1 操作で増える量は $O(H\log(V+2))$ 以下です。親で商が 1 種類なら子でも 1 種類なので、伝播で追加の失敗は起きません。合計は $O((n+qH)\log(V+2))$ です。

### 例3　区間 AND・OR と各要素の popcount の最大値

64 ビット符号なし整数列で、`And(mask)` は各要素のビット積、`Or(mask)` はビット和を取る命令です。求める値は $\max_{l\le i<r}\operatorname{popcount}(a_i)$ です。例えば `[1,2]` の答えは 1 です。区間 OR の `3` に対して `popcount` を取ると 2 になるので、両者を区別します。

`both` は区間 AND、`either` は区間 OR、`best` は各要素の 1 の個数の最大値です。空区間の `best` は `-1` とします。

| ある桁の状態 | `both` | `either` | `both ^ either` |
| --- | --- | --- | --- |
| 全員 0 | 0 | 0 | 0 |
| 全員 1 | 1 | 1 | 0 |
| 0 と 1 が混在 | 0 | 1 | 1 |

1 要素への命令を `(x & keep) | one` と表し、`keep & one == 0` を保ちます。`~keep` が固定する桁です。この中に混在する桁があると要素ごとに 1 の個数の増減が違う可能性があるので、子に降ります。

逆に固定する桁が全員同じなら、全員の 1 の個数が同じだけ変わります。その差は更新前後の `both` の 1 の個数の差から計算できます。`best` にその差を足せばよく、64 桁分のカウンタは要りません。

```cpp
using U=unsigned long long;
struct S{
    U both,either;
    int best;
    bool fail=false;
};
struct F{U keep,one;};
auto e=[](){return S{~U(0),0,-1};};
auto leaf=[](U x){return S{x,x,popcount(x)};};
auto op=[](S a,S b){
    return S{a.both&b.both,a.either|b.either,max(a.best,b.best)};
};
auto mapping=[](F f,S s){
    if(s.best<0)return s;
    if((s.both^s.either)&~f.keep){s.fail=true;return s;}
    U b=(s.both&f.keep)|f.one;
    s.best+=popcount(b)-popcount(s.both);
    s.both=b;
    s.either=(s.either&f.keep)|f.one;
    return s;
};
auto composition=[](F f,F g){
    return F{g.keep&f.keep,(g.one&f.keep)|f.one};
};
auto id=[](){return F{~U(0),0};};
auto And=[](U mask){return F{mask,0};};
auto Or=[](U mask){return F{~mask,mask};};
using Seg=segtree_beats<S,op,e,F,mapping,composition,id>;
vector<S> v;
for(U x:{1ULL,3ULL,4ULL,6ULL})v.push_back(leaf(x));
Seg seg(v);
seg.apply(0,4,Or(2));              // [3,3,6,6]
seg.apply(0,4,And(5));             // [1,1,4,4]
assert(seg.all_prod().best==1);
seg.apply(0,4,Or(8));              // [9,9,12,12]
assert(seg.prod(1,3).best==2 && seg.get(2).both==12);
seg.apply(0,4,And(~8ULL));         // [1,1,4,4]
assert(seg.get(0).both==1 && seg.all_prod().best==1);
```

`g` の後に `f` を適用すると、入力の桁がそのまま残るのは両方が保持した場合だけです。1 に固定されるのは「`g` が 1 にして `f` が保持した桁」または「`f` が 1 にした桁」です。ここから `composition` の式が得られます。`F{0,x}` は全桁を固定するので代入にも使えます。

**計算量の根拠**　各ノードで混在している桁数の総和を考えます。ビット幅を $B$ とすると初期値は $O(nB)$ です。完全に覆われたノードで失敗すれば、混在していた桁が少なくとも 1 個固定されます。ほかの桁が新たに混在することはありません。部分的に覆われたノードでは最大 $B$ 個増えます。親で全員同じだった桁は子でも同じです。合計は $O((n+qH)B)$ で、この例では $B=64$ です。

## 自分の問題に合わせて変える

### chmin 後の二乗和も欲しい

例 1 の `S` に `LL sq=0;` を末尾に追加します。`e()` の二乗和は 0 のままで、実装を変更する場所は次の 3 つです。

```cpp
// leaf を置き換える
auto leaf=[](ll x){return S{x,x,LLONG_MIN,1,false,LL(x)*x};};

// op の a.sum+=b.sum; の直後に追加する
a.sq+=b.sq;

// mapping の成功時、s.mx=cap; より前に追加する
s.sq+=(LL(cap)*cap-LL(s.mx)*s.mx)*s.cnt;
```

最大値だった `cnt` 個だけが変わるので、失敗条件は同じです。`[8,3,8,5]` から順に上限 6、5 を適用すると二乗和は 162、106、84 になります。`seg.prod(l,r).sq` で取り出せます。乗算の前に型を広げ、二乗和や積が `LL` に収まるようにします。

### chmax にしたい

例 1 の最大値・第 2 最大値を最小値・第 2 最小値に取り替えます。下限 `floor_value` が最小値以下なら変更なし、第 2 最小値より真に小さければ最小値だけを引き上げます。合成は `max`、命令の単位元は `LLONG_MIN` です。第 2 最小値なしを `LLONG_MAX` と表す場合は、その値を入力と下限に使わないでください。

`chmin` と `chmax` の両方を使うなら、片方の更新で反対側の第 2 極値も変わり得ます。例えば `[1,5,5]` の上限を 3 にすると第 2 最小値も 3 になります。加算や代入も必要であれば [SegBeats](segment_tree_beats.md) をそのまま使えます。

### これだけでは高速にならない例

- **XOR と popcount の最大値**。例 3 と同じ発想で、混在する桁を反転するときに必ず失敗させるとします。`[0,1,0,1,...]` の長さを 2 のべき乗とし、全区間に XOR 1 を繰り返すと、どの内部ノードでも毎回その桁が混在します。毎回すべての葉に降り、1 回 $\Theta(n)$ です。失敗によって何が減るかを確認します。
- **区間剰余**。除算の合成則は使えません。例えば `(8%5)%3` は 0、`8%3` は 2 です。除数を小さい方だけにまとめると誤ります。最大値で打ち切り、必要な箇所だけ葉を更新する [SegMod](segment_tree_beats_extra.md) も選べます。
- **成功なのに空情報にしてしまう**。変更がない場合は入力の `s` を返します。`e()` を返すと、区間の和や長さまで消えてしまいます。

## 失敗回数とメモリの見積もり

通常の区間分解・境界伝播・左右探索が訪れるノード数は $O(H)$ です。失敗したノードでは追加で左右の子に 1 回ずつ命令を渡し、親を 1 回再計算します。子での再失敗も $K$ に含めると、合計は $O(H+K)$ です。**汎用版に共通する償却対数時間の保証はありません。**

上の 3 例では、親で成功した更新を子にもまとめて適用できます。保留命令を合成してもこの性質が保たれます。例えば `chmin` では最も小さい上限だけが残り、除算では再度商を取っても等しい値は等しいままです。ビット操作では混在を新たに作らず、成功した命令列で固定する桁は最初から一様です。したがってこの 3 例の取得・左右探索は $O(H)$ です。

一般の `mapping` では、親で成功した更新が子では失敗する設計も可能です。例えば「長さ 8 の区間では加算を一括処理するが、長さ 4 と 2 では常に失敗させる」と、全体への加算は成功しても、その後の `get` で子を再分割します。失敗回数を見積もるときは **更新時だけでなく、あとから保留命令を渡すとき** も含めます。

$P$ を $\max(1,n)$ 以上の最小の 2 のべき乗とすると、主な配列は `S` が $2P$ 個、`F` と `unsigned char` が各 $P$ 個です。例えば $n=200000$、`sizeof(S)==32`、`sizeof(F)==8` なら約 18.25 MiB です。入力配列や動的に確保したメンバは別です。失敗時の再帰の深さは $O(H)$ です。

## 提出前の確認

1. `op(e(),x)` と `op(x,e())` がともに `x` か。空区間、長さ 1、長さが 2 のべき乗でない場合を試します。
2. `mapping` が成功したとき、葉を更新してから集約した結果と**全メンバ**が一致するか。和が合っても第 2 極値や個数がずれていれば次で壊れます。
3. 各葉で `mapping(composition(f,g),x)` と `mapping(f,mapping(g,x))` が一致するか。代入と除算など、順序で結果が変わる命令を選びます。
4. 同じ区間を連続更新した直後、全体だけでなく一部分を読んでみます。合成済みの命令を初めて子へ渡す場所で不具合を見つけられます。
5. 同じ箇所で何度も失敗する入力を作り、減少量と、次の更新で増える量の両方を数えます。

## 確認結果

掲載した 3 つの実装例を C++23 でコンパイル・実行し、各例で 20 万操作を配列上の愚直解と比較しました。`tests/segtree_beats_test.cpp` では小規模配列の区間 `chmin`、20 万要素、順序に依存する文字列の連結と写像の合成、伝播中の再失敗、左右探索、異常入力での停止を検証しています。
