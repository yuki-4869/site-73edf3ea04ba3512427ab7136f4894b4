# 極大周期区間の列挙（Run Enumerate）

最小周期 $t$ を持つ長さ $2t$ 以上の区間で、その周期のまま左右のどちらにも伸ばせないものを列挙します。このような区間を run と呼びます。

## API

### enumerate_runs

```cpp
std::vector<std::tuple<int,int,int>> enumerate_runs(std::string_view s);
```

戻り値は `(t,l,r)` の辞書順で、`[l,r)` は0始まりの半開区間です。文字列はバイト列として扱います。空文字列なら空配列です。2種類の辞書順で Lyndon 語の候補を求め、LCP と LCS で左右を伸ばします。

**制約**

- 長さは `INT_MAX` 未満。`codecf` では `<atcoder/string>` を追加。

**計算量**　時間 $O(N\log(N+1))$、追加領域 $O(N)$。前後方向の共通長は、短い一致を直接調べ、長い一致をLCP配列のブロックRMQで求めます。結果は周期・左端・右端の順に整列して返します。

逆の文字順での順位は、正方向の接尾辞配列と隣接LCPから求めます。接頭辞同士の順序を保ち、異なる文字で分かれる接尾辞の順序だけを反転します。

## 使用例

```cpp
auto result=enumerate_runs("ababab");
if(result!=std::vector<std::tuple<int,int,int>>{{2,0,6}})std::abort();
```

[Library Checker・極大周期区間の列挙（Run Enumerate）](https://judge.yosupo.jp/problem/runenumerate)
