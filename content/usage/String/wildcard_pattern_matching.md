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

**計算量**　一般の場合は時間 $O((N+M)\log(N+M+2))$、領域 $O(N+M)$。ワイルドカードが両方に現れないときは KMP 法で時間 $O(N+M)$。ワイルドカードがありパターン長64以下の場合は、64ビットのビット並列照合で時間 $O(N+M)$ です。

通常のワイルドカード照合では、両方が英小文字の位置で差の二乗を足し、総和が0なら一致と判定します。二乗和を展開した各畳み込みを周波数領域で足し合わせ、逆NTTを一度にまとめます。片側にワイルドカードがないときは定数またはスライド和で計算できる項があるため、順NTTも減ります。

## 使用例

```cpp
auto match=wildcard_pattern_matching("a*ca","a*");
if(match!=std::vector<bool>{true,true,false})std::abort();
string text(90,'a'),pattern(65,'a');
text[8]=pattern[5]='*';
if(wildcard_pattern_matching(text,pattern)!=vector<bool>(26,true))std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/wildcard_pattern_matching)
