# Implicit Treap

[説明書の目次](../index.md) · [実装](../../../DataStructureAdvanced/implicit_treap.cpp)

`ll` の列の好きな場所に値や別の列を挿入できます。区間の反転・加算・和に加え、部分列を丸ごと切り出して別の位置に移すこともできます。列の中での位置は左部分木の大きさから求めるため、挿入・削除のたびに後続要素の添字を書き換える必要はありません。

値の昇順に管理したい場合、重複ありの整数には [SortedImplicitTreap](sorted_implicit_treap.md)、比較順を指定する集合には [SortedSet](sorted_set.md) を使えます。

## 前提と計算量

[共通設定](../common.md) の後、`main` や `solve` の外に貼り付けます。呼び出し語は `ImplicitTreap` または `implicit_treap` です。

- 列長を $N$ とし、長さは `INT_MAX` 以下とします。位置は 0-indexed、区間は半開区間 $[l,r)$ です。$0\le l\le r\le N$ を満たす必要があります。範囲外の操作はメッセージを出さずに停止します。
- 値・部分和・累積した遅延加算・途中の積や和まで `ll` に収めます。例えば、区間加算では加算量と部分木のサイズの積も計算します。
- 優先度を疑似乱数で決めます。高さに依存する時間は期待値です。偏った木では最悪 $O(N)$ 時間・再帰深さ $O(N)$ になります。現在の要素を保持する領域は $O(N)$ です。
- 更新を保留した部分木をたどるときは、反転と加算を子に伝えてから処理します。`get` や `range_sum` のような読み取りでも内部の遅延情報は伝播します。

## STL 風の要素アクセスと走査

`tr[i]=x`、`tr[i]+=x`、`*it=x` と書けます。値を変更すると、その位置から根までの部分和を更新します。`tr.total_sum()` は書き込み後も $O(1)$ で求まります。

```cpp
ImplicitTreap tr{4,1,3};
tr[1]+=10;                         // 4 11 3
auto it=tr.insert(tr.begin()+2,5); // 4 11 5 3
*it=7;                            // 4 11 7 3
it=tr.erase(it);                  // 4 11 3
assert(*it==3 && tr.total_sum()==18);

ll sum=0;
for(ll x:tr) sum+=x;
assert(sum==18);
for(auto&& x:tr) x*=2;
assert(accumulate(all(tr),0LL)==36);
```

### 値の保存と書き込み

非 `const` の列の `operator[]`、`at`、`front`、`back`、`*it` は、値を読み書きするための **代理参照** `ImplicitTreap::reference` を返します。`ll&` を直接返すと、書き換えたときに部分和を直せないためです。

| 書き方 | 意味 |
| --- | --- |
| `ll x=tr[i];` または `auto x=tr.get(i);` | その時点の値を保存。後で列を変更しても `x` は変わらない |
| `auto x=tr[i];` | 代理参照を保存。`x=5;` とすると列も変わる |
| `tr[i]=tr[j];`, `++tr[i];`, `cin>>tr[i];` | 1 要素への代入、加算、入力。いずれも部分和を更新 |
| `for(ll x:tr)` | 値を読み取りながら全体を $O(N)$ で走査 |
| `for(auto&& x:tr) x+=1;` | 各要素を更新。合計で期待 $O(N\log(N+1))$ |

同じ量を区間全体に足す場合は `range_add` が高速です。`auto&` は一時的な代理参照に束縛できないため、書き換えるループには `auto&&` を使います。`max(0LL,tr[i])` のように引数の型をそろえる必要があるときは `max(0LL,tr.get(i))` とします。`const` の列は添字やイテレータから `ll` の値を返します。

### イテレータ

| 呼び出し | 用途 |
| --- | --- |
| `begin()`, `end()`, `cbegin()`, `cend()` | 先頭と末尾の次。`c` で始まる関数は読み取り専用 |
| `rbegin()`, `rend()`, `crbegin()`, `crend()` | 逆順の走査。`rall(tr)` にも対応 |
| `it-tr.begin()`, `last-first` | 同じ列の位置や距離を $O(1)$ で取得 |
| `it+k`, `it-k`, `it+=k`, `it-=k` | 移動先の添字を $O(1)$ で指定。移動後、最初の参照は期待 $O(\log(N+1))$ |
| `it[k]`, `*(it+k)` | `it` から $k$ 個先の要素を期待 $O(\log(N+1))$ で取得 |
| `++it`, `--it` | 隣の要素へ移動。一定方向への全走査は $O(N)$ |

初めて要素にアクセスするときは、根からの経路で遅延操作を伝播し、たどった親を記録します。続く 1 歩では、子に下りるか、記録した親へ戻ります。同じ向きに走査すると各辺を高々 2 回通ります。区間加算などで保留中の値が変わった場合は、次の参照時に経路を取り直します。

- 双方向イテレータです。`find`、`accumulate`、`copy`、`fill`、`iter_swap`、`ranges::reverse` などを使えます。整列には `tr.sort()`、全体の反転には `tr.reverse()` を使います。
- 同じ列の有効な範囲で使います。`end()` は挿入位置には使えますが、参照や単体削除はできません。長さ・順序が変わる操作、再構築、交換、ムーブの後はイテレータと代理参照を取り直します。
- 削除しながら進むときは `it=tr.erase(it)` で次の位置を受け取り、毎回 `tr.end()` と比較します。要素順を保つ一括削除は `erase_if(tr,pred)` が使えます。

## イテレータ位置での挿入・削除

`pos` はこの列の `iterator` または `const_iterator` です。範囲は半開区間 `[first,last)` です。処理対象の要素数を $K$ とします。

| 呼び出し | 動作 | 時間 |
| --- | --- | --- |
| `tr.insert(pos,x)`, `tr.emplace(pos,x)` | 直前に挿入し、追加した要素へのイテレータを返す | 期待 $O(\log(N+1))$ |
| `tr.emplace_front(x)`, `tr.emplace_back(x)` | 先頭・末尾に挿入し、代理参照を返す。省略時は 0 | 期待 $O(\log(N+1))$ |
| `tr.insert(pos,n,x)`, `tr.insert(pos,{1,2})` | 同じ値を $n$ 個、または初期化リストの内容を挿入 | 期待 $O(K+\log(N+1))$ |
| `tr.insert(pos,first,last)`, `tr.insert_range(pos,v)` | 範囲をコピーし、挿入した先頭を返す。空なら `pos` | 期待 $O(K+\log(N+1))$ |
| `tr.prepend_range(v)`, `tr.append_range(v)` | 入力範囲を先頭・末尾に追加 | 期待 $O(K+\log(N+1))$ |
| `tr.erase(pos)`, `tr.erase(first,last)` | 削除後の次の位置、なければ `end()` を返す | 期待 $O(K+\log(N+1))$ |
| `tr.extract(pos)` | 要素を削除し、削除した値を返す | 期待 $O(\log(N+1))$ |
| `erase(tr,x)`, `erase_if(tr,pred)` | 指定値と等しい要素または条件に合う要素を削除し、個数を返す | $O(N)$ |

`tr.erase(3)` は 0-indexed の位置 3 を削除し、`erase(tr,3)` は値 3 をすべて削除します。非メンバ関数 `erase`、`erase_if` には `std::` を付けません。入力範囲からの挿入は先に範囲を読み込むため、自分の列の一部をコピーして追加することもできます。

`tr.range_sum(first,last)`、`tr.range_add(first,last,x)`、`tr.range_reverse(first,last)`、`tr.extract_range(first,last)` と `tr.split(pos)` は、対応する添字指定と同じ処理・計算量です。

## splice

```cpp
void splice(const_iterator pos, ImplicitTreap& src);
void splice(const_iterator pos, ImplicitTreap& src, const_iterator it);
void splice(const_iterator pos, ImplicitTreap& src, const_iterator first, const_iterator last);
```

`src` の全体・1 要素・指定範囲のいずれかを、`tr` の `pos` の直前に移します。どの位置も **移動前の列** で指定します。長さ $N,M$ の列を使うとき、移動する長さにかかわらず期待 $O(\log(N+M+1))$ です。

```cpp
ImplicitTreap a{1,2,3,4,5}, b{8,9};
a.splice(a.end(),a,a.begin()+1,a.begin()+3);
assert((a.to_vector()==vl{1,4,5,2,3}));
b.splice(b.begin()+1,a,a.begin()+3,a.end());
assert((a.to_vector()==vl{1,4,5}));
assert((b.to_vector()==vl{8,2,3,9}));
```

同じ列で移動先が対象区間内またはその直後なら変化しません。`extract_range` と `insert` を別々に呼ぶ方法では、挿入位置を切り出し後の列で指定する点に注意してください。

## 代入・長さの変更・整列

| 呼び出し | 動作 | 時間 |
| --- | --- | --- |
| `assign(n,x)`, `assign({1,2})`, `assign(first,last)`, `assign_range(v)` | 長さ $K$ の新しい列に置換 | $O(N+K)$ |
| `resize(n,x)` | 末尾から縮めるか、末尾に `x` を補う。省略時は 0 | 期待 $O(\lvert n-N\rvert+\log(N+1))$ |
| `swap(t)`, `swap(tr,t)` | 列を交換 | $O(1)$ |
| `tr==t` | 対応する値がすべて等しいか | 最悪 $O(N)$ |
| `reverse()` | 列全体を反転 | $O(1)$ |
| `sort()`, `sort(greater<>())` | 一旦配列に取り出して比較順に整列し、木を構築し直す | $O(N\log(N+1))$ |

## コンストラクタと所有権

```cpp
ImplicitTreap();
explicit ImplicitTreap(int n, ll x = 0);
ImplicitTreap(std::initializer_list<ll> v);
template<std::input_iterator I, std::sentinel_for<I> S>
ImplicitTreap(I first, S last);
explicit ImplicitTreap(const vector<ll>& v);
ImplicitTreap(const ImplicitTreap& other);
ImplicitTreap(ImplicitTreap&& other) noexcept;
ImplicitTreap& operator=(ImplicitTreap other) noexcept;
```

`ImplicitTreap tr(3,7);` は `[7,7,7]`、`ImplicitTreap tr{3,7};` は `[3,7]` を作ります。イテレータ対は半開区間をコピーします。

空の列は $O(1)$、配列からの構築と独立したコピーは $O(N)$ です。ムーブ構築は $O(1)$ で、移動元は空になります。代入では古い列を解放する時間も必要です。

`clear()` やデストラクタは、子へのポインタをつなぎ替えながら全ノードを解放します。時間 $O(N)$、追加領域 $O(1)$ で、解放処理は再帰を使いません。

<a id="api-1"></a>

## ImplicitTreap::size

```cpp
int size() const;
bool empty() const;
ll total_sum() const;
```

現在の列長、空かどうか、全体の和をそれぞれ $O(1)$ で返します。空の列の和は 0 です。

<a id="api-2"></a>

## ImplicitTreap::insert

```cpp
void insert(int pos, ll x);
void insert(int pos, ImplicitTreap&& other);
```

$0\le pos\le N$ で、`pos` の直前へ値 `x` を挿入します。`pos==size()` なら末尾です。1 要素の挿入は期待 $O(\log(N+1))$ です。

`tr.insert(pos,move(other))` は、長さ $M$ の `other` 全体をその位置に移します。`other` は空になります。自身を指定した場合は変化しません。期待 $O(\log(N+M+1))$ です。切り出した列を戻す場合、`pos` は**切り出した後の列**で指定します。

<a id="api-3"></a>

## ImplicitTreap::push_back

```cpp
void push_front(ll x);
void push_back(ll x);
```

先頭または末尾に `x` を挿入します。期待 $O(\log(N+1))$ です。

<a id="api-4"></a>

## ImplicitTreap::erase

```cpp
void erase(int pos);
ll extract(int pos);
ll pop_front();
ll pop_back();
void erase_range(int l, int r);
```

`erase` は $0\le pos<N$ の要素を削除します。`extract` は削除した値を返します。`pop_front` と `pop_back` は非空の列の先頭または末尾を削除し、その値を返します。1 要素なら期待 $O(\log(N+1))$ です。

`erase_range` は $[l,r)$ の $K=r-l$ 要素を削除し、対応するノードを解放します。期待 $O(\log(N+1)+K)$ です。

<a id="api-5"></a>

## ImplicitTreap::get

```cpp
ll get(int pos) const;
reference operator[](int pos);
ll operator[](int pos) const;
reference at(int pos);
ll at(int pos) const;
reference front();
reference back();
ll front() const;
ll back() const;
```

`tr.get(pos)` は $0\le pos<N$ の要素の値を返します。`tr[pos]` と `tr.at(pos)` は、可変の列では書き込める代理参照です。範囲外では `at` も停止します。`front()` と `back()` は非空の列の両端の値を返します。左部分木のサイズで分岐し、根から目的の要素まで 1 回たどります。期待 $O(\log(N+1))$ です。

<a id="api-6"></a>

## ImplicitTreap::set_val

```cpp
void set_val(int pos, ll x);
```

`pos` 番目を `x` に書き換え、根までの部分和を直します。期待 $O(\log(N+1))$ です。

<a id="api-7"></a>

## ImplicitTreap::range_add

```cpp
void range_add(int l, int r, ll x);
```

$[l,r)$ の全要素に `x` を足します。対象区間に収まる部分木では根の値・和・遅延加算だけを更新します。期待 $O(\log(N+1))$、列全体なら $O(1)$ です。空区間では変化しません。

<a id="api-8"></a>

## ImplicitTreap::range_reverse

```cpp
void range_reverse(int l, int r);
```

$[l,r)$ を反転します。区間に対応する部分木を分離し、左右の子を交換して反転フラグを切り替えてから戻します。期待 $O(\log(N+1))$、列全体なら $O(1)$ です。

<a id="api-9"></a>

## ImplicitTreap::range_sum

```cpp
ll range_sum(int l, int r) const;
```

$[l,r)$ の和を返します。区間内に収まる部分木は記録済みの和を使い、境界にかかる部分だけをたどります。空区間は 0 です。期待 $O(\log(N+1))$、列全体なら $O(1)$ です。

<a id="api-10"></a>

## ImplicitTreap::to_vector

```cpp
vector<ll> to_vector() const;
```

現在の列を順にたどり、独立した `vector<ll>` を返します。時間・出力領域は $O(N)$ です。

<a id="api-11"></a>

## ImplicitTreap::build

```cpp
void build(const vector<ll>& v);
void clear() noexcept;
```

`build(v)` は現在の列を `v` で置き換えます。左から順にノードを作り、根から右端へ続く経路をスタックで管理します。新しいノードより優先度が低いものを取り出し、最後に取り出した部分木を新しいノードの左の子にします。各ノードは 1 回ずつ積まれ、1 回ずつ取り出されます。

元の列長を $N$、入力長を $M$ とすると、古い列の解放も含め $O(N+M)$ 時間です。新しい木とスタックに $O(M)$ の領域を使います。`clear()` は列を空にします。

## 分割・切り出し・連結

```cpp
pair<ImplicitTreap,ImplicitTreap> split_at(int k);
pair<ImplicitTreap,ImplicitTreap> split(int k);
ImplicitTreap extract_range(int l, int r);
void join(ImplicitTreap& other);
void join(ImplicitTreap&& other);
void merge_with(ImplicitTreap&& other);
```

| 呼び出し | 操作後の状態 |
| --- | --- |
| `auto [a,b]=tr.split_at(k)` | `a` が先頭 $k$ 個、`b` が残り。`tr` は空。$0\le k\le N$。`split(k)` も同じ |
| `auto mid=tr.extract_range(l,r)` | `mid` が $[l,r)$。`tr` には前後をつないだ列が残る |
| `a.join(b)` | `a` の末尾に `b` を移し、`b` は空。`a.join(move(b))` と `a.merge_with(move(b))` も同じ |

ノードの所有権を移します。分割・切り出しは期待 $O(\log(N+1))$、長さ $N,M$ の列の連結は期待 $O(\log(N+M+1))$ です。自己連結は変化しません。連結に値の大小関係の制約はありません。

既存の `Node*` 版 `split` と `merge` も使えます。分割後の古い `root` を残したまま同じノードを別の列に所有させると、破棄時に二重解放が起きます。通常は上記の列を受け渡す API を使ってください。

## 使用例

```cpp
ImplicitTreap tr;
tr.build({1,2,3,4,5});
tr.range_add(1,4,10);          // 1 12 13 14 5
tr.range_reverse(1,4);         // 1 14 13 12 5
auto mid=tr.extract_range(1,3);
assert((mid.to_vector()==vl{14,13}));
assert((tr.to_vector()==vl{1,12,5}));

tr.insert(0,move(mid));        // 14 13 1 12 5
assert(mid.empty() && tr.range_sum(0,2)==27);
auto [a,b]=tr.split_at(2);
b.join(a);                     // 1 12 5 14 13
assert(tr.empty() && a.empty());
assert((b.to_vector()==vl{1,12,5,14,13}));
assert(b.total_sum()==45);

auto it=b.insert(b.begin()+2,8);
*it+=2;
b.front()=6;
assert(b.total_sum()==60);
it=b.erase(it);
assert(*it==5);
assert(accumulate(all(b),0LL)==50);
b.splice(b.begin(),b,b.end()-2,b.end());
assert((b.to_vector()==vl{14,13,6,12,5}));
```
