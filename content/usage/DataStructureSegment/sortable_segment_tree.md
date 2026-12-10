# 区間ソート・区間積（SortableSegmentTree）

[C++コード](../../../DataStructureSegment/sortable_segment_tree.cpp)

キーと値の組を区間ごとに並べ替え、現在の並び順で区間積を取得します。

## 前提条件

- 添字は0始まり。点操作は $0\le i<N$、区間操作は $0\le l\le r\le N$ の半開区間 `[l,r)` を使います。
- 現在のキーはすべて相異なる必要があります。キーは `uint64_t`、範囲は $0\le key<2^B$。`bits=B` は $0\le B\le64$ です。
- `op(S,S)` は結合律を満たし、`e()` は単位元を返します。積は現在の位置順です。`codecf` では `<atcoder/segtree>` を有効にします。

## API

### コンストラクタ

```cpp
SortableSegmentTree<S, op, e> seg(
    const std::vector<std::pair<std::uint64_t,S>>& values, int bits = 31);
```

キー・値の組を `values` の順に並べます。構築時に整列は行いません。$N=\mathit{values.size()}$ は $2^{28}$ 以下です。キーTrieの根を含む層数を $H=B+1$ とすると、構築時間・領域は $O(NH)$。

### get / set / size

| 呼び出し | 動作・返り値 | 計算量 |
| --- | --- | --- |
| `seg.get(i)` | `pair<uint64_t,S>`。現在の位置 `i` のキーと値 | $O(H+\log N)$ |
| `seg.set(i,key,value)` | 位置 `i` のキーと値を置き換える。置換後も他の位置のキーと重複しないこと | $O(H+\log N)$ |
| `seg.size()` | `int`。配列長 | $O(1)$ |

### prod / all_prod

```cpp
S seg.prod(int l, int r);
S seg.all_prod() const;
```

区間または全体の値を現在の左から右の順に合成します。空区間の積は `e()` です。`prod` は論理上の配列を変えず、内部ブロックの境界を分けます。時間はそれぞれ $O(H+\log N)$、$O(1)$。

### sort

```cpp
void seg.sort(int l, int r, bool descending = false);
```

`[l,r)` 内のキー・値の組をキーの昇順に並べ替えます。`descending=true` なら降順です。区間外の組とキー・値の対応は保たれます。

**計算量**　1回のソートでは区間内にあるブロックを複数併合し得ます。全 $Q$ 操作と構築を合わせて $O((N+Q)(H+\log N))$。`op` と `e` を定数時間として数えます。

## 計算方法

昇順・降順のブロックをビットTrieで保持し、ブロック積をACLのsegtreeで管理します。ソートでブロックを併合し、点変更や区間境界の照会で高々定数個の新しいブロックに分けます。

`sort` の対象が既に同じ向きで整列した1ブロックに含まれるときは、ブロック先頭の探索だけで終了します。この場合は $O(\log N)$ 時間で、Trieの分割・併合は発生しません。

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
