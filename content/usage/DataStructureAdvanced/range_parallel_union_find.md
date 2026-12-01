# 区間同士の一括Union-Find

[説明書の目次](../index.md) · [コード](../../../DataStructureAdvanced/range_parallel_union_find.cpp)

同じ長さの二つの区間を、位置が対応する頂点同士で一括併合します。

## 前提

頂点と区間の開始位置は0始まりです。`len` は非負で、両区間が `[0,N)` に収まる必要があります。空区間と区間の重なりを扱えます。
長さが $2^k$ の区間をレベルごとに管理し、すでに対応付けた区間を再分割せず処理します。
コールバックには併合後の代表頂点、吸収された代表頂点の順で渡します。同じ操作中にこの構造へ再入せず、必要な集計は外部で更新します。
$Q$ 回の一括併合は合計 $O((N\log(N+2)+Q)\alpha(N+1))$ とコールバックの実行時間です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `RangeParallelUnionFind uf(N)` | 頂点を孤立させて構築 | $O(N\log(N+2)+1)$ 時間・領域 |
| `uf.merge(a,b,len)` | `[a,a+len)` と `[b,b+len)` の各位置を併合 | 上記の総計算量 |
| `uf.merge(a,b,len,on_merge)` | 実際の併合ごとに `on_merge(leader,absorbed)` | 同上 |
| `uf.leader(v)` / `uf.same(u,v)` / `uf.size(v)` | 代表頂点 / 連結判定 / 成分の大きさ | 償却 $O(\alpha(N+1))$ |

## 使用例

```cpp
RangeParallelUnionFind uf(6);
int updates=0;
uf.merge(0,3,3,[&](int,int){++updates;});
assert(uf.same(1,4) && uf.size(2)==2 && updates==3);
```

## 関連問題

- [Library Checker — Range Parallel Unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind)
