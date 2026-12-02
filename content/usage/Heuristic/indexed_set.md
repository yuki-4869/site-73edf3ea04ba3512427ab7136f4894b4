# 整数IDの動的集合

範囲 $[0,U)$ の整数を持つ集合です。ランダムに要素を選ぶ用途では非空を確認し、`values()` の添字を一様に選びます。

## API

### コンストラクタ

```cpp
explicit IndexedSet(int universe);
```

`universe` を上限とする空集合を作ります。

**制約**

- `universe >= 0`

**計算量**　時間・領域 $O(U)$

### size / empty

```cpp
int size() const;
bool empty() const;
```

集合の要素数と空判定を返します。

**計算量**　$O(1)$

### values

```cpp
std::span<const int> values() const;
```

保持中の全要素を `span` で参照します。削除では末尾と入れ替えるため順序は変わります。集合を更新した後は参照を取り直します。

**計算量**　取得 $O(1)$、全走査 $O(\text{size})$

### contains / insert / erase

```cpp
bool contains(int value) const;
bool insert(int value);
bool erase(int value);
```

`contains` は所属判定。`insert` と `erase` は集合が変わったときに `true`、すでに挿入済みまたは未登録なら `false`。

**制約**

- `0 <= value < universe`

**計算量**　挿入は償却 $O(1)$。所属判定と削除は $O(1)$。

### clear

```cpp
void clear();
```

全要素を取り除きます。同じ範囲に再度追加できます。

**計算量**　削除する要素数に比例。

保持要素数が $U/4$ を超えるときは、添字表の連続領域を一括で初期化します。

## 使用例

```cpp
ahc::IndexedSet vacant(10);
for (int id : {2,4,8}) vacant.insert(id);
vacant.erase(4);
assert(!vacant.contains(4) && vacant.size() == 2);
auto ids = vacant.values();
assert(ids[0] == 2 && ids[1] == 8);
```
