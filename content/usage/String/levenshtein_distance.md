# レーベンシュタイン距離

文字列・数列 $a$ を $b$ に変えるために必要な最小操作回数を求めます。1 回の操作で、1 要素の挿入・削除・置換のいずれかを行えます。

[共通設定](../common.md) の基本テンプレートに実装を貼り付けて使います。追加の ACL ヘッダーは不要です。

## levenshtein_distance

```cpp
// (1)
template<class SeqA, class SeqB>
auto levenshtein_distance(const SeqA& a, const SeqB& b)
    -> decltype(a.size(), b.size(), std::size_t{});
// (2)
std::size_t levenshtein_distance(std::string_view a, std::string_view b);
```

- (1) は `std::string`、`std::vector<T>`、`std::array<T,N>` などの列、(2) は `std::string_view` に変換できる文字列を受け取ります。どちらも最小編集回数を `std::size_t` で返します。
- 文字列リテラルは `std::string_view` として扱います。汎用版では両方の列が `size()` と `operator[]` を持ち、要素を両方向から `==` で等値比較できる必要があります。入力は変更しません。
- `std::string` に格納した UTF-8 はバイト単位で比較します。Unicode コードポイント単位の距離は、デコード済みの `std::u32string` を渡して求められます。
- 両方とも空なら `0`、片方だけ空ならもう片方の長さを返します。

**計算量**

| 入力 | 時間 | 追加領域 |
| --- | --- | --- |
| 両方が `std::string` または `std::string_view`。文字列リテラルを含む文字列オーバーロードも該当 | $O(N+M+n\lceil m/64\rceil)$ | $O(\lceil m/64\rceil)$ |
| その他の列 | $O(NM)$ | $O(\min(N,M))$ |

$N,M$ は元の長さ、$n\ge m$ は文字列で共通する先頭・末尾を取り除いた後の残りの長さです。一般の列では添字アクセスと比較を定数時間とし、長さが分かっている列の片方が空なら $O(1)$ 時間・領域で返します。片方が文字列リテラルなら `std::string_view` への変換に文字列長に比例する時間がかかります。

## アルゴリズム

$D_{i,j}$ を $a$ の先頭 $i$ 要素から $b$ の先頭 $j$ 要素への編集距離とします。境界は $D_{i,0}=i$、$D_{0,j}=j$ です。最後の要素を削除する、末尾に挿入する、末尾同士を対応させる、の 3 通りで更新します。

$$
D_{i,j}=\min\bigl(D_{i-1,j}+1,\ D_{i,j-1}+1,\ D_{i-1,j-1}+[a_{i-1}\ne b_{j-1}]\bigr).
$$

一般の列では短い方を列方向に取り、DP の1行を上書きします。バイト列では隣接するDP値の差を2つのビット集合で持ち、Myers の方法で64列分ずつ更新します。長い列では、加算の桁上がりとシフトであふれたビットを次のブロックへ渡します。

[Myersの原論文](https://doi.org/10.1145/316542.316550)

文字列の共通な先頭と末尾は8バイトずつ照合します。複数ブロックの処理では128ビット整数で加算し、上位64ビットから次のブロックへの桁上がりを取り出します。

## 使用例

```cpp
assert(levenshtein_distance("kitten", "sitting") == 3);
string x(65,'a'),y(65,'b');
assert(levenshtein_distance(x,y)==65);
std::string s = "abc", t = "axc";
assert(levenshtein_distance(s, t) == 1);

vl a = {1, 2, 3}, b = {1, 4, 3, 5};
assert(levenshtein_distance(a, b) == 2);
assert(levenshtein_distance(vl{}, b) == 4);
```

## 練習問題

[AtCoder ABC185 E - Sequence Matching](https://atcoder.jp/contests/abc185/tasks/abc185_e) では、$A$ 側から取り除く要素を削除、$B$ 側から取り除く要素を挿入、対応する要素の不一致を置換に対応させます。`levenshtein_distance(A, B)` が答えです。
