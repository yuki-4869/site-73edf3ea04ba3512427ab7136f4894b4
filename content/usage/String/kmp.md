# KMP法・接頭辞関数

[実装](../../../String/kmp.cpp)

各接頭辞の最長の真の接頭辞兼接尾辞を求め、パターンの全出現を線形時間で検索します。

## 前提・制約

入力は string_view。文字をバイト単位で比較するため、埋め込みNULも使えます。接頭辞関数の入力長と検索対象の本文長は INT_MAX 以下。出現位置は0-indexed、出現区間の重なりも許します。空パターンは本文末尾を含む全境界に現れます。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `prefix_function(s)` | vector<int>。要素 i は s[0..i] の最長の真の接頭辞兼接尾辞の長さ。 | s の長さを $N$ として時間・領域 $O(N)$ |
| `kmp_search(text,pattern)` | vl。出現の始点を昇順で返す。 | 本文 $N$・パターン $M$ として時間 $O(N+M)$、返り値以外の領域 $O(M)$ |

## アルゴリズム

一致が途切れたときは、今まで一致した部分で最長の真の接頭辞兼接尾辞へ戻ります。各文字で一致長が増えるのは高々1なので、戻る回数の合計も入力長に比例します。検索中に完全一致した直後も同じ戻り方をするため、重なった出現を落としません。

## 使用例

```cpp
assert((prefix_function("ababa")==vector<int>{0,0,1,2,3}));
assert((kmp_search("ababa","aba")==vl{0,2}));
```

## 練習問題

[AOJ ALDS1_14_B — String Search](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B)

## 参考

- [maspypy/library — string/kmp.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/string/kmp.hpp)
