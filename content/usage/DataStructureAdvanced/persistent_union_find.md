# 完全永続 Union-Find

過去の版の連結性を照会したり、任意の版に新しい連結を追加したりできます。空の連結関係を `PersistentUnionFind::Version{}` で表します。頂点は0始まりです。

## API

### コンストラクタ・Version

```cpp
explicit PersistentUnionFind(int n);
Version() = default;
```

`n` 頂点の管理オブジェクトを構築します。初期版は全頂点が孤立しています。保持する版以外は同じ管理オブジェクトから得た値を使います。

**制約**

- `n >= 0`

**計算量**　構築と版の作成・コピー $O(1)$

### merge

```cpp
Version merge(Version v, int a, int b);
```

版 `v` の頂点 `a,b` を結んだ新しい版を返します。すでに連結なら同じ版を返します。以降の照会・併合には元の版も使えます。二つの代表頂点を更新する経路が重なる部分は、一度だけ複製します。

**制約**

- `a,b` は `[0,n)`。

**計算量**　時間 $O(\log^2(N+2))$。併合時の追加領域 $O(\log(N+2))$。

### leader / same / size

```cpp
int leader(Version v, int x) const;
bool same(Version v, int x, int y) const;
int size(Version v, int x) const;
```

版 `v` で代表頂点、2頂点の連結判定、連結成分の頂点数を返します。

**制約**

- 引数の頂点は `[0,n)`。

**計算量**　各 $O(\log^2(N+2))$。実際に併合した回数を $U$ とする全体の領域は $O(1+U\log(N+2))$。

## 使用例

```cpp
PersistentUnionFind uf(3);
PersistentUnionFind::Version empty;
auto a=uf.merge(empty,0,1), b=uf.merge(empty,1,2);
if(!uf.same(a,0,1) || uf.same(a,0,2) || uf.size(b,1)!=2 || uf.same(empty,0,1))std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/persistent_unionfind)
