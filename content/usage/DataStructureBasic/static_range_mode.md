# 静的区間最頻値

[説明書の目次](../index.md) · [コード](../../../DataStructureBasic/static_range_mode.cpp)

更新のない配列で、任意の区間の最頻値とその出現回数を取得します。

## 前提

構築時に渡した配列を固定し、区間内でもっとも多く現れる値とその頻度を調べます。添字は0始まりです。

## API

### コンストラクタ / size

```cpp
StaticRangeMode rm(const vl& a);
int rm.size() const;
```

入力配列について、ブロック単位の最頻値と、値ごとの出現位置を前計算します。要素数を $N$ として構築時間 $O(N\sqrt N)$、領域 $O(N)$。`size()` は入力配列長を $O(1)$ で返します。

### mode

```cpp
std::optional<std::pair<ll,int>> rm.mode(int l, int r) const;
```

半開区間 `[l,r)` の `{最頻値,出現回数}` を返します。最頻値が複数ならいずれか1つで、空区間なら `nullopt` です。$0\le l\le r\le N$。時間 $O(\sqrt N)$。

出現位置の構築では、値域の幅が配列長以下なら度数表を使います。広い値域では値と位置を組にして並べ、各要素の座標圧縮と出現順を同時に求めます。

## nullopt の扱い

`mode(l,r)` は空区間だけで `nullopt` を返します。値があれば `ans->first` が最頻値、`ans->second` が出現回数です。最頻値が `0` でも両方を取得できます。

```cpp
StaticRangeMode rm({0,4,0});
auto ans = rm.mode(0,3);
if (ans) cout << ans->first << ' ' << ans->second << '\n';  // 0 2
else cout << "Empty\n";
assert(!rm.mode(1,1));
```

<!-- optional-reference -->

## 使用例

```cpp
StaticRangeMode rm({4,1,4,3});
auto answer=rm.mode(0,4);
assert(answer && answer->first==4 && answer->second==2);
```

## 関連問題

- [Library Checker — Static Range Mode Query](https://judge.yosupo.jp/problem/static_range_mode_query)
