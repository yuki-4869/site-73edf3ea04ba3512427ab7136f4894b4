# 整数キーの連想配列（IntHashMap）

[C++コード](../../../DataStructureBasic/int_hash_map.cpp)

整数キーを値に対応付けるハッシュ表です。未登録キーの検索、登録、削除に使います。

## 前提条件

`Key` は64ビット以下の整数型です。符号付き整数型の最小値を含め、キー型の全範囲を使えます。`T` は例外を投げずにムーブ構築できる型です。

内部容量を $C$、登録件数を $N$ とします。領域は $O(C)$。照会・更新の期待時間はキーが十分に分散する場合の値です。

## API

### コンストラクタ / reserve / clear

```cpp
IntHashMap<Key,T> m(std::size_t expected = 0);
IntHashMap<Key,T> m(std::size_t expected, std::uint64_t seed);
void m.reserve(std::size_t expected);
void m.clear();
```

`expected` は確保する登録件数の目安です。省略時のシードには時刻を使います。再現性が必要ならシードを渡せます。`reserve` は容量を縮めず、必要なら既存要素を新しい表へ移します。`clear` は全要素を削除し、容量を保持します。

**計算量**　構築は $O(\mathit{expected})$。予約に伴う再配置は新しい容量を $C'$ として期待 $O(C')$。成長が不要なら定数時間。クリアは $O(C)$。

### find / contains

```cpp
T* m.find(Key key);
const T* m.find(Key key) const;
bool m.contains(Key key) const;
```

`find` は登録済みの値へのポインタを返します。未登録なら `nullptr`。`contains` は登録の有無を返します。両操作とも表に要素を追加せず、期待 $O(1)$。

### operator[] / insert_or_assign / erase

| 呼び出し | 動作・返り値 | 計算量 |
| --- | --- | --- |
| `m[key]` | `T&`。未登録のときだけ `T{}` を挿入して参照を返す。`T` の既定構築が必要 | 期待償却 $O(1)$ |
| `m.insert_or_assign(key,value)` | 値を入れて新規登録なら `true`、上書きなら `false`。`T` のムーブ代入が必要 | 期待償却 $O(1)$ |
| `m.erase(key)` | 登録を削除できれば `true`、未登録なら `false` | 期待 $O(1)$ |

再配置・削除・クリアで要素の位置が変わる場合があります。保持したポインタ・参照が必要なら操作後に取得し直します。分布が偏る場合、再配置を除く1回の探索や削除は最悪 $O(N)$ です。

### size / empty

`m.size()` は登録数を `size_t` で、`m.empty()` は登録数が0かを `bool` で返します。どちらも $O(1)$。

## 計算方法

線形探索の開番地法で、負荷率を $1/2$ 以下に保ちます。削除時には後続の探索列を詰め、削除したスロットで他のキーの探索が途切れないようにします。

挿入時に見つけた空き位置は、表を拡張する場合だけ探し直します。

`operator[]` は未登録の値を格納先で直接値初期化します。サイズの大きい型やムーブに要素数分の処理が必要な型でも、新規登録のための一時オブジェクトからのムーブを省けます。

## 使用例

```cpp
IntHashMap<ll,ll> frequency(100);
++frequency[-5];
++frequency[-5];
const auto& read_only=frequency;
const ll* count=read_only.find(-5);
assert(count&&*count==2&&read_only.find(0)==nullptr);
assert(frequency.insert_or_assign(0,4));
assert(!frequency.insert_or_assign(0,7)&&frequency[0]==7);
assert(frequency.erase(0)&&!frequency.contains(0));
```

## 関連問題

- [Library Checker — Associative Array](https://judge.yosupo.jp/problem/associative_array)
