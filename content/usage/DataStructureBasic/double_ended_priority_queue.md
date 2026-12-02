# 両端優先度付きキュー

[説明書の目次](../index.md) · [コード](../../../DataStructureBasic/double_ended_priority_queue.cpp)

最小値と最大値を同時に管理するmin-max heapです。重複する値も要素ごとに保持します。

## 前提

比較関数 `Compare` には狭義弱順序を与えます。既定の `std::less<T>` では昇順です。比較上等しい値も要素ごとに保持します。

## API

### コンストラクタ

```cpp
DoubleEndedPriorityQueue<T,Compare> q(
    std::vector<T> values = {}, Compare compare = Compare{});
```

`values` の全要素を含むキューを構築します。要素数を $N$ として時間・領域 $O(N)$。初期値を省略すると空です。

### push / min / max

| 呼び出し | 動作・返り値 | 計算量 |
| --- | --- | --- |
| `q.push(value)` | 値を1個追加 | 償却 $O(\log N)$ |
| `q.min()` | 比較順の先頭の値を `const T&` で取得 | $O(1)$ |
| `q.max()` | 比較順の末尾の値を `const T&` で取得 | $O(1)$ |

両端の取得には非空のキューが必要です。取得した参照は変更操作をまたいで保持せず、必要な値はコピーします。

### pop_min / pop_max

`q.pop_min()` は先頭、`q.pop_max()` は末尾の値を1個削除し、`T` で返します。非空であることが必要で、時間は各 $O(\log N)$。要素が1個ならどちらもその要素を返して空になります。

### size / empty

`q.size()` は `size_t` の要素数、`q.empty()` は `bool` の空判定。各 $O(1)$。計算量は比較・コピー・移動を定数時間として数えます。

下へ移す途中では、両方の子に孫がそろっていれば、同じ種類の段にある4個の孫から移動先を選びます。

## 使用例

```cpp
DoubleEndedPriorityQueue<ll> q({3,1,3});
q.push(8);
assert(q.pop_min()==1 && q.pop_max()==8 && q.size()==2);
```

## 関連問題

- [Library Checker — Double-Ended Priority Queue](https://judge.yosupo.jp/problem/double_ended_priority_queue)
- 最大値と最小値を同時に参照する関連例 [ABC253 C](https://atcoder.jp/contests/abc253/tasks/abc253_c)。同問は値指定の削除も含みます。
