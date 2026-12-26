# 区間過半数（点更新対応）

[説明書の目次](../index.md) · [コード](../../../DataStructureSegment/range_majority.cpp)

配列の点代入を処理しながら、区間の半分を超えて現れる値を取得します。

## 前提

要素を1点ずつ変更しながら、区間内で半数を厳密に超える回数現れる値を調べます。値は `ll`。変更後に初めて現れる値も事前登録せずに使えます。

## API

### コンストラクタ / size

```cpp
RangeMajority rm(const vl& values);
int rm.size() const;
```

初期配列は `values` の順です。$N\le 2^{29}$。構築は期待 $O(N\log N)$、領域は $O(N)$。`size()` は長さを $O(1)$ で返します。

### get / set

| 呼び出し | 動作・返り値 | 計算量 |
| --- | --- | --- |
| `rm.get(i)` | `ll`。現在の `a[i]` | $O(1)$ |
| `rm.set(i,x)` | `a[i]=x` とする | 期待 $O(\log N)$ |

両方とも $0\le i<N$。

### majority

```cpp
std::optional<ll> rm.majority(int l, int r) const;
```

半開区間 `[l,r)` で出現回数が $(r-l)/2$ を超える値を返します。過半数がなければ `nullopt` です。ちょうど半数の値や空区間も `nullopt`。$0\le l\le r\le N$。時間は期待 $O(\log N)$。

セグメント木で異なる値の組を相殺して候補を求めます。相殺後に残った個数だけで過半数を超える場合は、その値を返します。それ以外は値ごとのTreapで出現数を確認します。

構築では同じ値の添字が必ず昇順に届きます。その値のTreapの右端に新しい添字を結合できるので、構築中の分割を省きます。

## nullopt の扱い

`majority(l,r)` は過半数を占める値がないときに `nullopt` を返します。`if (x)` は値の有無を調べるので、過半数の値が `0` でも真です。この例では値がすべて非負なので、答えがないときの出力に `-1` を使えます。

```cpp
RangeMajority rm({0,1,0,2});
auto x = rm.majority(0,3);
if (x) cout << *x << '\n';           // 0
else cout << -1 << '\n';
auto y = rm.majority(0,4);           // 0 はちょうど半数
assert(y == nullopt);
cout << y.value_or(-1) << '\n';      // -1
```

<!-- optional-reference -->

## 使用例

```cpp
RangeMajority rm({4,1,4,3});
assert(rm.majority(0,3)==4);
rm.set(2,1);
assert(!rm.majority(0,4));
```

## 関連問題

- [Library Checker — Majority Voting](https://judge.yosupo.jp/problem/majority_voting)
