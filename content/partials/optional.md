<details class="doc-supplement optional-reference">
<summary>optional の早見表（存在判定・値の取り出し・代替値）</summary>

`optional<T>` には「型 `T` の値が1つ入っている」「空」の2つの状態があります。`nullopt` は空を表します。まず `auto x = ...;` で戻り値を受け取り、`if (x)` の中で `*x` を使います。

| 書き方 | 意味 |
| --- | --- |
| `if (x)`、`x.has_value()` | 値がある。中身が `0`、`false`、空文字列、空の配列でも真 |
| `if (!x)`、`x == nullopt` | 値がない |
| `*x`、`x->first` | 中身、または中身のメンバを参照する。**空のときは未定義動作** |
| `x.value()` | 中身を参照する。空なら `std::bad_optional_access` 例外が発生する |
| `x.value_or(d)` | 中身があればその値、空なら代替値 `d` を返す。元の `x` は変わらない |
| `x.reset()`、`x = nullopt` | 手元の変更可能な `x` を空にする |

**代替値の選び方**　`optional<ll>` の答えが必ず非負で、答えがなければ `-1` と出力する問題なら、`cout << x.value_or(-1) << '\n';` と書けます。`-1` も正解になり得て区別が必要なら、`if (x)` で分岐します。配列などをコピーせずに読むには、値があることを確認してから `const auto& a = *x;` とします。

**自分で返すとき**　関数の戻り値型を `optional<ll>` と明記し、答えがあれば `return ans;`、なければ `return nullopt;` と書きます。単体で使う場合は `<optional>` を読み込み、`std::optional`、`std::nullopt` と書きます。

</details>
