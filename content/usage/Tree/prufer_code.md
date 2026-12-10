# Prüfer列・ラベル付き木

[実装](../../../Tree/prufer_code.cpp)

ラベル付き無向木をPrüfer列に符号化し、列から元の木を復元します。

## 前提・制約

頂点は0-indexed。$N\ge1$ で長さ $\max(0,N-2)$ のPrüfer列を使います。各項は $[0,N)$。辺列入力では各辺を1度、graph / Graph では各辺を両方向に1度ずつ登録します。Graphの重みは使用しません。1頂点の木と2頂点の木はどちらも空列なので、復号に頂点数も指定します。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `prufer_encode(N,edges)` | vl。vp の辺列から符号化。 | 時間・領域 $O(N)$ |
| `prufer_encode(g)` | vl。graph / Graph から符号化。 | 時間・領域 $O(N)$ |
| `prufer_decode(N,code)` | graph。復号した無向木の隣接リスト。 | 時間・領域 $O(N)$ |

## アルゴリズム

符号化では、残った木で最小番号の葉を外し、その隣の頂点を出力します。復号では列で残りの出現回数が0の最小頂点を葉として、次の列要素につなぎます。各ステップで新しく葉になる可能性がある頂点は、その隣の1点です。最小葉の探索位置を戻さず、新しい小さい葉だけ先に処理すれば線形時間です。$N\ge2$ で、Prüfer列における各頂点の出現数は次数から1を引いた値になります。

## 使用例

```cpp
graph g={{1},{0,2,3},{1},{1}};
assert((prufer_encode(g)==vl{1,1}));
assert(prufer_encode(prufer_decode(4,{1,1}))==prufer_encode(g));
```

## 練習問題

頂点 $0,\ldots,4$ のうち、頂点2の次数が3となる木を数えます。長さ3のPrüfer列に2がちょうど2回現れるので、答えは $\binom32\cdot4=12$ 通りです。

## 参考

- [maspypy/library — graph/prufer_code.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/graph/prufer_code.hpp)
