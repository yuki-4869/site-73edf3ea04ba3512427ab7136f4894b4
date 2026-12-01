# 整数キーの連想配列（IntHashMap）

[C++コード](../../../DataStructureBasic/int_hash_map.cpp)

整数キーを値に対応付けるハッシュ表です。未登録キーの検索、登録、削除に使います。

## 前提条件

- `Key` は64ビット以下の整数型です。符号付き整数の最小値を含め、型の全範囲を使えます。
- `T` は例外を投げずにムーブ構築できる型です。`m[key]` では既定構築、`insert_or_assign` では代入も使います。
- `find` のポインタと `operator[]` の参照は、再配置・削除・クリアで無効になる場合があります。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `IntHashMap<Key,T> m(expected=0,seed=自動)` | 空の表を作り、登録予定数を確保。seedは省略可 | $O(expected+1)$ |
| `m.size()` | `size_t`。登録件数 | $O(1)$ |
| `m.empty()` | `bool`。登録件数が0か | $O(1)$ |
| `m.reserve(expected)` | 予定件数までの容量を確保 | 期待 $O(expected+C)$。成長時のみ再配置 |
| `m.clear()` | 全要素を削除し、容量を保持 | $O(C)$ |
| `m.find(key)` | `T*` または `const T*`。未登録なら `nullptr` | 期待 $O(1)$ |
| `m.contains(key)` | `bool`。登録済みか | 期待 $O(1)$ |
| `m[key]` | `T&`。未登録なら `T{}` を挿入 | 期待償却 $O(1)$ |
| `m.insert_or_assign(key,value)` | `bool`。新規登録なら真、上書きなら偽 | 期待償却 $O(1)$ |
| `m.erase(key)` | `bool`。登録済みの要素を削除できれば真 | 期待 $O(1)$ |

## 計算方法

$C$ は内部容量です。開番地法の線形探索を用い、負荷率を $1/2$ 以下に保ちます。削除後は、探索が途中で途切れないように後続の要素を詰めます。ハッシュが偏ると各探索は最悪 $O(C)$ です。領域は $O(C)$ です。

## 使用例

```cpp
IntHashMap<ll,ll> frequency(100);
++frequency[-5];
++frequency[-5];
const ll* count=frequency.find(-5);
if(!count||*count!=2||frequency.contains(0))std::abort();
```

## 関連問題

- [Library Checker — Associative Array](https://judge.yosupo.jp/problem/associative_array)
