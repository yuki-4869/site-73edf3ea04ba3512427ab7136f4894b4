# ビーム探索の経路復元

各状態に親IDと操作を保存し、選んだ状態の操作列を復元します。[候補選択](beam_selection.md) と組み合わせる場合、候補の親は前層内の添字なので `previous_ids[candidate.parent]` から履歴IDを求めます。状態本体を保存せずに、複数の枝が同じ親の履歴を共有できます。

## API

### 構築・ID

```cpp
using NodeId = std::size_t;
static constexpr NodeId root();
std::size_t size() const;
```

`ahc::BeamTrace<Move> trace;` で空の履歴を作ります。根IDは0。追加したノードは1から連番で、`size()` に根は含まれません。

**計算量**　いずれも $O(1)$

### reserve

```cpp
void reserve(std::size_t count);
```

根を除くノード数 `count` に備えて領域を予約します。

**計算量**　再確保のとき $O(\text{size})$

### append

```cpp
NodeId append(NodeId parent, Move move);
```

`parent` から `move` で進んだ状態を登録し、新しいIDを返します。

**制約**

- 親IDは根または同じ履歴の登録済みノード。

**計算量**　償却 $O(1)$

### path

```cpp
std::vector<Move> path(NodeId node) const;
```

根から `node` までの操作を実行順にコピーして返します。根の経路は空です。操作型 `Move` をコピーできる必要があります。

**制約**

- 取得対象は根または同じ履歴の登録済みノード。

**計算量**　経路長を $L$ として $O(L+1)$

### clear

```cpp
void clear();
```

根を除く全ノードを破棄します。以前のIDは以降の経路復元に使えません。

**計算量**　$O(\text{size})$

## 使用例

```cpp
ahc::BeamTrace<char> trace;
auto first = trace.append(trace.root(),'D');
auto alternative = trace.append(trace.root(),'R');
auto best = trace.append(first,'R');
assert(trace.path(alternative) == vector<char>{'R'});
assert(trace.path(best) == (vector<char>{'D','R'}));
```
