# Zアルゴリズム

文字列や数列の先頭が、各位置から何要素一致するかを一括で求めます。

## API

### z_array

```cpp
template<class Sequence> vector<int> z_array(const Sequence& s);
```

`z[i]` は0始まりの位置 `i` と位置0の接尾列の共通接頭辞長です。長さ $N$ の配列を返し、非空なら `z[0]==N`、空なら空配列です。文字列リテラルを渡すときは終端文字を含めないよう `string_view` にします。

**制約**

- `std::size(s)` と `s[i]` が使え、要素の等値比較が可能。
- 配列長は `INT_MAX` 以下。

**計算量**　時間・領域 $O(N)$。既知の一致区間の内側で不一致の位置が分かる場合は、その長さを再利用します。整数型の列では先頭要素との一致を先に調べます。

## 使用例

```cpp
auto z=z_array(string_view("ababa"));
auto v=z_array(vector<int>{1,2,1});
if(z!=vector<int>{5,0,3,0,1}||v!=vector<int>{3,0,1})std::abort();
```

Library Checker の対応問題  [zalgorithm](https://judge.yosupo.jp/problem/zalgorithm)
