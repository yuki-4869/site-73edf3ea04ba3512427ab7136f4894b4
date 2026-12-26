# 部分列オートマトン

[説明書の目次](../index.md) · [実装](../../../String/subsequence_automaton.cpp)

固定した文字列から何文字かを飛ばし、残りを元の順に読むと得られる文字列を扱います。例えば `aba` の添字 $0,2$ を選ぶと `aa` になります。同じ本文に対して繰り返し部分列を照合したり、辞書順で指定した順位の部分列を取り出したりできます。

部分列オートマトン（Subsequence Automaton）の状態 $i$ は「次は添字 $i$ 以降から選べる」という意味です。初期状態は $0$ です。次に欲しい文字が添字 $j$ で見つかったら、状態を $j+1$ に進めます。

連続する部分文字列の出現回数には [接尾辞オートマトン](suffix_automaton.md)、異なる部分列の個数だけが必要な場合には [相異なる部分列の数](distinct_subsequence_count.md) も使えます。

## 前提・制約

- 本文 `s` の長さを $N$、文字集合 `alphabet` の大きさを $\sigma$、照合する文字列 `t` の長さを $M$ とします。文字は1バイト単位です。$N$ は `INT_MAX` 未満です。
- `alphabet` は重複のない1〜256バイトの列で、左から順に小さい文字とします。本文に使う文字はすべて含めてください。本文に現れない文字も指定できます。
- 位置と順位は0-indexed、区間は半開区間 `[l,r)` です。本文と照合文字列は空でも構いません。
- 不正な文字集合、本文の文字や長さの制約違反、範囲外の位置や区間は、メッセージを出さずに停止します。照合側の集合外の文字は不一致として扱います。

## コンストラクタ

```cpp
explicit SubsequenceAutomaton(
    string_view s, string_view alphabet="abcdefghijklmnopqrstuvwxyz");
```

[共通設定](../common.md) に従い、基本テンプレートの共通定義の後に貼り付けます。`ll`、`LL`、`vl` を使います。`SubsequenceAutomaton a(s);` で英小文字26種、`SubsequenceAutomaton a(s,"01");` で二進文字列用の表を作れます。構築後に入力への参照は保持しません。

**計算量**　時間・領域ともに $O((N+1)\sigma)$。遷移表だけで $(N+1)\sigma$ 個の `int` を使います。例えば $N=10^6$、$\sigma=26$、`int` が4バイトなら遷移表は約99 MiBです。文字集合を絞る場合は、下記の `shortest_absent` の答えも変わることに注意してください。

## size

```cpp
int size() const;
```

本文の長さ $N$ を返します。時間・追加領域ともに $O(1)$ です。

## next_pos

```cpp
int next_pos(int i,char c) const;
```

$0\le i\le N$ とします。`s[i,N)` で文字 `c` が最初に現れる添字を返します。`s[i]` が `c` なら $i$ 自身を返します。該当する位置がない場合や $i=N$ の場合は `-1` です。

**計算量**　時間・追加領域ともに $O(1)$。

## match_end

```cpp
int match_end(string_view t,int start=0) const;
```

$0\le\mathrm{start}\le N$ とします。`s[start,r)` から `t` を部分列として取り出せる最小の右端 $r$ を返します。最後に選んだ文字の**1つ後ろ**です。続きの照合では、成功時の返り値を次の `start` に渡せます。空文字列なら `start`、照合に失敗したら `-1` を返します。

**計算量**　時間 $O(M+1)$、追加領域 $O(1)$。

## contains

```cpp
bool contains(string_view t) const;
bool contains(int l,int r,string_view t) const;
```

それぞれ本文全体、または `s[l,r)` から `t` を部分列として取り出せれば `true` を返します。$0\le l\le r\le N$ が必要です。空文字列は空区間にも含まれます。

**計算量**　どちらも時間 $O(M+1)$、追加領域 $O(1)$。

## kth_subsequence

```cpp
optional<string> kth_subsequence(ll k) const;
```

異なる**空でない**部分列を辞書順に並べたときの $k$ 番目を返します。選んだ添字が異なっても文字列が同じなら1通りです。片方がもう片方の接頭辞なら短い方が先です。負の順位や存在しない順位には `nullopt` を返します。

例えば `aba` の部分列を `a`、`b` の順で並べると、`a`, `aa`, `ab`, `aba`, `b`, `ba` の6通りです。`k=3` なら `aba` が得られます。

**計算量**　答えの長さを $L$ として時間 $O(L\sigma)$、返り値を含む領域 $O(L)$。範囲外なら時間 $O(\sigma)$、追加領域 $O(1)$。

## shortest_absent

```cpp
string shortest_absent() const;
```

`alphabet` の文字だけを使って作れる文字列のうち、本文の部分列に現れない最短のものを返します。同じ長さなら指定した辞書順で最小のものを選びます。本文が空の場合は `alphabet` の先頭1文字を返します。

**計算量**　答えの長さを $L$ として時間 $O(L)$、返り値を含む領域 $O(L)$。

## nullopt の扱い

`kth_subsequence(k)` は異なる非空部分列を `0` 始まりで数え、順位が範囲外なら `nullopt` です。`"aba"` の場合は `a, aa, ab, aba, b, ba` の6通りです。答えが小文字だけなら `"None"` を代替の出力に使えます。

```cpp
SubsequenceAutomaton a("aba","ab");
auto s = a.kth_subsequence(0);
if (s) cout << *s << '\n';                          // a
auto missing = a.kth_subsequence(6);
cout << missing.value_or("None") << '\n';           // None
assert(!missing && !a.kth_subsequence(-1));
```

<!-- optional-reference -->

## 使用例

```cpp
SubsequenceAutomaton a("aba","ab");
assert(a.size()==3 && a.next_pos(1,'a')==2);
assert(a.match_end("aa")==3 && a.match_end("aa",1)==-1);
assert(a.contains("aa") && !a.contains(0,2,"aa"));
assert(a.kth_subsequence(3)=="aba" && !a.kth_subsequence(6));
assert(a.shortest_absent()=="bb");
assert(SubsequenceAutomaton("aba").shortest_absent()=="c");
```

文字集合が `ab` のとき、長さ1の文字列は両方とも作れます。長さ2では `aa`、`ab`、`ba` が作れ、`bb` が作れません。英小文字全体を指定すると長さ1の `c` がすでに条件を満たします。

## 計算方法

各状態から選ぶ文字ごとに最も左の出現だけを使います。同じ文字をもっと右で選んだ場合に続けられる文字列は、左で選んでもすべて続けられます。このため各部分列に対応する経路はちょうど1本です。

### 辞書順での復元

状態 $i$ から作れる異なる非空部分列の数を $D_i$ とします。文字 $c$ で状態 $v$ に進めるなら、$c$ だけの1通りと、その後ろに非空部分列をつなぐ $D_v$ 通りが辞書順で連続します。状態の大きい順にこれらを足し、照会時には先頭文字ごとに $1+D_v$ 通りをまとめて飛ばします。

個数の合計は128ビットの `LL` で計算し、保存時に `LLONG_MAX` で打ち切ります。$k\le D_v$ ならその文字で始まる範囲に入るので、打ち切りが生じるほど大きな範囲を誤って飛ばすことはありません。

### 最短の非部分列

状態 $i$ から作れない最短の文字列の長さを $F_i$ とします。先頭文字 $c$ で遷移できなければ長さ1で十分です。状態 $v$ に遷移できるときは、残りが $v$ から作れないことが必要なので候補は $1+F_v$ です。候補が最小となる最初の文字を記録し、状態0からその文字を順に読んで復元します。

## 練習問題

- [AtCoder TDPC G — 辞書順](https://atcoder.jp/contests/tdpc/tasks/tdpc_lexicographical) では、問題の順位が1始まりなので `a.kth_subsequence(K-1).value_or("Eel")` を使います。
- [AtCoder ARC081 E — Don't Be a Subsequence](https://atcoder.jp/contests/arc081/tasks/arc081_c) では、英小文字26種を使う `SubsequenceAutomaton(s).shortest_absent()` が答えです。
