# 区間同士の一括Union-Find

[説明書の目次](../index.md) · [コード](../../../DataStructureAdvanced/range_parallel_union_find.cpp)

同じ長さの二つの区間を、位置が対応する頂点同士で一括併合します。

## 前提

すべての頂点が孤立した状態から、同じ長さの2区間を位置ごとに併合します。頂点は0始まり。2区間は重なっていても構いません。

## API

### コンストラクタ

```cpp
RangeParallelUnionFind uf(int n);
```

$n$ 頂点を初期化します。$n\ge0$。時間・領域は $O(N\log N)$。

### merge

```cpp
void uf.merge(int a, int b, int len);
template<class F>
void uf.merge(int a, int b, int len, F on_merge);
```

すべての $0\le i<\mathit{len}$ について頂点 `a+i` と `b+i` を併合します。$a,b,\mathit{len}\ge0$、$a+\mathit{len},b+\mathit{len}\le N$。空区間は無操作です。

コールバックを渡した場合は、異なる頂点成分が実際に併合されるたびに `on_merge(leader, absorbed)` を呼びます。第1引数は併合後の代表、第2引数は吸収された側の旧代表です。呼び出し時点では併合済みです。同じ構造への再入は避けます。

**計算量**　$Q$ 回の一括併合の合計が $O((N\log N+Q)\alpha(N))$ とコールバック実行時間の和です。1回ごとにこの時間がかかるという意味ではありません。

### leader / same / size

`uf.leader(v)` は代表の頂点番号、`uf.same(u,v)` は連結判定、`uf.size(v)` は成分の頂点数です。各操作は償却 $O(\alpha(N))$。

## 使用例

```cpp
RangeParallelUnionFind uf(6);
int updates=0;
uf.merge(0,3,3,[&](int,int){++updates;});
assert(uf.same(1,4) && uf.size(2)==2 && updates==3);
```

## 関連問題

- [Library Checker — Range Parallel Unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind)
