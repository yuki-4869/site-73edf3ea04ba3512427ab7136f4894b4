# 区間過半数（点更新対応）

[説明書の目次](../index.md) · [コード](../../../DataStructureSegment/range_majority.cpp)

配列の点代入を処理しながら、区間の半分を超えて現れる値を取得します。

## 前提

添字は0始まりで、照会は半開区間 `[l,r)` です。長さは $2^{29}$ 以下です。
セグメント木で相殺による候補を求め、候補の位置を持つTreapで出現数を確認します。
更新値の事前登録は不要です。構築後の領域は $O(N+1)$、操作の期待計算量はTreapの乱数に対するものです。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `RangeMajority rm(a)` | `vl` から構築 | 期待 $O(N\log(N+2)+1)$ |
| `rm.size()` / `rm.get(i)` | `int` の長さ / `ll` の点の値 | $O(1)$ |
| `rm.set(i,x)` | 位置 `i` を `x` で上書き | 期待 $O(\log(N+2))$ |
| `rm.majority(l,r)` | `optional<ll>`。厳密な過半数がなければ `nullopt`。空区間も `nullopt` | 期待 $O(\log(N+2))$ |

## 使用例

```cpp
RangeMajority rm({4,1,4,3});
assert(rm.majority(0,3)==4);
rm.set(2,1);
assert(!rm.majority(0,4));
```

## 関連問題

- [Library Checker — Majority Voting](https://judge.yosupo.jp/problem/majority_voting)
