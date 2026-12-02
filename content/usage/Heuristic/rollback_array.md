# 巻き戻せる配列

配列の一点代入を履歴に保存し、同じ配列の過去の状態まで巻き戻します。履歴の枝を捨てたら、その先で取得したスナップショットも破棄します。

## API

### コンストラクタ・Snapshot

```cpp
explicit RollbackArray(std::size_t n, T initial = T{});
explicit RollbackArray(std::vector<T> values);
using Snapshot = std::size_t;
```

`(n,initial)` は全要素を同じ値に設定し、`(values)` は初期配列を受け取ります。`Snapshot` は履歴の長さを表す型です。

**計算量**　要素数を $N$ として $O(N)$。配列をムーブして渡す場合は $O(1)$。

### size / get

```cpp
std::size_t size() const;
T get(std::size_t index) const;
```

配列長と、指定位置の値のコピーを返します。

**制約**

- `get` の添字は `[0,size())`。

**計算量**　$O(1)$（値のコピーが定数時間の場合）

### snapshot / set

```cpp
Snapshot snapshot() const;
void set(std::size_t index, T value);
```

現在の位置を `snapshot()` で記録します。`set` は位置 `index` を `value` で上書きし、同じ値でも更新前の履歴を1件積みます。

**制約**

- `set` の添字は `[0,size())`。

**計算量**　取得 $O(1)$、更新は償却 $O(1)$

### rollback / clear_history

```cpp
void rollback(Snapshot version);
void clear_history();
```

`rollback(version)` はそこから先の代入を逆順に取り消します。`clear_history()` は値を保ったまま履歴を破棄し、現在位置を履歴の始点にします。

**制約**

- 巻き戻し先は同じ配列の現在の履歴上のスナップショット。

**計算量**　取り消し・破棄の件数に比例。

履歴へ記録する際は、ムーブ構築・代入がともに例外を投げない型なら旧値を移します。復元では、ムーブ代入が例外を投げない型なら履歴から値を移します。

## 使用例

```cpp
ahc::RollbackArray board(vector<int>{3,1,4});
const auto before = board.snapshot();
board.set(0,board.get(1));
board.set(2,7);
assert(board.get(2) == 7);
board.rollback(before);
assert(board.get(0) == 3 && board.get(2) == 4);
```
