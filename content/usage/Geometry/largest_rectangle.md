# 最大長方形（ヒストグラム・グリッド）

[説明書の目次](../index.md) · [実装](../../../Geometry/largest_rectangle.cpp)

幅1の棒が並ぶヒストグラムの下に収まる最大長方形を求めます。区間の長さと区間最小値の積を最大化する操作に使えます。同じアルゴリズムで、障害物のあるグリッドから、通行可能なマスだけで作れる最大の長方形も求められます。どちらも面積と端点を返します。

## 前提・制約

- 棒は左から並び、各棒の高さは $0$ 以上の `ll`、幅は1です。
- グリッドは全行の幅が等しい `vvb` です。`usable[y][x]` が `true` なら行 `y`、列 `x` のマスを使えます。
- 棒の本数 $N$、グリッドの行数 $H$ と列数 $W$ はそれぞれ `INT_MAX` 以下です。負の高さ、不揃いな行幅、上限を超える長さを渡すと、メッセージを出さずに停止します。
- 添字は0-indexed、範囲は半開区間です。最大面積の長方形が複数ある場合はいずれか1つを返します。空入力や正の面積を取れない入力では、返り値の全フィールドが0になります。
- 面積は基本テンプレートの符号付き128ビット整数 `LL` です。ヒストグラムの面積が `ll` の範囲を超える場合も正確に返します。

## 構築方法

[共通設定](../common.md) に従い、基本テンプレートの共通定義の後に実装を貼り付けます。既定の `vl`（`vector<ll>`）、`vvb`（`vector<vector<bool>>`）、`ll`、`LL` を使います。追加のヘッダーや前処理は不要です。

## largest_histogram_rectangle

```cpp
HistogramRectangleResult largest_histogram_rectangle(const vl& heights);
```

`heights[i]` に左から `i` 番目の棒の高さを渡します。入力を変更せず、すべての棒の下端を高さ0としたとき、その上に置ける最大面積の長方形を返します。

| `HistogramRectangleResult` のフィールド | 型 | 意味 |
| --- | --- | --- |
| `area` | `LL` | 最大面積 |
| `l`, `r` | `int` | 長方形を置く棒の範囲 `[l,r)` |
| `height` | `ll` | 長方形の高さ。面積が正なら `heights[l..r)` の最小値 |

**計算量**　時間 $O(N)$、追加領域 $O(N)$。

## largest_grid_rectangle

```cpp
GridRectangleResult largest_grid_rectangle(const vvb& usable);
```

`usable` を変更せず、`true` のマスだけで作れる最大面積の長方形を返します。問題の入力で `0` が通行可能を表す場合は `usable[y][x] = (a[y][x] == 0)` としてから渡します。

| `GridRectangleResult` のフィールド | 型 | 意味 |
| --- | --- | --- |
| `area` | `LL` | 最大面積 |
| `top`, `bottom` | `int` | 行の範囲 `[top,bottom)` |
| `left`, `right` | `int` | 列の範囲 `[left,right)` |

**計算量**　列が1つ以上なら時間 $O(HW)$、追加領域 $O(W)$。列が0個なら各行の幅の確認に $O(H)$ 時間がかかります。

## アルゴリズム

ヒストグラムを左から走査し、右端が未確定の候補を高さが狭義単調増加するスタックに積みます。各候補は高さと、その高さで左へ伸ばせる最左端を持ちます。現在の棒がスタックの先頭より低ければ、先頭の候補はそこで右端が確定するので、左端から現在位置の手前までの面積を調べます。取り出した候補の最左端は、より低い現在の棒の候補にも使えます。同じ高さが残っていれば、先に積んだ候補のほうが左まで伸ばせるので、その候補を使います。末尾で高さ0を処理して残りの面積を調べます。各候補の追加・削除は高々1回ずつです。

グリッドでは、各列について現在の行まで連続する `true` のマスの個数を高さにします。そのヒストグラムで求めた長方形は、現在の行を最下段とする長方形に対応します。すべての行を最下段として試し、その中で面積が最大のものを返します。

## 使用例

```cpp
vl heights={2,1,5,6,2,3};
auto a=largest_histogram_rectangle(heights);
assert(a.area==10&&a.l==2&&a.r==4&&a.height==5);

vvb usable={{false,true,true,false},{true,true,true,true},{false,true,true,false}};
auto b=largest_grid_rectangle(usable);
assert(b.area==6&&b.top==0&&b.bottom==3&&b.left==1&&b.right==3);
```

ヒストグラムでは高さ5と6の棒にまたがる幅2の長方形が最大です。グリッドでは中央の2列を3行にわたって使えます。

## 練習問題

- [AtCoder ABC189 C — Mandarin Orange](https://atcoder.jp/contests/abc189/tasks/abc189_c)
- [Aizu Online Judge DPL_3_B — Largest Rectangle](https://onlinejudge.u-aizu.ac.jp/problems/DPL_3_B)
