# Zアルゴリズム

## API

`z_array(s)` は `vector<int>` を返します。`z[i]` は、列全体と0始まりの位置 $i$ からの接尾列の共通接頭辞長です。非空なら `z[0]=N`、空列なら空配列です。

`std::size(s)` と `s[i]` でアクセスでき、要素を等値比較できる列を渡します。列長は `INT_MAX` 以下。文字列リテラルは終端文字を含めないよう `string_view` にします。

## 計算量

右端が最も遠い一致区間を保持し、その中の既知の一致長を再利用します。時間と領域は $O(N)$ です。

## 使用例

```cpp
auto z=z_array(string_view("ababa"));
auto v=z_array(vector<int>{1,2,1});
if(z!=vector<int>{5,0,3,0,1}||v!=vector<int>{3,0,1})std::abort();
```

Library Checker の対応問題  [zalgorithm](https://judge.yosupo.jp/problem/zalgorithm)
