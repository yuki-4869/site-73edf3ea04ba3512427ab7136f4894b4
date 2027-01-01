# 部分集合和（半分全列挙・個数指定・復元）

[説明書の目次](../index.md) · [実装](../../../Search/subset_sum_mitm.cpp)

「40個の品物からちょうど10個選び、総額が予算以下になる選び方は何通りか」「上限以下で最大の和を作るにはどの要素を選べばよいか」を求めます。負数や大きな整数も扱えます。**選ぶ個数は構築時に固定するか、自由にできます。**

| 入力と目的 | 使うライブラリ |
| --- | --- |
| 非負整数で、上限までの到達可否を何度も調べたい | [ビット集合DP](subset_sum_bitset.md) |
| 非負整数で、上限までの各和の通り数を剰余で一括計算したい | [母関数による数え上げ](../FPSandPolynomial/subset_sum_count.md) |
| 要素数が少なく、負数・個数指定・範囲内の正確な通り数・最適解の復元が必要 | `SubsetSumMITM` |

## 前提・制約

- `a` は長さ $N$ の `vl` です。$0\le N\le 62$ とし、値は `ll` の全範囲を使えます。
- 0-indexedの各添字を高々1回選びます。値が同じでも添字が違えば別の選び方です。個数自由の場合と0個を指定した場合には、空集合も和0の1通りに数えます。
- 和と問い合わせの境界は `LL`（`__int128`）です。通り数は最大 $2^{62}$ なので、剰余を取らず `ll` で返します。
- **実用上の目安は40要素前後です。** 和の大きさに依存しない一方、必要な時間と領域は最悪で要素数に対して指数的に増えます。$N=40$ で各半分の和がすべて異なると、左右合わせて $2^{21}$ 項です。1項32バイトの環境では項の保存だけで64 MiBになり、構築中はマージ用の領域も必要です。
- 長さ・指定個数・区間の順序が制約に反すると、メッセージを出さずに停止します。

## 構築方法

[共通設定](../common.md) に従い、基本テンプレートの型定義の後、`main` の外に実装を貼り付けます。`ll`、`LL`、`vl` を使います。追加のヘッダーや他のライブラリは不要です。

```cpp
explicit SubsetSumMITM(const vl& a,ll k=-1);
```

- `SubsetSumMITM ss(a);` または `k=-1` で、選ぶ個数を自由にします。
- `SubsetSumMITM ss(a,k);` で $0\le k\le N$ を指定すると、**ちょうど** $k$ 個選ぶ場合だけを扱います。`k=0` なら空集合、`k=N` なら全要素を選ぶ1通りです。
- 入力列を変更せず、構築後に参照を保持しません。和の上限を決める必要はありません。同じ個数条件で境界を変えて何度でも問い合わせられます。

**計算量**　$M=2^{\lceil N/2\rceil}$ とすると、構築は時間・領域ともに $O(M)$ です。

以下では左右の列に残った項数の合計を $D$ とします。個数自由のときは和ごと、個数指定のときは選んだ個数と和の組ごとに1項です。$D\le 2^{\lfloor N/2\rfloor}+2^{\lceil N/2\rceil}$ です。各問い合わせではこの列を走査します。復元する添字数を $K$ とし、解がないときは $K=0$ とします。

## count・count_le・count_range

```cpp
ll count(LL x) const;
ll count_le(LL x) const;
ll count_range(LL l,LL r) const;
```

選んだ要素の和を $s$ として、次の条件を満たす添字集合の個数を返します。条件を満たす集合がなければ0です。

| 呼び出し | 数える範囲 |
| --- | --- |
| `ss.count(x)` | $s=x$ |
| `ss.count_le(x)` | $s\le x$ |
| `ss.count_range(l,r)` | $l\le s<r$。`l<=r` が必要で、`l==r` なら0 |

**計算量**　それぞれ時間 $O(D)$、追加領域 $O(1)$ です。

## max_le・min_ge

```cpp
optional<pair<LL,vl>> max_le(LL x) const;
optional<pair<LL,vl>> min_ge(LL x) const;
```

`max_le(x)` は $x$ 以下で最大の和、`min_ge(x)` は $x$ 以上で最小の和を求めます。どちらも境界 $x$ を含みます。返り値の `first` がその和、`second` がそれを作る元の添字列です。添字は昇順で、最適解が複数あるときはそのうち1つを返します。条件を満たす和がなければ `nullopt` です。

**計算量**　それぞれ時間 $O(D+K)$、返り値を除く追加領域 $O(1)$、返り値の添字列は $O(K)$ です。

## restore

```cpp
optional<vl> restore(LL x) const;
```

和がちょうど $x$ になる添字列を1つ昇順で返します。作れなければ `nullopt` です。解の存在だけを調べるなら `ss.count(x)>0` も使えます。

**計算量**　時間 $O(D+K)$、返り値を除く追加領域 $O(1)$、返り値の添字列は $O(K)$ です。

## nullopt の扱い

有効な解が空集合の場合にも `optional` は値を持ちます。`if (ans)` で解の有無を確認してから中身を参照します。負の和も答えになるため、`-1` を解なしの印には使いません。

```cpp
SubsetSumMITM ss(vl{2,5});
auto ans=ss.max_le(1);
assert(ans && ans->first==0 && ans->second.empty());
assert(!ss.max_le(-1) && !ss.min_ge(8));
assert(!ss.restore(4));
auto ids=ss.restore(0);
assert(ids && ids->empty());
```

<!-- optional-reference -->

## 使用例

### 負数と重複を含む列からちょうど2個選ぶ

```cpp
vl a={-4,3,3,8};
SubsetSumMITM ss(a,2);
assert(ss.count(-1)==2);
assert(ss.count_le(5)==3);
assert(ss.count_range(-1,6)==3);
auto lo=ss.max_le(5),hi=ss.min_ge(5);
assert(lo && lo->first==4 && (lo->second==vl{0,3}));
assert(hi && hi->first==6 && (hi->second==vl{1,2}));
assert(!ss.restore(5));
assert((ss.restore(6)==vl{1,2}));
```

6通りの和を小さい順に並べると $-1,-1,4,6,11,11$ です。$-1$ を作る添字の組は $(0,1)$ と $(0,2)$ です。半開区間 `[-1,6)` には和6を含めません。

### 予算以下で最大の和を作る

```cpp
vl a={2,3,5,7,11};
SubsetSumMITM ss(a);
auto ans=ss.max_le(17);
assert(ans);
auto& [total,ids]=*ans;
LL sum=0;
for(ll i:ids)sum+=a[i];
assert(total==17 && sum==total);
```

### 64ビットに収まらない和を指定する

```cpp
ll x=LLONG_MAX;
SubsetSumMITM ss(vl{x,x,-1},2);
LL target=LL(x)+x;
assert(ss.count(target)==1);
assert((ss.restore(target)==vl{0,1}));
```

`ll` 同士を足してから `LL` に代入すると、加算の時点であふれます。先に一方を `LL` へ変換します。

## 計算方法

列をほぼ同じ長さの左右に分けます。各半分で、要素を1個読むごとに「選ばなかった和の列」と「選んだのでその値を足した和の列」をマージします。負数を足しても列内の順序は変わりません。同じ和が出たら通り数を足し、復元用に添字のビットマスクを1つ残します。処理した要素が $i$ 個なら項数は高々 $2^i$ なので、長さ $h$ の半分を処理する時間は $O(1+2+\cdots+2^h)=O(2^h)$ です。

ちょうど $k$ 個選ぶときは、選んだ個数ごとに列を分けます。左で $t$ 個選んだ列は、右で $k-t$ 個選んだ列だけと組み合わせます。残りをすべて選んでも $k$ 個に届かない場合は、その列を途中で破棄します。

例えば `count_le(x)` では、左の和 $u$ を大きい順に見ます。右の和 $v$ のうち $u+v\le x$ を満たす範囲は、右の列の先頭から始まり、$u$ が小さくなるほど広がります。右端を前に進めながら範囲内の通り数を足し、左の通り数を掛けて答えに加えます。左右の各項を高々1回ずつ見るので $O(D)$ です。

`max_le(x)` ではこの範囲の末尾が候補です。`min_ge(x)` では $u+v<x$ の範囲を求め、その直後を候補にします。最適な組の左右のマスクを合わせると、元の添字を復元できます。

## 練習問題

- [AtCoder ABC184 F — Programming Contest](https://atcoder.jp/contests/abc184/tasks/abc184_f) は個数自由で `max_le(T)` を使います。
- [競プロ典型90問 051 — Typical Shop](https://atcoder.jp/contests/typical90/tasks/typical90_ay) は `SubsetSumMITM ss(a,K);` として `ss.count_le(P)` を使います。
