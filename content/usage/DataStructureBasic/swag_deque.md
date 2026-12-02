# 区間集約付き deque（SWAG）

両端から出し入れできる列の集約を要素順に取得します。`SwagDeque<S,op,e> dq;` で空の列を作ります。`op(S a,S b)` は結合的で、`e()` は単位元です。非可換な演算にも対応します。

## API

### push_front / push_back

```cpp
void push_front(S x);
void push_back(S x);
```

要素 `x` を先頭・末尾に追加します。

**計算量**　償却 $O(1)$

### pop_front / pop_back

```cpp
void pop_front();
void pop_back();
```

先頭・末尾の要素を1個取り除きます。 取り出し側が空なら、反対側の要素を分け直します。このとき削除する1要素を飛ばして残りを集約します。全体で1要素なら、そのまま削除します。

**制約**

- 列は非空。

**計算量**　償却 $O(1)$

### front / back

```cpp
const S& front() const;
const S& back() const;
```

先頭・末尾の要素を `const S&` で参照します。列を更新したら参照を取り直します。

**制約**

- 列は非空。

**計算量**　$O(1)$

### all_prod

```cpp
S all_prod() const;
```

先頭から末尾に向かって `op` を適用した結果を返します。空なら `e()` を返します。

**計算量**　$O(1)$

### size / empty

```cpp
std::size_t size() const;
bool empty() const;
```

現在の要素数と空判定を返します。

**計算量**　各 $O(1)$。使用領域は保持した最大要素数を $N$ として $O(N)$。

## 使用例

```cpp
constexpr auto concat=[](const std::string& a,const std::string& b){return a+b;};
constexpr auto identity=[](){return std::string{};};
SwagDeque<std::string,concat,identity> dq;
dq.push_back("b"); dq.push_front("a"); dq.push_back("c");
dq.pop_front(); dq.pop_front();
if(dq.all_prod()!="c" || dq.front()!="c")std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/deque_operate_all_composite)
