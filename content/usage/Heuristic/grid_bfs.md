# グリッド多始点BFS

4近傍のグリッドで多始点最短距離を計算します。`Cell` は0始まりの `{行,列}`。各移動のコストは1です。同距離の経路が複数あるときは始点の登録順と探索順 U、R、D、L で決まります。$S$ は始点数です。

## API

### コンストラクタ・座標型

```cpp
GridBfs(int height, int width);
using Cell = std::pair<int, int>;
```

空の探索履歴を持つ高さ `height`、幅 `width` のグリッドを作ります。

**制約**

- 縦横は非負で `1LL*height*width <= INT_MAX`。

**計算量**　時間・領域 $O(HW)$

### run

```cpp
template<class CanStep> void run(std::span<const Cell> starts, CanStep&& can_step);
```

`can_step(from,to)` が真の移動だけを使って探索し、前回の距離と経路を上書きします。コールバックは隣り合う盤内座標を受け取り、辺の向きに応じて答えを変えられます。隣接セルの内部添字は、現在のセルからの差分で求めます。

**制約**

- 始点は盤内。

**計算量**　通行判定 $O(1)$ として最悪 $O(HW+S)$。

### run_board

```cpp
void run_board(const std::vector<std::string>& board, std::span<const Cell> starts, char wall = '#');
```

`wall` の文字を除いた文字盤面で探索し、前回の結果を上書きします。

**制約**

- `board` は構築時の寸法と同じ長方形。全始点は盤内の壁以外。

**計算量**　最悪 $O(H+HW+S)$

### prepare_board / run_prepared

```cpp
void prepare_board(const std::vector<std::string>& board, char wall = '#');
void run_prepared(std::span<const Cell> starts);
```

`prepare_board` が通行可能方向を前計算します。続けて `run_prepared` を呼ぶと、この盤面で探索して距離と経路を更新します。壁を変更したら再度 `prepare_board` します。

**制約**

- `board` は構築時の寸法と同じ。探索前に前計算し、始点は盤内の壁以外。

**計算量**　前計算 $O(H+HW)$。探索は最悪 $O(HW+S)$。

### inside / dist

```cpp
bool inside(Cell cell) const;
int dist(Cell target) const;
```

`inside` は座標が盤内かを返します。`dist` は最後の探索の最短距離で、結果がないマスや到達不能のマスは `-1` です。

**制約**

- `dist` の対象座標は盤内。

**計算量**　$O(1)$

### path

```cpp
std::optional<std::string> path(Cell target) const;
```

最短の操作列を `URDL` の文字で返します。始点なら空文字列、結果がないか到達不能なら `nullopt` です。

**制約**

- 対象座標は盤内。

**計算量**　距離を $D$ として $O(D)$

## nullopt の扱い

`path` で始点を指定すると、移動が不要なので長さ0の文字列が入ります。到達不能なら `nullopt` です。`value_or("")` を使うとどちらも空文字列になるため、区別したいときは先に `if (moves)` で調べます。

```cpp
ahc::GridBfs bfs(1,3);
array<ahc::GridBfs::Cell,1> starts{{{0,0}}};
bfs.run_board(vector<string>{".#."},starts);
auto moves = bfs.path({0,0});
if (moves) cout << moves->size() << '\n';   // 0
else cout << -1 << '\n';
assert(moves && moves->empty());
assert(!bfs.path({0,2}));                    // 壁の向こう
```

<!-- optional-reference -->

## 使用例

```cpp
vector<string> board{"...",".#.","..."};
ahc::GridBfs bfs(3,3);
array<ahc::GridBfs::Cell,1> starts{{{0,0}}};
bfs.prepare_board(board);
bfs.run_prepared(starts);
assert(bfs.dist({2,2}) == 4);
assert(bfs.path({2,2}) == "RRDD");
```

各探索は前回の到達マスが少ない場合にそのマスだけを初期化します。固定盤面を何度も探索するときは、最初に `prepare_board` を1回だけ呼び、始点を変えて `run_prepared` を呼びます。1マスにつき1バイトの通行方向マスクを使い、探索中の盤内判定と文字参照を省き、4方向をURDL順に直接処理します。盤面の壁が変わったら前計算をやり直します。前計算だけでは、前回の距離や経路は更新されません。通行方向をコールバックで指定する場合は `run(starts,can_step)` を使います。
