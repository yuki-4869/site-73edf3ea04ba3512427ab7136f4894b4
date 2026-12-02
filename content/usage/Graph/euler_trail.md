# オイラー路・閉路

[説明書の目次](../index.md) · [コード](../../../Graph/euler_trail.cpp)

すべての辺をちょうど1回使うオイラー路またはオイラー閉路の頂点列を返します。

型エイリアス・マクロとコードの置き方は [共通設定](../common.md) を参照してください。

**記号**

N=n、M=e.size()。入力eは値渡しでコピーされます。

**共通の前提**

- n>=1。eの各端点は0..n-1。多重辺・自己ループを許容。directed=falseは無向、trueは有向。

## EulerTrail

```cpp
vector<ll> EulerTrail(ll n,vector<pair<ll,ll>> e,bool directed=false);
```

存在すれば長さM+1の頂点列を返します。全辺を使う路を構成できない場合は空vector。辺0本でn>=1の場合は {0}。列の順序は入力の辺順に依存します。次数条件を先に確認し、連続配列に並べた隣接辺をHierholzer法で走査します。無向版では各辺の使用済みフラグを持ちます。

**計算量**

- O(N+M)。

## 隣接リスト入力

```cpp
vl EulerTrail(const graph& g, bool directed = false);
vl EulerTrail(const Graph& g, bool directed = false);
```

頂点数は1以上。`directed=true` なら項目ごとに有向辺1本、`false` なら各無向辺を両方向に登録します。無向の自己ループ1本は同じ行に2項目で指定します。`Graph` の重みは使いません。

全辺をちょうど1回通れる場合は長さ $M+1$ の頂点列を返します。条件を満たせない場合は空配列で、辺が0本なら頂点0だけの列です。時間・追加領域 $O(N+M)$。

探索中のスタックと確定済みの頂点列は、1本の配列を両端から使って格納します。有向版の隣接配列には行き先を直接格納します。

## 使用例

必要な定義を用意して、次の処理を `main` 内で実行します。`assert` で結果を確認しています。

```cpp
vector<pair<ll,ll>> edges={{0,1},{1,2},{2,0}};
auto p=EulerTrail(3,edges);
assert(p.size()==4 && p.front()==p.back());
assert(EulerTrail(4,{{0,1},{2,3}}).empty());

{
    graph input={{1},{2},{0}};
    const auto cycle=EulerTrail(input,true);
    assert((cycle==vl{0,1,2,0}));
}
```

## メモリ

O(N+M)。

## 使用例の確認状況

GCC 13.3.0、`-std=c++23` とACLで、掲載例のコンパイル・実行および `assert` の成功を確認しました。

元コードの未修正時の結果・検証条件は [C++23での確認結果](../validation.md) を参照してください。
