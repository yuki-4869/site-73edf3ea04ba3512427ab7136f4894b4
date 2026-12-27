# SortedSet

[説明書の目次](../index.md) · [実装](../../../DataStructureAdvanced/sorted_set.cpp)

値の追加や削除をしながら、**値から順位**と**順位から値**をどちらも $O(\log N)$ で求めます。重複を許さず、`pll`、`string`、独自の構造体にも使えます。新しい値が途中で分かる場合も座標圧縮は不要です。

例えば、得点が高い順、同点なら番号が小さい順に選手を管理するときは、`{-得点, 番号}` を登録します。先頭は `s[0]`、ある選手の順位は `s.count_less(キー)+1` です。得点が変わったら古いキーを消してから新しいキーを追加します。

| 扱うデータ | 適したライブラリ |
| --- | --- |
| 比較順に並べた相異なるキー、順位と値の相互変換 | `SortedSet<T,Compare>` |
| 重複のある整数、上位・下位の和や全体加算 | [SortedImplicitTreap](sorted_implicit_treap.md) |
| 与えた順序を保つ数列、区間の移動や反転 | [ImplicitTreap](implicit_treap.md) |
| 小さな非負整数の集合で直前・直後の値を探す | [FastSet](../DataStructureBasic/fast_set.md) |

## 型・前提

```cpp
template<class T=long long, class Compare=std::less<>>
class SortedSet;
```

[共通設定](../common.md) の後、`main` や `solve` の外側に貼り付けます。スニペットは `SortedSet` または `sorted_set`。追加ヘッダーは不要です。

- 要素数を $N$ とします。要素数・順位・イテレータの差は `int` で、要素数の上限は `INT_MAX` です。添字は 0-indexed です。
- `cmp(a,b)` は「`a` が `b` より前」を表す狭義弱順序です。両方向とも偽なら同値として扱います。同じキーを挿入すると、先に登録されていた要素を残します。初期構築で未整列の同値要素がある場合、どれを残すかは指定できません。
- `T` は移動構築・移動代入・交換が可能な型を使います。集合のコピーや `to_vector()` には要素のコピーも必要です。比較・移動・コピーを定数時間とした計算量を示します。文字列の比較では共通接頭辞の長さも実行時間に影響します。
- 更新中に比較関数や要素の操作が例外を送出しないことを前提とします。比較順を途中で変更しないでください。

## 構築・基本操作

```cpp
SortedSet<ll> s;
SortedSet<pll> ranking;
SortedSet<ll,greater<>> desc;
SortedSet a(v);
SortedSet b(v.begin(),v.end());
SortedSet c(v,greater<>{});
SortedSet<int> d{4,1,4,2};
```

空の集合の構築は $O(1)$ です。`s(cmp)` で比較関数を渡せます。範囲・イテレータ対・初期化リストからの構築時間は入力長 $M$ に対して整列済みなら $O(M)$、それ以外は $O(M\log M)$ です。配列や列からの構築には丸括弧を使います。

| 呼び出し | 返す値や処理 | 時間 |
| --- | --- | --- |
| `s.size()`, `s.empty()` | 要素数、空かどうか | $O(1)$ |
| `s.front()`, `s.back()` | 比較順の先頭・末尾の `const T&`。非空のときに使う | $O(1)$ |
| `s.key_comp()`, `s.value_comp()` | 比較関数のコピー | $O(1)$ |
| `s.to_vector()` | 比較順にコピーした `vector<T>` | $O(N)$ |
| `s.swap(t)` | 同じ型の集合を比較関数ごと交換 | $O(1)$ |
| `s == t` | 同じ大きさで対応する要素が `==` で一致するか | 最悪 $O(N)$ |
| `s.clear()` | すべての要素を削除 | $O(N)$ |

コピー構築は $O(N)$ で別の集合になります。ムーブ構築は $O(1)$ で元の集合は空になります。代入は以前の内容の解放時間も掛かります。

## 順位と値の相互変換

| 呼び出し | 昇順での意味 |
| --- | --- |
| `s[k]`, `s.kth(k)` | 小さい方から 0-indexed で `k` 番目の要素への `const T&` |
| `s.nth(k)` | 同じ位置のイテレータ。`s.nth(s.size())` は `s.end()` |
| `s.count_less(x)`, `s.order_of_key(x)` | $x$ 未満の個数 |
| `s.count_leq(x)` | $x$ 以下の個数 |
| `s.count_geq(x)`, `s.count_greater(x)` | $x$ 以上、$x$ より大きい個数 |
| `s.lower_bound(x)`, `s.upper_bound(x)` | $x$ 以上、$x$ より大きい最初の位置 |
| `s.equal_range(x)` | `lower_bound` と `upper_bound` の組 |
| `s.find(x)`, `s.contains(x)`, `s.count(x)` | 同値な要素の位置、存在判定、個数（0 または 1） |
| `s.partition_point(pred)` | `pred` が真の要素が先頭に連続しているとき、最初に偽になる位置 |

すべて $O(\log N)$ です。検索する位置がなければ `s.end()` を返します。添字アクセス・`kth` には $0\le k<N$ が必要です。範囲外の添字や空集合での先頭・末尾の取得は停止します。

`lower_bound` はイテレータを返すので、順位は `s.lower_bound(x)-s.begin()` で求めます。`SortedImplicitTreap` の `lower_bound` は順位そのものを返す点に注意してください。

比較を降順にすると、`count_less(x)` は $x$ より大きい個数を意味します。例えば降順の `{9,7,4}` に対して `count_less(7)` は 1、`lower_bound(6)` は 4 を指します。

## イテレータ

`begin/end`、`rbegin/rend` と、それぞれに `c` を付けた読み取り専用の関数を使えます。`iterator` と `const_iterator` は同じ型です。

- 前後への 1 歩と順方向イテレータ同士の差 `it-jt` は $O(1)$。`it+k`、`it-k`、`it[k]` は $O(\log N)$ です。
- イテレータは双方向です。`std::distance` や `std::next` は線形時間になり得ます。距離には引き算、移動には `it+k` や `nth(k)` を使います。
- 同じ集合の有効な位置同士で演算してください。`end()` の参照、`begin()` より前や `end()` より後への移動はできません。
- **挿入・削除・併合・交換後は、以前のイテレータと参照をすべて取り直します。** 走査中に消すときは `it=s.erase(it)` とし、毎回 `s.end()` と比較します。要素を変更するときは削除して再挿入します。

## 挿入と削除

| 呼び出し | 処理と返り値 | 時間 |
| --- | --- | --- |
| `s.insert(x)`, `s.emplace(args...)` | `pair<iterator,bool>`。既存または挿入した位置と、新たに追加したか | $O(\log N)$ |
| `s.insert(hint,x)`, `s.emplace_hint(hint,args...)` | ヒントを使って挿入し、位置を返す | $O(\log N)$ |
| `s.insert(first,last)`, `s.insert_range(v)`, `s.insert({x,y})` | $K$ 個を順に挿入 | $O(K\log(N+K+1))$ |
| `s.erase(x)` | 同値な値を削除し、削除数 0 または 1 を返す | $O(\log N)$ |
| `s.erase(it)` | その要素を削除し、次の位置を返す | $O(\log N)$ |
| `s.erase(first,last)` | 半開区間の $K$ 個を削除し、次の位置を返す | $O((K+1)\log(N+1))$ |
| `s.erase_kth(k)`, `s.extract(it)` | 指定した位置の要素を取り除き、値を返す | $O(\log N)$ |
| `s.erase_at(k)` | 指定順位の要素を削除する。返り値なし | $O(\log N)$ |
| `erase_if(s,pred)` | 条件を満たすすべての値を削除し、削除数を返す | $O(N)$ |

範囲を挿入する際は、挿入中に入力側が無効にならないようにします。`erase_if` には `std::` を付けません。整数を格納するとき、`s.erase(3)` は値 3 の削除、`s.erase_at(3)` は 4 番目の削除です。

## merge

```cpp
template<class C> void merge(SortedSet<T,C>& src);
template<class C> void merge(SortedSet<T,C>&& src);
```

`s.merge(src)` は `src` を先頭から見て、`s` の比較順で同値な値がまだないときだけその要素を移します。移せなかった要素は `src` に残ります。2 集合の値域が交差していても使えます。自己併合は変化しません。

`s` の大きさを $N$、`src` の大きさを $M$ とします。比較関数の型が同じで状態を持たなければ全体で $O(N+M)$ です。サイズに大きく差がある場合は小さい側を順に追加し、それ以外では整列列を一度に併合します。比較型が異なる場合や比較関数が状態を持つ場合の上界は $O(M\log(N+M+1))$ です。

## 使用例

```cpp
SortedSet<pll> ranking;
ranking.emplace(-80,1);
ranking.emplace(-95,2);
ranking.emplace(-80,3);
auto [it,added]=ranking.insert({-80,3});
assert(!added && it-ranking.begin()==2);
assert(ranking[0].second==2);
assert(ranking.count_less({-80,3})+1==3);

ranking.erase({-80,3});
ranking.emplace(-98,3);
assert(ranking.kth(0).second==3);

SortedSet<ll> a{1,5,9}, b{2,5,8};
a.merge(b);
assert((a.to_vector()==vl{1,2,5,8,9}));
assert((b.to_vector()==vl{5}));
auto removed=a.erase_kth(2);
assert(removed==5 && a.count_less(8)==2);
```

## 仕組みと計算量

[tatyam さんの C++ 版 SortedSet](https://github.com/tatyam-prime/SortedSet/blob/main/cpp/README.md) のバケット管理と API を参考にしています。この実装では、ソート済みの小配列を B+ 木の葉として管理します。内部ノードに子ごとの末尾のキーと累積要素数を記録します。

- キーから探すときは末尾のキーで子を選び、飛ばした要素数から順位を計算します。順位から探すときは累積要素数で子を選びます。
- 葉が満杯なら分割し、小さくなりすぎたら隣と併合するか、要素を再配分します。内部ノードは根を除き 8～16 個の子を持ち、更新するのは通った経路とその隣だけです。
- 葉同士も前後に接続します。イテレータは葉内の位置と全体での順位を保持します。

葉の容量は型ごとに 16～256 個で固定し、`sizeof(ll)==8` なら 128 個です。木全体の領域は $O(N)$、単一要素の挿入・削除・検索は最悪 $O(\log N)$ です。構築・一括併合・`erase_if` には一時的に入力サイズに比例する領域を使います。
