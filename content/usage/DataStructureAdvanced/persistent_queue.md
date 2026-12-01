# 永続キュー

FIFO キューの末尾追加と先頭削除を行います。更新結果の `Version` を保存すると、どの版からも別の履歴に分岐できます。空版以外は、同じ `PersistentQueue<T>` が発行した版を渡します。

## API

### コンストラクタ・Version

```cpp
explicit PersistentQueue(int max_pushes);
Version() = default;
```

`max_pushes` に全版を通した `push` の総回数の上限を指定します。`Version{}` が空の版です。版のコピーに要素のコピーは発生しません。

**制約**

- 上限は非負。

**計算量**　構築時は $O(P)$ の領域を予約します。$P$ は `max_pushes`。版の構築・コピーは $O(1)$ です。

### push

```cpp
Version push(Version version, T value);
```

`version` の末尾に `value` を追加した新しい版を返します。渡した版は引き続き使えます。

**制約**

- 構築時に指定した全版の追加回数上限を超えない。

**計算量**　最新の版に追加だけを続ける間は $O(1)$ で、頂点番号から祖先を計算します。分岐を作る追加以降は、追加前の長さを $L$ として償却 $O(\log L)$ で、$\operatorname{bit\_width}(L)$ 個の祖先を保存します。$P$ 回の追加で使う領域は最悪 $O(P\log P)$ で、各版が短いほど小さくなります。

### front / pop

```cpp
T front(Version version) const;
Version pop(Version version) const;
```

`front` は先頭要素のコピーを返します。`pop` は先頭を除いた新しい版を返します。要素が1個なら空版を返します。

**制約**

- 空でない版を渡す。

**計算量**　照会時の長さを $L$ とします。`front` は $L>1$ で $O(\operatorname{popcount}(L-1))$、$L=1$ では $O(1)$。`pop` は $O(1)$。追加だけを続けていた間の頂点を末尾とする版では `front` も $O(1)$ です。要素のコピーを $O(1)$ とします。

### size / empty

```cpp
int size(Version version) const;
bool empty(Version version) const;
```

指定した版の要素数・空判定を返します。

**計算量**　$O(1)$

## 使用例

```cpp
PersistentQueue<int> q(3);
PersistentQueue<int>::Version empty;
auto a=q.push(empty,10);
auto b=q.push(a,20);
auto c=q.pop(b);
auto d=q.push(a,30);
if(q.front(c)!=20 || q.front(q.pop(d))!=30 || q.front(b)!=10)std::abort();
```

[Library Checker・永続キュー](https://judge.yosupo.jp/problem/persistent_queue)
