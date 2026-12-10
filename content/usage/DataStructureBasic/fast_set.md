# 整数の前後探索（FastSet）

[実装](../../../DataStructureBasic/fast_set.cpp)

密な整数範囲の集合に対し、追加・削除・直前／直後の値の探索を行います。

## 前提・制約

固定値域は $[0,N)$。要素は重複しません。contains、insert、erase の引数は値域内にします。next と prev は範囲外の引数も使えます。両方とも引数と同じ値があればそれを返します。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `FastSet s(N=0)` | 空集合を構築。 | 時間・64ビットワード数 $O(1+N/64)$ |
| `s.universe_size()` | int。値域の大きさ $N$。 | $O(1)$ |
| `s.size()` / `s.empty()` | int。登録数 / bool。空か。 | $O(1)$ |
| `s.contains(x)` | bool。値 $x$ があるか。 | $O(1)$ |
| `s.insert(x)` | bool。新しく追加したか。 | $O(D)$ |
| `s.erase(x)` | bool。実際に削除したか。 | $O(D)$ |
| `s.next(x)` | int。$x$ 以上の最小値。なければ $N$。 | $O(D)$ |
| `s.prev(x)` | int。$x$ 以下の最大値。なければ $-1$。 | $O(D)$ |

## アルゴリズム

64ビットごとの存在ビットを持ち、上の段では「下の段のワードが空でないか」を1ビットで記録します。更新で空かどうかが変わった場合だけ上へ伝播します。探索では条件を満たす非空ブロックを上の段で見つけ、そのブロックの端の要素まで降ります。段数を含む係数を $D=1+\log_{64}(N+1)$ とします。

## 使用例

```cpp
FastSet s(200);
assert(s.insert(2)&&s.insert(120)&&!s.insert(2));
assert(s.next(3)==120&&s.prev(119)==2);
assert(s.erase(120)&&s.next(3)==200&&s.size()==1);
```

## 練習問題

[Library Checker — Predecessor Problem](https://judge.yosupo.jp/problem/predecessor_problem)

## 参考

- [maspypy/library — ds/fastset.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/ds/fastset.hpp)
