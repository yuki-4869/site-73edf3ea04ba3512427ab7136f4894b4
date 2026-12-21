# 共通設定

[使い方の目次](index.md)

## 詳細ページの読み方

操作名の下のC++宣言には、引数の型・既定値・オーバーロードを記載します。続く説明で何を返すか、区間の開閉、構築や更新の順序を確認できます。計算量はその操作を1回呼んだときの値で、前計算・償却がある場合は個別に示します。型や演算の定義例はACLの [segtree](https://atcoder.github.io/ac-library/production/document_ja/segtree.html) と [lazy_segtree](https://atcoder.github.io/ac-library/production/document_ja/lazysegtree.html) も参照できます。

## コードの置き方

このリポジトリは貼り付け用スニペット集です。基本テンプレートの型エイリアス・マクロを先に定義し、必要なクラス・関数をグローバルに、呼び出し例をmain等の関数内に置きます。
同名クラスの別版を同時に貼り付けないでください。
各ページの使用例はmain内の処理部分です。関数・クラス本体はリンク先のコードを使います。

## 最低限の設定の例

```cpp
#include <bits/stdc++.h>
#include <atcoder/all> // ACLを利用するコードの場合
using namespace std;
using namespace atcoder;
using ll = long long;
using LL = __int128;
using mint = modint998244353;
using vl = vector<ll>;
using vb = vector<bool>;
using vvl = vector<vl>;
using vmi = vector<mint>;
using pll = pair<ll,ll>;
using vp = vector<pll>;
using graph = vector<vector<ll>>;
using Graph = vector<vector<pair<ll,ll>>>;
#define rep(i,n) for(ll i=0;i<(ll)(n);i++)
#define rep1(i,n) for(ll i=1;i<=(ll)(n);i++)
#define pb push_back
template<class T> ll sz(const T& x){return (ll)x.size();}
```

これはすべての依存関係を満たす万能ヘッダではありません。nCr・定数inf・補助関数などを参照する実装は基本テンプレートの対応する定義も用意してください。
今回の検証ではGNU C++23を使用し、ACLのatcoderディレクトリをincludeパスに置きます。
```sh
g++ -std=c++23 -O2 -I/path/to/ac-library main.cpp
```

検証環境はGCC 13.3.0です。基本テンプレートと貼り付け用の実装を組み合わせて確認しています。穴埋め用の雛形は各ページの記入条件に従ってください。

## 添字・区間

- 頂点や配列位置は、特記がなければ0-indexedです。
- `[l,r)` はlを含みrを含まない半開区間で、長さはr-lです。
- Li Chao Treeの座標区間やSortedImplicitTreapの値域 `[L,R]` は両端を含みます。
- 「k番目」は0-indexed。「k個の和」は個数であり、k=0を含む場合があります。
- optionalのnullopt、頂点番号の-1、単位元など、値が存在しない場合の返り値は各APIを参照してください。

## 計算量

計算量は漸近表記です。$O(N+1)$ は $O(N)$、$O(\log(N+2))$ は $O(\log N)$ と書き、対数の対象サイズが0または1のときはその因子を定数として読みます。空入力で特別な処理や返り値がある場合は、各APIに記載します。境界を含む実際の配列長、累乗の指数、別の変数に比例する処理量は式に残します。

Nは要素・頂点数、Mは辺数、sigmaは異なる値数など、各ページで定義します。
「ならし・償却」は操作列全体での評価、「期待」は乱数による平均の評価です。いずれも1回ごとの最悪時間と同じ意味ではありません。
ユーザー定義の演算を使う型では、その演算がO(1)である場合の計算量を示します。
メモリ量は主に管理する情報量を示し、標準コンテナ・アロケータ等の定数倍は含めません。

## 例と確認範囲

使用例のassertは説明した具体例の結果を確認するためのものです。全入力の正当性や、全APIの組み合わせの保証ではありません。
穴埋め用の雛形は、例の前に必要な記入・配置を説明しています。

## AtCoderでの出典

コピーした実装の固定URLを提出コードにコメントとして記録します。
使用例のコードをコピーする場合は、この説明ページもコンテスト開始前に公開されていることを確認し、その版のURLを記録してください。
詳しくは [公開と参照URLの運用](../publishing.md) を参照してください。

## コードと使用例の統一方針

貼り付け用ライブラリの実装本体には説明コメント・Sourceコメント・includeを書かず、末尾の1つのコメントに「細かい注意点 → 使える関数一覧 → 基本の関数」の順でまとめています。基本テンプレート自身のincludeは残しています。`code`・`codet`・`codecf` の先頭には、対応するGitHubコードページへのリンクを必ず1行のコメントで記載します。テンプレートの補助関数とヘッダーの説明は各詳細ページに掲載します。
検出した前提違反では `std::abort()` により、ライブラリから標準出力・標準エラーへメッセージを出さず停止します。例外で回復するAPIではありません。メモリ不足や利用者定義の演算など、外部の例外までは置き換えません。

### 基本テンプレートに追加が必要なもの

`code` と `codet` は `<bits/stdc++.h>` と `<atcoder/all>` で必要なヘッダーを満たします。`codecf` はACL modintのみなので、以下が必要です。

| 使用するライブラリ | codecfへの追加 |
| --- | --- |
| Kruskal法・マンハッタン最小全域木 | `#include <atcoder/dsu>` |
| 極大周期区間の列挙・接尾辞配列とLCP | `#include <atcoder/string>` |
| 静的区間の異なる値の個数・静的区間転倒数・長方形加算と点取得 | `#include <atcoder/fenwicktree>` |
| 最小 Steiner 木 | `#include <atcoder/dsu>` |
| 木の距離別頂点対数・ワイルドカード付き文字列照合 | `#include <atcoder/convolution>` |
| セグ木ラッパー・汎用セグ木雛形 | `#include <atcoder/segtree>` |
| 遅延セグ木ラッパー・汎用遅延セグ木雛形 | `#include <atcoder/lazysegtree>` |
| FPS本体・Bostan–Mori・多点評価／補間・多項式総積・FPS組合せ数列 | `#include <atcoder/convolution>` |

汎用遅延セグ木雛形は、別途 `LazySegBase`（遅延セグ木ラッパーに定義）も先に配置します。基本テンプレートの `Graph` は全て重み付き隣接リストに揃えています。

## 基本テンプレート内の最短距離

`dijkstra(g,s)` または `dijkstra(g,vl{s1,s2})` で、各頂点までの最短距離を `vl` で取得できます。`graph` は各辺を距離1、`Graph` は `(行き先, 非負重み)` として扱います。全頂点の初期距離を渡す場合は `dijkstra_dist(g,dist)` を使い、始点にしない頂点を `dijkstra_inf` で埋めます。どの関数も返り値は `g.size()` 項で、未到達は `dijkstra_inf`（`3000000000000000000LL`）です。

全オーバーロード・制約・計算量は [基本テンプレートのdijkstra](template.md#dijkstra) を参照してください。

## 2の累乗の整数表

`Pow2[i]` で `2^i`（`0<=i<=60`）を取得します。`code`（`template.cpp`）の128行目に61項を定数として展開済みで、型は `const vl` です。詳しくは [Pow2の説明](template.md#pow2-table) を参照してください。

## 1 のビット数

`code`・`codet`・`codecf` では `popcount(x)` で 1 の個数を取得できます。`popcount(-1LL)` は 64、`popcount(LL(-1))` は 128 です。[popcount の型と使用例](template.md#popcount) も参照してください。

## テンプレート間の順序と行番号

`code` を共通関数・定数・型定義の順序の基準にします。`codet`・`codecf` も同じ順序に揃えます。説明ページの行番号は `code` を基準に記載します。

3種類とも `main` または `solve` の末尾のTabに処理を追記し、閉じ括弧を加えます。ACLの展開方法は [Codeforces用テンプレート](Templates/codeforces.md) を参照してください。

基本テンプレートでは `LL = __int128` の値を `cout << x`、`p(x)`、`ce(x)` で十進出力できます。詳しくは [operator<<](template.md#api-5) と [出力関数・マクロ](template.md#print-line) を参照してください。

デバッグ出力には `ce` 系、`cld` 系、`cerr_vl`、`cerr_vvl`、`cerr_ver` を使います。引数と使用例は [デバッグ出力](template.md#debug-output) を参照してください。
