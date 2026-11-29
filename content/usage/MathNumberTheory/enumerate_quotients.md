# 床商の区間列挙

## API

`enumerate_quotients(n,visit)` は $1\le i\le n$ に対し、$\lfloor n/i\rfloor$ が一定の最大区間ごとに `visit(l,r,q)` を呼びます。戻り値は `void`。区間は**両端を含む** `[l,r]` で、$l$ の昇順かつ商 $q$ の降順です。

`n` とコールバックの3引数は `uint64_t`。$n=0$ ではコールバックを呼びません。区間の個数は `r-l+1` です。

## 計算量

左端 $l$ で商 $q=n/l$ を計算し、その商の右端 $r=n/q$ まで飛びます。コールバックの処理を除く時間は $O(\sqrt{n+1})$、追加領域は $O(1)$ です。

## 使用例

```cpp
vector<uint64_t> quotients;
enumerate_quotients(10,[&](uint64_t l,uint64_t r,uint64_t q){
    quotients.push_back(q);
});
if(quotients!=vector<uint64_t>{10,5,3,2,1})std::abort();
```

Library Checker の対応問題  [enumerate_quotients](https://judge.yosupo.jp/problem/enumerate_quotients)
