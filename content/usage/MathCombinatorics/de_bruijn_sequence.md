# de Bruijn列

[実装](../../../MathCombinatorics/de_bruijn_sequence.cpp)

$K$ 種類の記号で作れる長さ $N$ の列が、巡回する連続区間として各1回現れる列を構成します。

## 前提・制約

記号は $0,\ldots,K-1$。$K,N\ge1$、$K^N$ は INT_MAX 以下で、メモリに収まる範囲で使用します。末尾をまたぐ窓も数えます。返す巡回列は1つの構成で、辞書順最小の保証はありません。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `de_bruijn_sequence(K,N)` | vector<int>。長さ $K^N$ の巡回列。 | 時間・領域 $O(K^N)$。$K=1$ なら定数。 |

## アルゴリズム

長さ $N-1$ の列を頂点とし、記号を末尾に1つ足して先頭を捨てる操作を有向辺にします。各長さ $N$ の列がちょうど1本の辺に対応します。各頂点の入出次数はともに $K$ で、行きたい頂点の文字を順に追加すれば任意の頂点へ到達できるので、オイラー閉路が存在します。各頂点の未使用辺を数値で管理しながらHierholzer法で巡ります。線形文字列が必要なら、先頭から巡回して $N-1$ 記号分を末尾に追加します。

## 使用例

```cpp
auto cyclic=de_bruijn_sequence(2,3);
assert(cyclic.size()==8);
set<array<int,3>> windows;
for(int i=0;i<8;++i)windows.insert({cyclic[i],cyclic[(i+1)%8],cyclic[(i+2)%8]});
assert(windows.size()==8);
```

## 練習問題

[CSES — De Bruijn Sequence](https://cses.fi/problemset/task/1692)

## 参考

- [maspypy/library — seq/famous/de_bruijn.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/seq/famous/de_bruijn.hpp)
