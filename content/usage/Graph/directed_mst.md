# 有向最小全域木

[C++コード](../../../Graph/directed_mst.cpp)

指定した根から全頂点へ到達できる有向全域木のうち、総費用が最小の木を求めます。

## 前提条件

- 頂点は0始まり、$N\ge1$ です。`vector<tu>` の要素は `{u,v,w}` で、負の重みと多重辺も使用できます。自己ループは採用しません。`graph` の重みは1です。
- 全域木が存在しない場合は `nullopt` を返します。根の親は根自身で、根の採用辺番号は `-1` です。
- 辺番号は辺列版では入力順、隣接リスト版では頂点0から各リストを順に走査した順です。

## API

| 呼び出し | 返り値・操作 | 計算量 |
| --- | --- | --- |
| `directed_mst(N,edges,root)` | `optional<DirectedMSTResult>`。重み付き辺列から構築 | $O((N+M)\log(M+2))$ |
| `directed_mst(g,root)` | `optional<DirectedMSTResult>`。 `graph` / `Graph` から構築 | 同上 |
| `result.cost` | `__int128`。採用した辺の重みの総和 | $O(1)$ |
| `result.parent` | `vector<int>`。各頂点の親。長さ $N$ | $O(1)$ で参照 |
| `result.edge_id` | `vector<int>`。各頂点に入る辺の番号。長さ $N$ | $O(1)$ で参照 |

## 計算方法

Edmonds法で各成分への最小入辺を選び、閉路を縮約します。左偏木で入辺集合を併合して縮約時の費用差を管理し、縮約を逆順に展開して採用辺を復元します。領域は $O(N+M)$ です。

## 使用例

```cpp
Graph g={{{1,4},{2,7}},{{2,-1}},{{1,-2}}};
auto tree=directed_mst(g,0);
assert(tree&&tree->cost==3&&tree->parent[2]==1);
```

## 関連問題

- [Library Checker — Directed MST](https://judge.yosupo.jp/problem/directedmst)
