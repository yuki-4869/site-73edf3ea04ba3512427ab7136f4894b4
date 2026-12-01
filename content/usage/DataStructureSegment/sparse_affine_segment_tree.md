# 巨大配列のアフィン更新・区間和

[説明書の目次](../index.md) · [コード](../../../DataStructureSegment/sparse_affine_segment_tree.cpp)

初期値がすべて0の巨大な配列に対して、区間アフィン更新と区間和を処理します。

## 前提

長さは非負の `long long`、添字は0始まりで範囲は半開です。動的セグメント木が必要なノードだけを確保します。
`Mint` は `long long` から構築可能な剰余型です。既定の `mint` を `codecf` では既存の `<atcoder/modint>` を使います。
変更の処理が遅延タグを保持し、照会は親のタグを引数で渡して評価します。更新回数 $U$ に対し領域は $O(1+U\log(N+2))$ です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `SparseAffineSegmentTree<Mint> seg(N)` | 全要素0の長さ `N` で構築 | $O(1)$ |
| `seg.size()` / `seg.nodes_used()` | `ll` の長さ / `size_t` の確保ノード数 | $O(1)$ |
| `seg.apply(l,r,a,b)` | 区間の全要素を `a*x+b` に変更 | 償却 $O(\log(N+2))$ |
| `seg.set(i,x)` / `seg.get(i)` | 点代入 / `Mint` の点取得 | $O(\log(N+2))$。代入は償却 |
| `seg.prod(l,r)` / `seg.all_prod()` | `Mint` の区間和 / 全体和 | $O(\log(N+2))$ / $O(1)$ |

## 使用例

```cpp
SparseAffineSegmentTree<> seg(1LL<<40);
seg.apply(5,10,1,3);
seg.apply(6,8,2,1);
assert(seg.prod(5,10)==23);
```

## 関連問題

- [Library Checker — Range Affine Range Sum (Large Array)](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array)
