# 両端優先度付きキュー

[説明書の目次](../index.md) · [コード](../../../DataStructureBasic/double_ended_priority_queue.cpp)

最小値と最大値を同時に管理するmin-max heapです。重複する値も要素ごとに保持します。

## 前提

順序は `Compare` で定めます。既定の `std::less<T>` は昇順です。比較は狭義弱順序にしてください。
`min`、`max`、`pop_min`、`pop_max` は空でないときに使います。返された参照は追加・削除をまたいで保持しません。
要素の比較・コピー・移動を定数時間とし、保持領域は $O(N+1)$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `DoubleEndedPriorityQueue<T,Compare> q(v={},compare={})` | 初期要素を受け取って構築 | 構築 $O(N+1)$ |
| `q.size()` / `q.empty()` | `size_t` の要素数 / `bool` の空判定 | $O(1)$ |
| `q.push(x)` | 値を一つ追加 | 償却 $O(\log(N+2))$ |
| `q.min()` / `q.max()` | 最小・最大の `const T&` | $O(1)$ |
| `q.pop_min()` / `q.pop_max()` | 最小・最大を一つ削除して `T` で返す | $O(\log(N+2))$ |

## 使用例

```cpp
DoubleEndedPriorityQueue<ll> q({3,1,3});
q.push(8);
assert(q.pop_min()==1 && q.pop_max()==8 && q.size()==2);
```

## 関連問題

- [Library Checker — Double-Ended Priority Queue](https://judge.yosupo.jp/problem/double_ended_priority_queue)
- 最大値と最小値を同時に参照する関連例 [ABC253 C](https://atcoder.jp/contests/abc253/tasks/abc253_c)。同問は値指定の削除も含みます。
