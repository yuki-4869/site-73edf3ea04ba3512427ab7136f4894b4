# ワイルドカード付き文字列照合

文字列の任意の1文字を表す `*` を使って、パターンが一致する開始位置を一括判定します。

## API

### wildcard_pattern_matching

```cpp
std::vector<bool> wildcard_pattern_matching(std::string_view text, std::string_view pattern);
```

`result[i]` は開始位置 `i` からの長さ `pattern.size()` の部分文字列が一致するかを表します。どちらか一方が `*` ならその位置は一致します。パターンが空なら全 $N+1$ 境界で真、テキストより長ければ空配列です。通常の配列長は $N-M+1$ です。

**制約**

- 文字は英小文字または `*`。
- $0<M\le N$ のとき $N+M-1\le2^{23}$ かつ $625M<998244353$。
- `codecf` では `<atcoder/convolution>` を追加。

**計算量**　ワイルドカードのない位置の差の二乗和を畳み込みで計算し、0なら一致です。時間 $O((N+M)\log(N+M+2))$、領域 $O(N+M)$。

## 使用例

```cpp
auto match=wildcard_pattern_matching("a*ca","a*");
if(match!=std::vector<bool>{true,true,false})std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/wildcard_pattern_matching)
