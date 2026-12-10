# 包除原理の公式集

「全種類を使う」「空の行・列がない」「禁止された配置を避ける」ときは、違反をいくつか同時に課した場合の数を求めます。違反集合を列挙する代わりに、空行の本数、集合の共通部分、最小公倍数などで項をまとめられることがあります。

| 問題の形 | 使う式 |
| --- | --- |
| 全ての行・列に黒マスがある | [空行と空列の包除](#grid-cover) |
| ちょうど $K$ 条件を満たす | [二項反転](#exact-events) |
| 全種類を使う | [全射・第二種スターリング数](#surjections) |
| 箱ごとに個数の上限がある | [上限制約つきの重複組合せ](#bounded-sums) |
| 順列の固定点や禁止位置を調べる | [固定点](#derangements)・[ルーク数](#rook) |
| 割り切れるもの・最大公約数・ANDを数える | [約数上の反転](#divisibility)・[ビット集合上の反転](#masks) |

$\binom nk$ は $n\ge 0$ に対し、$k<0$ または $k>n$ なら $0$。選択肢が空の場合も空配置を1通りとし、式では $0^0=1$ とします。

## 基本形

### 和集合・どれも起きない・重み付き

対象の全体を $\Omega$、条件を満たす集合を $A_1,\dots,A_m$ とします。$F(S)=|\bigcap_{i\in S} A_i|$、$F(\varnothing)=|\Omega|$ と置くと、

$$
\begin{aligned}
\left|\bigcup_i A_i\right| &= \sum_{\varnothing\ne S\subseteq[m]}(-1)^{|S|+1}F(S),\\
\left|\Omega\setminus\bigcup_i A_i\right| &= \sum_{S\subseteq[m]}(-1)^{|S|}F(S).
\end{aligned}
$$

ある対象に違反が $t$ 個あれば、後者での寄与は $\sum_{j=0}^t(-1)^j\binom tj=(1-1)^t$。$t=0$ の対象だけが残ります。個数を重みの総和や確率に置き換えても同じ式です。条件同士の独立性は不要です。

<a id="exact-events"></a>

### ちょうど K 条件・少なくとも K 条件

$B_j=\sum_{|S|=j}F(S)$、$E_k$ をちょうど $k$ 条件を満たす対象数とします。条件を $t$ 個満たす対象は $B_j$ で $\binom tj$ 回数えられます。

$$
B_j=\sum_{t=j}^m \binom tj E_t,\qquad
E_k=\sum_{j=k}^m(-1)^{j-k}\binom jk B_j.
$$

$k\ge 1$ なら、少なくとも $k$ 条件を満たす数は

$$
\sum_{t=k}^m E_t=\sum_{j=k}^m (-1)^{j-k}\binom{j-1}{k-1}B_j.
$$

$E_k$ の式を $k$ 以上で足し、交代二項和をまとめます。$k=0$ なら答えは $B_0$。$B_j$ がすべて分かれば、全 $E_k$ は二重ループで $O(m^2)$。階乗と逆階乗を使える法では、$E_k\,k!=\sum_{j\ge k}(j!B_j)(-1)^{j-k}/(j-k)!$ を、片方の列を反転した畳み込みで計算できます。素数法 $p$ なら $m<p$ が必要です。[形式的冪級数](../FPSandPolynomial/fps.md)

## グリッド

<a id="grid-cover"></a>

### 全行・全列に少なくとも1個の黒マス

各マスを白黒のどちらかで塗ります。違反は「この行が全白」「この列が全白」。$i$ 行と $j$ 列を全白に固定すると、自由なマスは $(H-i)(W-j)$ 個です。

$$
\begin{aligned}
&\sum_{i=0}^{H}\sum_{j=0}^{W}
(-1)^{i+j}\binom Hi\binom Wj\,2^{(H-i)(W-j)}\\
&\qquad=\sum_{i=0}^{H}(-1)^i\binom Hi\bigl(2^{H-i}-1\bigr)^W.
\end{aligned}
$$

右辺は、残った $H-i$ 行の中から、各列が空でない黒マス集合を独立に選ぶ数です。転置して和の項数を $\min(H,W)+1$ にできます。$2^h$ を前計算し、二項係数を定数時間で求められるなら、前計算後は $O(\min(H,W)\log(\max(H,W)+1))$ 時間です（$H,W\ge1$）。$2\times2$ なら $3^2-2\cdot1^2=7$ 通りです。

### 黒マスがちょうど K 個

自由なマスからちょうど $K$ 個選びます。$K$ の制約によって列ごとの選択が結びつくので、列を独立に数える場合は生成関数を使います。

$$
\begin{aligned}
&\sum_{i=0}^{H}\sum_{j=0}^{W}
(-1)^{i+j}\binom Hi\binom Wj\binom{(H-i)(W-j)}{K}\\
&\qquad=[z^K]\sum_{i=0}^{H}(-1)^i\binom Hi
  \bigl((1+z)^{H-i}-1\bigr)^W.
\end{aligned}
$$

二重和には $(H+1)(W+1)$ 項あります。階乗を使うなら、上側に現れ得る $HW$ まで前計算します。$H,W>0$ で $K<\max(H,W)$ または $K>HW$ なら0。$2\times2$ では $K=2,3,4$ の答えがそれぞれ $2,4,1$ です。

### 黒マスを置ける場所が限られる

置けるマスの集合を $P$ とし、空に固定する行集合 $R$、列集合 $C$ に対して $m(R,C)=|\{(r,c)\in P:r\notin R,\ c\notin C\}|$ と置きます。和の項は $(-1)^{|R|+|C|}2^{m(R,C)}$。黒マスの個数も固定するなら $2^{m(R,C)}$ を $\binom{m(R,C)}K$ に替えます。

個数が自由なら、列ごとの許可行集合 $P_c$ を使い、

$$
\sum_{R\subseteq[H]}(-1)^{|R|}
\prod_{c=1}^{W}\left(2^{|P_c\setminus R|}-1\right).
$$

前計算した $2^h$ と1ワードのビットマスクを使うと、行集合あたり $O(W)$。転置し、小さい側の集合を列挙します。

### 非空行・非空列の本数を固定する

全マスが使用可能で、非空行をちょうど $r$ 本、非空列をちょうど $c$ 本にします。その本数を実現する部分グリッドは黒マス集合から一意に決まります。

$$
\binom Hr\binom Wc\,A(r,c).
$$

$A(r,c)$ は $r\times c$ の全行・全列が非空となる数です。黒マスも $K$ 個に固定するときは、同じ $A$ に $K$ 固定版を使います。$A(0,0)=1$、一方の辺だけが0なら $A=0$ です。

### 外接長方形が指定の高さ・幅になる

$H\times W$ から $K\ge 1$ マスを選び、最小外接長方形を $h\times w$ にします。固定した候補の最上・最下行と最左・最右列がそれぞれ非空なら成立します。$h=1$ のとき上下は同じ1本、$w=1$ のとき左右は同じ1本です。

$$
\begin{gathered}
(H-h+1)(W-w+1)
\sum_{i=0}^{u}\sum_{j=0}^{v}
(-1)^{i+j}\binom ui\binom vj\binom{(h-i)(w-j)}K,\\
u=\min(2,h),\qquad v=\min(2,w).
\end{gathered}
$$

固定した高さ・幅あたり最大9項。面積の期待値なら各 $(h,w)$ の個数に $hw$ を掛け、全配置数 $\binom{HW}K$ で割ります。[ABC297 F — Minimum Bounding Box 2](https://atcoder.jp/contests/abc297/tasks/abc297_f)

### 全行・全列に種類のある駒を合計 K 個置く

各マスには高々1個とします。駒 $K$ 個をすべて区別するなら、黒マス $K$ 個の答えに $K!$ を掛けます。色だけで駒を区別し、色 $i$ の個数が $k_i$、$\sum_i k_i=K$ なら掛ける数は多項係数 $\binom{K}{k_1,\ldots,k_s}$ です。

## 文字列・箱・頻度

<a id="surjections"></a>

### 全射・全種類を使う・空箱なし

区別できる $n$ 要素を区別できる $m$ 箱に入れ、各箱を非空にします。長さ $n$ の文字列で、指定した $m$ 文字をすべて使う数も同じです。

$$
\operatorname{Surj}(n,m)=\sum_{i=0}^m(-1)^i\binom mi(m-i)^n
=m!\,S(n,m).
$$

$i$ 箱を空に固定したとき、各要素の行き先は $m-i$ 通り。第二種スターリング数 $S(n,m)$ は、要素を名前のない非空な $m$ グループに分ける数です。$M$ 箱のうちちょうど $m$ 箱を使うなら $\binom Mm\operatorname{Surj}(n,m)$。[第二種スターリング数](stirling_second.md)

### 各種類が少なくとも指定回数出る

区別できる $n$ 要素を $m$ 箱に入れ、箱 $i$ の要素数が $\ell_i$ 以上となる数です。サイズ $t$ の箱への振り分けには $1/t!$ が対応します。

$$
n![z^n]\prod_{i=1}^{m}\left(e^z-\sum_{t=0}^{\ell_i-1}\frac{z^t}{t!}\right).
$$

括弧内で禁止された小さい個数を引き、全箱について積を取ります。各箱に上限 $u_i$ もあるなら因子を $\sum_{t=\ell_i}^{u_i}z^t/t!$ にします。素数法で階乗を割る実装では、使用する次数 $n$ を法未満にします。

### 少なくとも1台の装置で打てる文字列

装置 $i$ が使える文字集合を $C_i$ とします。装置1台を選んで打てる長さ $L$ の異なる文字列の数は、

$$
\sum_{\varnothing\ne S\subseteq[m]}(-1)^{|S|+1}
\left|\bigcap_{i\in S}C_i\right|^L.
$$

文字ごとに装置を選べる設定なら、使える文字は $\bigcup_i C_i$ です。英小文字なら各 $C_i$ を26ビットで持ち、部分集合の共通部分をANDで更新できます。[ABC246 F — typewriter](https://atcoder.jp/contests/abc246/tasks/abc246_f)

### 隣り合う文字が異なり、全種類を使う

長さ $n\ge1$、文字が $m$ 種類あるとします。残り $q\ge1$ 種類から隣接文字が異なる列を作る数は $q(q-1)^{n-1}$。$q=0$ の項は0です。

$$
\sum_{i=0}^m(-1)^i\binom mi(m-i)(m-i-1)^{n-1}.
$$

一般のグラフについて、指定した $m$ 色を全部使う適正彩色の数も、$q$ 色で彩色する数 $P_G(q)$ を使って $\sum_i(-1)^i\binom mi P_G(m-i)$ と書けます。

<a id="bounded-sums"></a>

### 上限つき整数和・有界ナップサックの個数

$\sum_{i=1}^m x_i=s$、$\ell_i\le x_i\le u_i$ の整数解を数えます。$m\ge1$、$\ell_i\le u_i$ とし、$T=s-\sum_i\ell_i$、$a_i=u_i-\ell_i+1$ と置きます。

$$
\sum_{S\subseteq[m]}(-1)^{|S|}
  \binom{T-\sum_{i\in S}a_i+m-1}{m-1}.
$$

$T-\sum a_i<0$ の項は0。違反 $x_i-\ell_i\ge a_i$ を指定するごとに、その変数から $a_i$ を引いて重複組合せに戻します。共通上限 $0\le x_i\le u$ で $s\ge0$ なら、

$$
\sum_{j=0}^{\min(m,\lfloor s/(u+1)\rfloor)}
  (-1)^j\binom mj\binom{s-j(u+1)+m-1}{m-1}.
$$

上限以下の和をまとめて数えるなら、残りを吸収する非負変数を1個加え、重複組合せを表す右側の二項係数の上下を1ずつ増やします。重み付きの和 $\sum_i w_i x_i$ と $0\le x_i\le u_i$ なら、$\prod_i(1+z^{w_i}+\cdots+z^{u_iw_i})$ の係数を取り、各因子の分子を $1-z^{(u_i+1)w_i}$ として展開できます。$w_i>0$ を仮定します。[重複組合せ](binomial_coefficient_formulas.md#stars-bars)

## 順列・配置

<a id="derangements"></a>

### 完全順列と、固定点がちょうど K 個の順列

$D_n$ を固定点のない $n$ 要素の順列の数とします。位置を $j$ 個固定すると、残りは自由に並べ替えられます。

$$
D_n=\sum_{j=0}^n(-1)^j\binom nj(n-j)!,\qquad
\#\{\text{固定点が }k\text{ 個}\}=\binom nkD_{n-k}.
$$

後者は $0\le k\le n$ の場合です。特定の $m\le n$ 個の位置でだけ固定点を禁止するなら、第一式の $\binom nj$ を $\binom mj$ に替えて $j=0,\ldots,m$ で足します。$D_0=1,\ D_1=0$、$n\ge2$ では $D_n=(n-1)(D_{n-1}+D_{n-2})$ でも全項を $O(n)$ で計算できます。

<a id="rook"></a>

### 順列の禁止位置とルーク多項式

禁止マス $(i,j)$ は $\pi(i)=j$ を禁止する意味です。同時に満たせる禁止割当は、行も列も重複しない集合に限られます。禁止マス上に互いに攻撃しないルークを $k$ 個置く数を $r_k$ とすると、

$$
\sum_{k=0}^n(-1)^k r_k(n-k)!.
$$

禁止割当をちょうど $t$ 個ふむ順列を数えるには、$B_k=r_k(n-k)!$ として[二項反転](#exact-events)を使います。禁止マスを互いに行・列を共有しないブロックに分けられるとき、そのルーク多項式 $\sum_k r_k z^k$ はブロックごとの積です。

### 指定のペアが隣接しない並べ替え

互いに要素を共有しない $m$ ペアがあり、$n$ 個の相異なる要素を一列に並べます。各ペアは隣接禁止で、どちら向きも禁止します。

$$
\sum_{j=0}^{m}(-1)^j\binom mj\,2^j(n-j)!.
$$

隣接させる $j$ ペアをブロックにまとめ、各ブロックの中で2方向を選びます。ペアが要素を共有する場合は、選んだ隣接辺がパスの集まりであるときに同時に満たせます。その場合は、辺が1本以上のパスの本数を $c$ として $2^c(n-j)!$ です。

## 数値・ビット集合上の包除

<a id="divisibility"></a>

### いずれかで割り切れる・どれでも割り切れない

$1,\dots,N$ のうち、正整数 $a_1,\dots,a_m$ の少なくとも1つで割り切れる数を求めます。

$$
\sum_{\varnothing\ne S\subseteq[m]}(-1)^{|S|+1}
\left\lfloor\frac{N}{\operatorname{lcm}_{i\in S}a_i}\right\rfloor.
$$

どれでも割り切れない数は $N$ から引きます。和集合だけを求めるなら、重複を除き、他の $a_i$ の倍数である候補を除外できます。最小公倍数 $b$ の更新前に $b/\gcd(b,a)>\lfloor N/a\rfloor$ を判定すると、積のオーバーフローと寄与0の枝を避けられます。

### 互いに素・最大公約数がぴったり g

$\mu$ をメビウス関数とします。$m\ge1$ に対し、区間 $[1,N]$ で $m$ と互いに素な整数の個数は、

$$
\sum_{d\mid m}\mu(d)\left\lfloor\frac Nd\right\rfloor.
$$

各要素が $1,\dots,N$ から選ばれる長さ $k\ge1$ の順序付き列で、最大公約数がちょうど $g\ge1$ の数は、

$$
\sum_{d=1}^{\lfloor N/g\rfloor}
  \mu(d)\left\lfloor\frac{N}{gd}\right\rfloor^k.
$$

各要素を $g$ で割り、$d$ が全要素を割る場合の数を反転します。順序を区別せず、相異なる $k$ 要素を選ぶ場合はべき乗を $\binom{\lfloor N/(gd)\rfloor}{k}$ に替えます。[約数・倍数変換](../MathNumberTheory/divisor_multiple_transforms.md)

<a id="masks"></a>

### 部分集合の OR・AND をぴったり一致させる

入力を $B$ ビットの非負整数列とします。$c_{\subseteq}(T)$ を $T$ の部分マスクである要素数、$c_{\supseteq}(T)$ を $T$ の上位マスクである要素数とします。添字で部分集合を選び、同じ値の別要素は区別します。

$$
\begin{aligned}
\#(\operatorname{OR}=M)&=\sum_{T\subseteq M}
   (-1)^{|M|-|T|}2^{c_{\subseteq}(T)},\\
\#(\operatorname{AND}=M)&=\sum_{T\supseteq M}
   (-1)^{|T|-|M|}2^{c_{\supseteq}(T)}.
\end{aligned}
$$

$|T|$ は立っているビット数。空集合の OR は0、ANDは全ビット1とし、空集合を数えないならそのマスクの答えから1を引きます。サイズ $K$ に固定する場合は $2^c$ を $\binom cK$ に置き換えます。全マスクの答えはゼータ変換とメビウス変換で $O(N+B2^B)$ 時間です。[ビットマスク変換](../FPSandPolynomial/bitmask_transforms.md)

## 式を実装に落とすとき

- 項が選んだ条件数だけで決まれば、$\binom mj$ を掛けてまとめます。グリッドの空行・空列は2種類の本数でまとめます。
- $\binom nk$ を剰余で求めるときは、範囲外の $k$ を先に処理します。素数法で $n$ が法以上になる場合や、合成数を法にする場合は[任意の法での二項係数](binomial_mod.md)を参照できます。
- 係数や累積和を畳み込みに持ち込む式は[二項係数の公式集](binomial_coefficient_formulas.md)にまとめています。

### 参考

- [NIST DLMF §26.8 — Stirling Numbers](https://dlmf.nist.gov/26.8)
- [NIST DLMF §26.13 — Permutations: Cycle Notation](https://dlmf.nist.gov/26.13)
