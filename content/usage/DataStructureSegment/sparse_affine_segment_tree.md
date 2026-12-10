# 巨大配列のアフィン更新・区間和

[説明書の目次](../index.md) · [コード](../../../DataStructureSegment/sparse_affine_segment_tree.cpp)

初期値がすべて0の巨大な配列に対して、区間アフィン更新と区間和を処理します。

## 前提

長さ `N` の零配列を暗黙的に管理します。`N` は非負の `long long`。更新された区間のノードを作るため、非常に長い配列でも照会・更新できます。`Mint` は整数から構築できる剰余型で、既定は `mint` です。

## API

### コンストラクタ / size / nodes_used

| 呼び出し | 動作・返り値 |
| --- | --- |
| `SparseAffineSegmentTree<Mint> seg(N)` | 長さ `N` の全要素を0として初期化 |
| `seg.size()` | `ll`。初期に指定した長さ |
| `seg.nodes_used()` | `size_t`。確保済みの実ノード数。構築直後は0 |

各 $O(1)$。更新回数を $U$ とするとノード数は $O(U\log N)$、空木の管理に定数領域を使います。照会でノードは増えません。

### apply / set

```cpp
void seg.apply(ll l, ll r, Mint a, Mint b);
void seg.set(ll i, Mint x);
```

`apply` は `[l,r)` 内の各値に $v\gets av+b$ を適用します。後から適用した写像を先の結果に合成します。`set` は位置 `i` の値を `x` に置き換えます。

**制約**　$0\le l\le r\le N$、点操作は $0\le i<N$。**計算量**　各償却 $O(\log N)$。

### prod / all_prod / get

| 呼び出し | 返り値 `Mint` | 計算量 |
| --- | --- | --- |
| `seg.prod(l,r)` | 半開区間 `[l,r)` の和。空区間は0 | $O(\log N)$ |
| `seg.all_prod()` | 全区間の和 | $O(1)$ |
| `seg.get(i)` | 位置 `i` の値 | $O(\log N)$ |

添字の制約は更新操作と同じです。

区間更新・集計では、指定範囲が片方の子に収まるとき、その子だけをたどります。

遅延写像の乗数が0のノードは、区間全体が同じ値です。部分区間の照会でも祖先の写像を反映した値に重なる長さを掛け、その場で区間和が求まります。

## 使用例

```cpp
SparseAffineSegmentTree<> seg(1LL<<40);
seg.apply(5,10,1,3);
seg.apply(6,8,2,1);
assert(seg.prod(5,10)==23);
```

## 関連問題

- [Library Checker — Range Affine Range Sum (Large Array)](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array)
