# ビーム探索の候補選択

各層の候補からスコアの高い順にビーム幅まで取り出します。候補には親状態の位置と操作だけを保存し、採用した候補にだけ状態遷移を適用できます。以下、保持候補数を $U$、取り出す件数を $K=\min(\text{width},U)$ とします。

## API

### コンストラクタ

```cpp
explicit BeamSelection(std::size_t width, bool deduplicate = false);
```

型は `ahc::BeamSelection<Move,Score>`（`Score=long long`）。`width` は一層に採用する最大件数、`deduplicate` はキーの重複排除の有無です。幅0では候補を受け付けません。

**計算量**　$O(1)$

### Candidate

```cpp
std::size_t parent;
Move move;
Score score;
std::uint64_t key;
```

`parent` は前層の親の添字、`move` は遷移操作、`score` は評価値、`key` は重複判定用の64ビット値です。親の添字が指す状態は利用側で管理します。

### reserve

```cpp
void reserve(std::size_t candidate_count);
```

候補、選択用の添字、重複排除用テーブルに指定件数分の容量を確保します。

**計算量**　期待 $O(\mathit{candidate\_count}+U)$

### push

```cpp
void push(std::size_t parent, Move move, Score score, std::uint64_t key = 0);
```

候補を追加します。重複排除時は同一キーの最高スコアだけを保存し、同一キー・同点なら先着を残します。キーを省略すると0です。[Zobristハッシュ](zobrist_hash.md)を使うときは衝突の可能性があります。

**制約**

- スコアには比較可能な値を渡す。浮動小数点の NaN は不可。

**計算量**　償却期待 $O(1)$

### take / take_into

```cpp
std::vector<Candidate> take();
void take_into(std::vector<Candidate>& result);
```

上位候補をスコア降順で返し、現在の層を空にします。同点の別候補は初回登録順です。`take_into(out)` は既存の `out` を上書きして容量を再利用できます。

**計算量**　期待 $O(U+K\log K)$。`take_into` は上書き前の `out` の破棄分も加わります。

### clear

```cpp
void clear();
```

現在の候補を破棄し、領域を次の層で再利用します。

**計算量**　通常 $O(U)$。64ビットの世代番号が一周したときは表全体の初期化が加わります。

幅が1の場合は、候補を1度走査して最良の候補を選びます。同点の順序は他の幅と同じ規則に従います。

## 使用例

```cpp
ahc::BeamSelection<char> beam(2,true);
beam.reserve(3);
beam.push(0,'L',10,101);
beam.push(0,'R',20,102);
beam.push(1,'U',21,102);
vector<ahc::BeamSelection<char>::Candidate> next;
beam.take_into(next);
assert(next.size() == 2 && next[0].parent == 1 && next[0].move == 'U');
```
