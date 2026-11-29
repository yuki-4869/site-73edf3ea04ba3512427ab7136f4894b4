# 2-SAT

## API

`TwoSAT sat(n);` で0始まりの変数を `n` 個作ります。`(i,f)` は $x_i=f$ を表すリテラルです。追加した節はすべて同時に満たす必要があります。

| 操作 | 返り値と内容 |
| --- | --- |
| `sat.add_clause(i,f,j,g)` | `void`。$(x_i=f)\lor(x_j=g)$ を追加 |
| `sat.implies(i,f,j,g)` | `void`。$x_i=f$ なら $x_j=g$ を追加 |
| `sat.force(i,f)` | `void`。$x_i=f$ を追加 |
| `sat.satisfiable()` | `bool`。充足可能か |
| `sat.answer()` | `vector<bool>`。割り当てを1つ取得 |

`answer()` は最後の節の追加以降に `satisfiable()` が `true` を返した後に使います。変数数・節数はそれぞれ `INT_MAX/2` 以下です。

## 計算量

含意グラフの強連結成分を反復 DFS で求めます。変数数 $N$、節数 $M$ として、構築と解のコピーは $O(N)$、節の追加は償却 $O(1)$、充足判定と全体の領域は $O(N+M)$ です。

## 使用例

```cpp
TwoSAT sat(2);
sat.add_clause(0,false,1,true);
sat.implies(0,true,1,true);
sat.force(0,true);
if(!sat.satisfiable()||sat.answer()!=vector<bool>{true,true})std::abort();
```

Library Checker の対応問題  [two_sat](https://judge.yosupo.jp/problem/two_sat)
