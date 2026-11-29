# 2-SAT

真偽変数で表した節をすべて満たす割り当てを求めます。ここで `(i,f)` はリテラル $x_i=f$ を表し、`f=false` なら否定です。ACLと同じ引数順で `add_clause` を呼べます。

## API

### コンストラクタ

```cpp
explicit TwoSAT(int n);
```

0始まりで `n` 個の変数を作ります。変数0個・節0個でも充足可能です。

**制約**

- `0 <= n <= INT_MAX/2`

**計算量**　$O(1)$

### add_clause

```cpp
void add_clause(int i,bool f,int j,bool g);
```

$(x_i=f)\lor(x_j=g)$ を1節として追加します。

**制約**

- `0 <= i,j < n`。全操作で追加した節数は `INT_MAX/2` 以下。

**計算量**　償却 $O(1)$

### implies / force

```cpp
void implies(int i,bool f,int j,bool g);
void force(int i,bool f);
```

`implies` は「$x_i=f$ なら $x_j=g$」を1節として追加します。`force` は $x_i=f$ を必須にする1節を追加します。

**制約**

- 指定する変数は `[0,n)`。

**計算量**　各償却 $O(1)$

### satisfiable

```cpp
bool satisfiable();
```

全節を同時に満たせるなら `true` を返し、割り当てを記録します。含意グラフの隣接先を連続した配列に並べ、反復DFSで探索します。節の追加がない場合は、充足可能・不可能のどちらも前回の結果を再利用します。

**計算量**　変数数 $N$、節数 $M$ として初回と節追加後は時間・領域 $O(N+M)$。前回結果を再利用できるときは時間 $O(1)$。

### answer

```cpp
vector<bool> answer()const;
```

最後の充足判定で得た割り当てを返します。`answer()[i]` が $x_i$ の値です。

**制約**

- 最後に節を追加した後の `satisfiable()` が `true` であること。

**計算量**　$O(N)$

## 使用例

```cpp
TwoSAT sat(2);
sat.add_clause(0,false,1,true);
sat.implies(0,true,1,true);
sat.force(0,true);
if(!sat.satisfiable()||sat.answer()!=vector<bool>{true,true})std::abort();
if(!sat.satisfiable())std::abort();
sat.force(0,false);
if(sat.satisfiable()||sat.satisfiable())std::abort();
```

Library Checker の対応問題  [two_sat](https://judge.yosupo.jp/problem/two_sat)
