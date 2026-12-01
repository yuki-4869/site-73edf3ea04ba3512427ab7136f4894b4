# 静的区間最頻値

[説明書の目次](../index.md) · [コード](../../../DataStructureBasic/static_range_mode.cpp)

更新のない配列で、任意の区間の最頻値とその出現回数を取得します。

## 前提

添字は0始まりで区間は半開です。複数の最頻値があれば、そのうち一つを返します。
幅およそ $\sqrt N$ で分割し、連続する完全ブロックの最頻値を前計算します。照会では両端の候補と出現位置を調べます。
構築後の領域は $O(N+1)$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `StaticRangeMode rm(a)` | `vl` から前計算 | $O(N\sqrt{N+1}+1)$ |
| `rm.size()` | `int` の長さ | $O(1)$ |
| `rm.mode(l,r)` | `optional<pair<ll,int>>` の値と出現回数。空区間は `nullopt` | $O(\sqrt{N+1})$ |

## 使用例

```cpp
StaticRangeMode rm({4,1,4,3});
auto answer=rm.mode(0,4);
assert(answer && answer->first==4 && answer->second==2);
```

## 関連問題

- [Library Checker — Static Range Mode Query](https://judge.yosupo.jp/problem/static_range_mode_query)
