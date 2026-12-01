# 素数 mod の平方根

素数を法とする平方根を求めます。べき乗には基本テンプレートの `powmod` を使います。

## API

### modular_sqrt

```cpp
long long modular_sqrt(long long y, long long prime);
```

$x^2\equiv y\pmod p$ を満たす $x$ を $[0,p)$ から1つ返します。存在しなければ `-1`。負の `y` と法2にも対応します。2つの異なる根がある場合、もう一方は `p-x` です。

**制約**

- `prime` は `long long` に収まる素数。素数かどうかは呼び出し側で確認する。

$p\equiv3\pmod4$ のときは $y^{(p+1)/4}$ を計算し、二乗が $y$ に一致するかを確認します。この場合は $O(\log p)$ 時間です。その他はTonelli–Shanks法を使い、平方非剰余探索の試行回数を $Z$ として $O((Z+\log p)\log p)$ 時間です。どちらも追加領域は $O(\log p)$ です。

## 使用例

```cpp
auto root=modular_sqrt(10,13);
if(root<0 || root*root%13!=10 || modular_sqrt(2,13)!=-1)std::abort();
```

[Library Checker の対応問題](https://judge.yosupo.jp/problem/sqrt_mod)
