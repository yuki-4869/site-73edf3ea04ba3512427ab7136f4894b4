# 区間ソート・区間積（SortableSegmentTree）

[C++コード](../../../DataStructureSegment/sortable_segment_tree.cpp)

キーと値の組を区間ごとに並べ替え、現在の並び順で区間積を取得します。

## 前提条件

- 添字は0始まり、区間は半開区間 `[l,r)` です。入力・更新後のキーはすべて相異なるものを使います。
- キーは `uint64_t` で $0\le key<2^B$、`bits=B` は $0\le B\le64$ です。
- `op(S,S)` は結合的、`e()` は単位元です。積は左から右へ合成し、非可換でも使えます。
- `codecf` では `<atcoder/segtree>` を有効にします。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `SortableSegmentTree<S,op,e> seg(values,bits=31)` | `vector<pair<uint64_t,S>>` を現在の並び順で構築 | $O(N(B+1)+1)$ |
| `seg.size()` | `int`。要素数 | $O(1)$ |
| `seg.get(i)` | `pair<uint64_t,S>`。位置 $i$ のキーと値 | $O(B+\log(N+2))$ |
| `seg.set(i,key,value)` | 位置 $i$ のキー・値を更新 | $O(B+\log(N+2))$ |
| `seg.prod(l,r)` | `S`。半開区間の積。空なら `e()` | $O(B+\log(N+2))$ |
| `seg.all_prod()` | `S`。全体の積 | $O(1)$ |
| `seg.sort(l,r,descending=false)` | キーで昇順に整列。`true` なら降順 | 下記の合計計算量 |

## 計算方法

昇順または降順になったブロックをビットTrieで管理し、ACLのsegtreeでブロック積を管理します。照会やソートで境界を分割し、ソート対象のブロックを併合します。$Q$ 操作を含む時間は合計 $O((N+Q)(B+\log(N+2))+1)$、領域は $O(N(B+1)+1)$ です。計算量はモノイド演算が定数時間の場合です。

## 使用例

```cpp
auto join=[](string a,string b){return a+b;};
auto unit=[](){return string{};};
SortableSegmentTree<string,join,unit> seg({{4,"a"},{1,"b"},{3,"c"}},4);
seg.sort(0,3);
if(seg.all_prod()!="bca"||seg.get(1).first!=3)std::abort();
seg.sort(1,3,true);
if(seg.prod(1,3)!="ac")std::abort();
```

## 関連問題

- [Library Checker — Point Set Range Sort Range Composite](https://judge.yosupo.jp/problem/point_set_range_sort_range_composite)
