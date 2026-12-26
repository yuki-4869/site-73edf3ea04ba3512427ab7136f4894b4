# Stern–Brocot 木

正の有理数を $1/1$ を根とする二分木で表します。分数は分子・分母の順で、入力は正の整数の組です。約分前でも渡せます。$K$ は連長圧縮後の経路長です。

## API

### Fraction / Path

```cpp
using Fraction = std::pair<long long,long long>;
using Path = std::vector<std::pair<char,long long>>;
```

`Fraction` は分子・分母の組、`Path` は `{方向,連続回数}` の列です。`L` は左、`R` は右で、根への経路は空です。

### encode

```cpp
Path encode(Fraction fraction);
```

根から `fraction` への連長圧縮した経路を返します。互除法で連続する移動をまとめます。

**制約**

- 分子・分母は正。

**計算量**　$O(K)$。$K$ は分子・分母の最大値に対して対数以下。

### decode

```cpp
Fraction decode(const Path& path);
```

根から `path` をたどった終点を既約分数で返します。

**制約**

- 方向は `L` または `R`、回数は正。復元後の分子・分母はともに `long long` に収まる。

**計算量**　$O(K)$

### lca

```cpp
Fraction lca(Fraction a, Fraction b);
```

根からの経路の最長共通接頭辞をたどった頂点を既約分数で返します。

**計算量**　両方の経路長が正なら時間 $O(\min(K_a,K_b))$、片方が根なら定数時間。追加領域 $O(1)$。両方の圧縮経路を先頭から生成し、最初に異なる箇所で止めます。

### ancestor

```cpp
std::optional<Fraction> ancestor(Fraction fraction, long long depth);
```

根を深さ0として、`fraction` の深さ `depth` にある祖先を既約分数で返します。`fraction` 自身の深さより大きければ `nullopt`。

**制約**

- `depth >= 0`

**計算量**　$O(K)$ 時間、追加領域 $O(1)$。指定深さまでの経路だけをたどります。

### range

```cpp
std::pair<Fraction,Fraction> range(Fraction fraction);
```

`fraction` を根とする部分木に含まれる分数全体を開区間として返します。下限0を `{0,1}`、上限の正の無限大を `{1,0}` で表します。

**計算量**　$O(K)$ 時間、追加領域 $O(1)$。

## nullopt の扱い

`ancestor(f,d)` は根からの深さ `d` を指定します。`f` の深さを超えると `nullopt` です。`d=0` では根の `1/1` が入ります。負の深さは制約外なので渡せません。

```cpp
SternBrocot::Fraction f{2,1};
auto a = SternBrocot::ancestor(f,0);
if (a) cout << a->first << '/' << a->second << '\n';  // 1/1
assert(SternBrocot::ancestor(f,1) == f);
assert(!SternBrocot::ancestor(f,2));
```

<!-- optional-reference -->

## 使用例

```cpp
SternBrocot::Fraction f{5,3};
auto path=SternBrocot::encode(f);
if(SternBrocot::decode(path)!=f)std::abort();
if(SternBrocot::lca(f,{3,2})!=SternBrocot::Fraction{3,2})std::abort();
```

[Library Checker・Stern–Brocot 木](https://judge.yosupo.jp/problem/stern_brocot_tree)
