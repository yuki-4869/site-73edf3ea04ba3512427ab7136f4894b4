# 床商の区間列挙

整数除算の商が変化する境界だけを列挙します。商で値をまとめる数え上げに使えます。

## API

### enumerate_quotients

```cpp
template<class F> void enumerate_quotients(uint64_t n,F&& visit);
```

$1\le i\le n$ で $\lfloor n/i\rfloor$ が一定になる最大区間ごとに `visit(l,r,quotient)` を呼びます。`[l,r]` は**両端を含み**、区間内の整数は `r-l+1` 個です。呼び出し順は左端の昇順、商の降順。$n=0$ なら呼び出しません。

**制約**

- コールバックは `uint64_t` の引数3つを受け取れること。

**計算量**　コールバックを除き時間 $O(\sqrt{n+1})$、追加領域 $O(1)$。

前半では商が毎回変わるため各区間の長さは1です。後半では商が1ずつ減る性質を使い、各区間の右端だけを整数除算で求めます。

## 使用例

```cpp
vector<uint64_t> quotients;
enumerate_quotients(10,[&](uint64_t l,uint64_t r,uint64_t q){
    quotients.push_back(q);
});
if(quotients!=vector<uint64_t>{10,5,3,2,1})std::abort();
```

Library Checker の対応問題  [enumerate_quotients](https://judge.yosupo.jp/problem/enumerate_quotients)
