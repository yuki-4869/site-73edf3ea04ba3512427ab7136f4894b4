# 安定マッチング

[実装](../../../Graph/stable_matching.cpp)

相互の希望順位から、左側を提案側とする安定マッチングを求めます。

## 前提・制約

左右とも頂点は0-indexed。候補は両者が許容するペアだけを1回ずつ登録します。各候補に左側・右側の評価を ll で持ちます。自分の評価が大きい方を優先し、同値なら相手番号が小さい方を優先します。許容候補は未マッチより上位です。

## API

| 呼び出し | 返り値・動作 | 計算量 |
| --- | --- | --- |
| `StableMatchingEdge{left,right,left_score,right_score}` | 候補ペアと両側の評価値。 | 指定用 |
| `stable_matching(L,R,edges)` | vp。選ばれたペアを左番号順で返す。未マッチ頂点は省く。 | 時間 $O(L+R+\sum_v d_v\log(d_v+2))$、領域 $O(L+R+M)$ |

## アルゴリズム

Gale–Shapley法で、左の頂点は好みの順に提案し、右の頂点は受けた候補の中で最上位の相手を保持します。両者が今の相手より好む許容ペアがあれば、左は既に提案しているはずで、その時点以降に右の候補は悪化しないので矛盾します。安定な解の中で左側にとって最適です。$d_v$ は左頂点 $v$ の許容候補数、$M$ は候補ペア数です。

## 使用例

```cpp
vector<StableMatchingEdge> es={{0,0,10,3},{0,1,5,2},{1,0,7,8}};
assert((stable_matching(2,2,es)==vp{{0,1},{1,0}}));
```

## 練習問題

[SPOJ — STABLEMP](https://www.spoj.com/problems/STABLEMP/)

## 参考

- [maspypy/library — graph/stable_matching.hpp](https://github.com/maspypy/library/blob/04474d522acd7b93f36aefa3100f261b573eb802/graph/stable_matching.hpp)
