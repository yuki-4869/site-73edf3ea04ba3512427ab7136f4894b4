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

**計算量**　時間・領域 $O(N\log(N+1))$。

## 使用例

```cpp
auto result=enumerate_runs("ababab");
if(result!=std::vector<std::tuple<int,int,int>>{{2,0,6}})std::abort();
```

[Library Checker・極大周期区間の列挙（Run Enumerate）](https://judge.yosupo.jp/problem/runenumerate)
