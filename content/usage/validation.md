# C++23での確認結果

## Library Checker対応20分野と木の隣接リスト入力（2026-12-02）

公開コードは [Algorithm 117e3d6](https://github.com/yuki-4869/Algorithm/tree/117e3d68001222a425ec0d728a4fe51a7a2e6ce7) です。

| 分野 | 追加したライブラリ |
| --- | --- |
| データ構造・平面クエリ | [整数キーの連想配列](DataStructureBasic/int_hash_map.md)、[非可換群の重み付きUnion-Find](DataStructureBasic/group_union_find.md)、[区間ソート・区間積](DataStructureSegment/sortable_segment_tree.md)、[点追加・矩形アフィン更新・矩形和](Geometry/rectangle_affine_kd_tree.md)、[オフラインの矩形加算・矩形和](Geometry/rectangle_add_rectangle_sum.md) |
| グラフ | [彩色数](Graph/chromatic_number.md)、[K本の最短歩道](Graph/k_shortest_walks.md)、[有向最小全域木](Graph/directed_mst.md)、[辺追加に伴うSCC併合時刻](Graph/incremental_scc.md)、[有向オイラー閉路の個数](Graph/eulerian_circuit_count.md) |
| 木 | [動的な森の部分木加算・部分木和](Tree/dynamic_subtree_add_sum.md)、[根付き木の転倒費用最小順序](Tree/minimum_inversion_tree_order.md) |
| 文字列・数列 | [相異なる部分列の数](String/distinct_subsequence_count.md)、[接頭辞と部分区間のLCS](String/prefix_substring_lcs.md) |
| 数論・線形代数 | [素数法の最小原始根](MathNumberTheory/primitive_root.md)、[平方因子を持たない整数の個数](MathNumberTheory/counting_squarefrees.md)、[特性多項式](LinearAlgebra/characteristic_polynomial.md)、[任意の法の行列式](LinearAlgebra/matrix_det_arbitrary_mod.md) |
| 多項式 | [疎な形式的冪級数](FPSandPolynomial/sparse_fps.md)、[等比数列上の多点評価・補間](FPSandPolynomial/geometric_multipoint.md) |

[重心分解](Tree/centroid_decomposition.md)、[DSU on Tree](Tree/dsu_on_tree.md)、[木の距離別頂点対数](Tree/tree_distance_frequency.md) は `Graph` を直接受け付けます。距離は辺数を数えます。

- Library Checkerの公開25題・572ケースをC++23でローカル実行し、[公開テストの公式チェッカー](https://github.com/yosupo06/library-checker-problems/tree/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3)で出力を照合しました。疎な形式的冪級数は5題、等比数列上の多点評価・補間は2題を確認しています。
- 変更した23本の末尾使用例を `code`・`codet`・`codecf` で、詳細ページの使用例を `code` で実行し、計92件を確認しました。 重心分解は従来の `graph` 用の型定義だけを使った回帰テストでも確認しました。
- UBSanを有効にして、区間ソート中の非可換な積、負座標と同じ座標の追加、零重みの閉路、負辺を含む有向全域木、動的な森、部分列の添字間隔、合成数・大きな法の行列式などを小入力の愚直解と比較しました。疎な形式的冪級数では法998244353・1000000007でも照合しています。

## 隣接リスト入力と新規20分野（2026-12-01）

公開コードは [`182e499`](https://github.com/yuki-4869/Algorithm/tree/182e499813c3a16d83bdb4d03a7e1c7e6de25523) です。既存19本に、基本テンプレートの `graph` または `Graph` を渡せる構築・呼び出し方を追加しました。

- `graph` は各行に行き先を並べます。`Graph` は各項目を `{行き先,重み}` で指定します。
- LCA、全方位木DP、Kruskal、最小シュタイナー木は対応する辺重みを引き継ぎます。連結性・マッチング・動的な森の構造には行き先を使います。
- 無向入力では両方向の項目を登録します。有向閉路検出などでは各項目が一つの有向辺です。二部マッチングは左側だけの隣接リストと全頂点の隣接リストを受け付けます。返る辺番号の規則は各ページに記載しました。

新規20分野は、現行ライブラリの収録内容と照合し、Library Checkerの課題群からAtCoderでの出題例や他の問題への応用を基準に選びました。例えば辺追加後の最小全域木は [ABC355 F](https://atcoder.jp/contests/abc355/tasks/abc355_f)、最小包含円は [ABC151 F](https://atcoder.jp/contests/abc151/tasks/abc151_f)、Block-Cut Treeへの帰着は [ARC153の公式解説](https://atcoder.jp/contests/arc153/editorial/5524?lang=ja) で確認できます。

Library Checkerの公式21題・486ケースをローカルで実行しました。全域木の数え上げは無向と根付き有向をそれぞれ確認しました。多重辺と自己ループ、非可換な全方位木DP、辺の付け替え、二部グラフの頂点番号、巨大な添字、剰余の境界も照合しました。 変更39本のC++23テンプレート・使用例156件を確認しました。UBSanでランダムな隣接リストと愚直解を比較し、多項式の新関数は法998244353と法1000000007の両方で照合しました。

## 永続データ構造・マッチング・数論など追加20本の高速化（2026-12-01）

g++ 14.2、C++23、`-O2` で、旧版 [3aea479](https://github.com/yuki-4869/Algorithm/tree/3aea479b07d8c63bcf2d531bc104f7768bd114f2) と同じ入力を使いました。1論理CPUで旧版と新版を各5回、実行順を入れ替えて測った中央値です。入力生成と入出力は計測に含めていません。

| 対象 | 旧版 | 新版 | 倍率 |
| --- | ---: | ---: | ---: |
| 最小費用割当。480行×480列、どの行でも先頭の列ほど安い行列 | 100.84 ms | 70.73 ms | 1.43倍 |
| 一般グラフの最大マッチング。1.2万頂点・6.6万入力辺、先頭に完全マッチングを含む | 20.64 ms | 1.895 ms | 10.89倍 |
| 動的連結性。7万個の辺区間、30万時刻のうち1,200件の連結照会 | 20.89 ms | 2.770 ms | 7.54倍 |
| 重み付き動的連結性。13.5万頂点・約14万時刻、3,500件の頂点値更新 | 27.73 ms | 8.492 ms | 3.27倍 |
| Link-Cut TreeのLCA。5.8万頂点のランダム木、11.5万照会 | 95.93 ms | 83.75 ms | 1.15倍 |
| 完全永続Union-Find。26.2万頂点、併合と成分のサイズ照会 | 177.86 ms | 73.81 ms | 2.41倍 |
| Rollback Union-Findの成分列挙。約52.4万頂点を併合済み | 3.352 ms | 1.351 ms | 2.48倍 |
| 双対セグメント木。約26.2万要素、65万点照会とその約31分の1の区間アフィン更新 | 71.71 ms | 31.68 ms | 2.26倍 |
| 永続セグメント木の区間和。25.5万要素、長さ1〜5の53万照会 | 69.57 ms | 53.07 ms | 1.31倍 |
| 永続遅延セグメント木。32,768要素、4.6万組の全区間アフィン更新と点更新、一部で版を保存 | 43.29 ms | 30.19 ms | 1.43倍 |
| 動的重み付きWavelet Matrixの `sum_less`。4.2万要素、キー2,048種類、6.6万照会 | 730.07 ms | 631.25 ms | 1.16倍 |
| Disjoint Sparse Tableの構築。65万個の64ビット整数、区間和用 | 29.06 ms | 24.75 ms | 1.17倍 |
| 拡張ユークリッド互除法。ランダムな64ビット整数の組21万件 | 36.14 ms | 23.54 ms | 1.53倍 |
| 約数列挙。$n=2^{40}3^5$ | 28.61 ms | 約6 µs | 約4,800倍 |
| Stern–Brocot木のLCA。分子・分母が $10^{12}$ 以下の分数の組20万件 | 47.27 ms | 2.433 ms | 19.42倍 |
| 2次元Fenwick木。840×920盤面、高さ・幅が各1〜7の長方形和55万件 | 36.50 ms | 20.82 ms | 1.75倍 |
| グリッドBFS。775×805盤面、内部の各マスを約1/9の確率で壁に指定 | 7.386 ms | 5.838 ms | 1.26倍 |
| Dial法。有向パス7万頂点、全辺の重み3,001 | 110.34 ms | 0.673 ms | 163.89倍 |
| 多点評価。次数12・法998244353、10.8万点 | 68.10 ms | 2.896 ms | 23.52倍 |
| 最近傍法の初期巡回。7,000頂点、マンハッタン距離 | 34.63 ms | 25.07 ms | 1.38倍 |

### 入力や操作による違い

- 最小費用割当を同じサイズのランダムな費用行列で計測すると 9.820 ms → 6.830 ms。
- 動的連結性で毎時刻に照会を追加した場合は 22.60 ms → 22.82 ms。
- 5.8万頂点の同じ木でパス集約を11.5万回行うと 103.75 ms → 94.13 ms。
- 永続セグメント木で端点をランダムに選んだ区間和は 114.73 ms → 90.89 ms。
- 同じ動的重み付きWavelet Matrixで値を4.1万回更新し、各更新位置の値を読み直すと 327.18 ms → 266.52 ms。
- Disjoint Sparse Tableの構築後にさまざまな長さの区間和を85万回求めると 14.31 ms → 13.11 ms。2要素以上の照会の結合は1回です。
- 約数列挙で同規模の素数 $1{,}000{,}000{,}000{,}039$ を使うと 1.676 ms → 0.536 ms。
- 2次元Fenwick木で端点をランダムに選んだ長方形和は 38.50 ms → 36.84 ms。
- 同じ有向パスで辺重みを0と1の交互にした0–1 BFSは 0.337 ms → 0.363 ms。
- 同じ評価点で再利用する `FPSPointSet` の構築は 69.58 ms → 66.13 ms。

拡張ユークリッド互除法の `solve` は、第一係数に `LLONG_MIN` を渡した際に、解の刻み幅が64ビットに収まっても途中の符号反転でオーバーフローする場合がありました。刻み幅を128ビットで計算し、境界の入力を検証しました。

Library Checkerの公式12題・185ケースと、変更した20本のC++23テンプレート互換性・掲載例80件を確認しました。双対・永続遅延セグメント木では非可換な写像を、Link-Cut Treeでは辺の追加・削除を含む森を愚直解と照合しました。UBSanを有効にし、分岐する永続Union-Find、重み付きWavelet Matrix、数論の64ビットの端、グリッドと有界重み最短路なども検証しました。

## 行列・文字列・木など追加20本の高速化（2026-12-01）

g++ 14.2、C++23、`-O2` で、旧版 [6a2c2c4](https://github.com/yuki-4869/Algorithm/tree/6a2c2c416c8c9876548fa52bd453746cc24823a1) と同じ入力を計測しました。1論理CPUで実行順を入れ替えながら旧版と新版を各5回測った中央値です。入力生成と入出力は計測に含めていません。

| 対象 | 旧版 | 新版 | 倍率 |
| --- | ---: | ---: | ---: |
| 真偽値行列の積。$575×549$ と $549×513$ の密行列 | 63.04 ms | 1.705 ms | 36.97倍 |
| ガウス消去。法998244353、450方程式・570変数 | 82.79 ms | 40.82 ms | 2.03倍 |
| 部分集合畳み込み。法998244353、長さ $2^{18}$ の2列 | 134.67 ms | 104.80 ms | 1.28倍 |
| 第二種Stirling数。法998244353、3,000まで前計算 | 11.15 ms | 7.196 ms | 1.55倍 |
| トーシェントの総和。$n=9{,}999{,}999{,}937$、法998244353 | 181.00 ms | 97.13 ms | 1.86倍 |
| 床商の区間列挙。$n=9{,}999{,}999{,}999{,}123$ | 40.21 ms | 11.24 ms | 3.58倍 |
| 法 $10^9+7$ の平方根。平方剰余4.5万件 | 18.25 ms | 9.104 ms | 2.00倍 |
| 偏角ソート。座標の絶対値が $10^9$ 以下の45万点 | 46.78 ms | 33.24 ms | 1.41倍 |
| 凸包。座標の絶対値が $10^9$ 以下の整列済み45万点 | 17.38 ms | 8.902 ms | 1.95倍 |
| Moのクエリ順序作成。38万要素、62万クエリ | 85.02 ms | 49.11 ms | 1.73倍 |
| LIS。ほぼ昇順で一部を入れ替えた100万要素 | 17.64 ms | 6.976 ms | 2.53倍 |
| 静的ローリングハッシュのLCP。100万文字、45万照会 | 146.26 ms | 15.12 ms | 9.67倍 |
| 動的ローリングハッシュの区間ハッシュ。10万要素、12万照会 | 426.28 ms | 154.42 ms | 2.76倍 |
| Suffix Automatonの構築。2種類の文字で52万文字 | 132.22 ms | 22.70 ms | 5.83倍 |
| 二進文字列集合。48桁・2.6万件、末尾8桁内を15万回反転し一部で順位を照会 | 64.74 ms | 39.78 ms | 1.63倍 |
| Virtual Tree。21万頂点の木から18万件の頂点番号を指定、重複あり | 33.43 ms | 20.67 ms | 1.62倍 |
| 全方位木DP。21万頂点のランダム木 | 69.28 ms | 39.85 ms | 1.74倍 |
| 重心と成分サイズ。21万頂点のランダム木 | 17.39 ms | 10.61 ms | 1.64倍 |
| LowLink。56万頂点・14万辺、小成分と孤立頂点 | 15.56 ms | 5.699 ms | 2.73倍 |
| Li Chao Tree。直線33万本を追加し、9本ごとに最小値照会 | 23.81 ms | 4.201 ms | 5.67倍 |

### 入力や操作による違い

- 真偽値行列の積で左辺の真が各行1個なら 0.310 ms → 0.252 ms。右辺をビット列へ詰めず、選ばれた行を使います。
- 凸包を同じ座標の未整列入力で求めると 38.00 ms → 33.73 ms。
- LISを同じ長さのランダム列で求めると 41.24 ms → 41.15 ms。
- 静的ローリングハッシュを長さ100万の文字列から構築すると 45.34 ms → 15.96 ms。
- Suffix Automatonを26種類の文字で同じ長さから構築すると 87.32 ms → 58.98 ms。
- LowLinkの同じグラフを全頂点に渡るパスでつないだ場合は 43.19 ms → 39.74 ms。

Virtual Treeの旧版は、枝をまたいだときに祖先でない頂点を親にする場合がありました。表は同じ入力での構築時間です。新版の親子関係は、採用した祖先を全て調べて求めた最も近い祖先と照合しました。

Library Checker公式12題・265ケースと、変更20本のC++23テンプレート互換性・掲載例80件を確認しました。UBSanでは真偽値行列の積、合成数の法でのStirling数、最大付近の64ビット入力、動的ローリングハッシュの複合更新、非可換な全方位木DP、LowLinkの多重辺と自己ループなどを、愚直解または旧版と照合しました。

## グラフ・木・データ構造など追加20本の高速化（2026-12-01）

g++ 14.2、C++23、`-O2`、同じ入力で旧版 [6684e0a](https://github.com/yuki-4869/Algorithm/tree/6684e0a583441867e967d65999298da5d08dd8e2) と比較しました。1論理CPUを使用し、実行順を入れ替えながら各5回計測した中央値です。入力生成と入出力は計測に含めていません。

| 対象 | 旧版 | 新版 | 倍率 |
| --- | ---: | ---: | ---: |
| Binary Liftingの `jump`。1万頂点、80万照会 | 109.39 ms | 22.85 ms | 4.79倍 |
| Functional Graphの構築。55万頂点、移動先をランダムに指定 | 205.03 ms | 71.78 ms | 2.86倍 |
| 有向閉路検出。16.5万頂点・64万辺のDAG | 89.37 ms | 6.749 ms | 13.24倍 |
| 支配木。16.5万頂点・64万辺、全頂点に到達可能 | 145.67 ms | 56.35 ms | 2.58倍 |
| 最大独立集合。40頂点、各頂点対に約1/9の確率で辺 | 6.727 ms | 2.037 ms | 3.30倍 |
| 二部マッチングの最大化。左右17万頂点ずつ、自己番号同士の辺を各左頂点で最初に登録 | 4.318 ms | 0.606 ms | 7.12倍 |
| 最小シュタイナー木。900頂点・6,299辺・指定頂点8個 | 66.02 ms | 54.53 ms | 1.21倍 |
| LCA照会。18万頂点のランダム木、55万照会 | 99.80 ms | 30.80 ms | 3.24倍 |
| HLDの `path_ordered`。18万頂点のランダム木、55万照会 | 133.67 ms | 85.59 ms | 1.56倍 |
| Cartesian Tree。昇順の250万要素 | 4.506 ms | 3.083 ms | 1.46倍 |
| 重心分解。18万頂点のランダム木 | 297.20 ms | 195.01 ms | 1.52倍 |
| DSU on Treeの構築。18万頂点の隣接リストを左辺値で渡す | 35.95 ms | 29.74 ms | 1.21倍 |
| 木の直径。18万頂点の重みなしランダム木 | 14.88 ms | 11.38 ms | 1.31倍 |
| 座標圧縮の `coordinate_zip::zip`。56万件のランダムな64ビット整数 | 102.00 ms | 47.13 ms | 2.16倍 |
| 重み付きUnion-Findの `diff`。18万頂点を併合済み、80万照会 | 7.510 ms | 4.760 ms | 1.58倍 |
| 永続キュー。50万件の追加、長さは6前後 | 31.63 ms | 3.113 ms | 10.16倍 |
| マンハッタン最小全域木。座標の絶対値が $10^9$ 以下の17万点 | 286.55 ms | 201.50 ms | 1.42倍 |
| 長方形の和集合面積。21万枚 | 400.27 ms | 251.84 ms | 1.59倍 |
| Bostan–Mori。法998244353、32,768階の漸化式の第1,234,567,891,011項 | 386.75 ms | 287.01 ms | 1.35倍 |
| ラン列挙。26種類の文字から選んだ60万文字 | 232.32 ms | 172.21 ms | 1.35倍 |

### 入力や操作による違い

- Binary Liftingで同じ80万照会の集約値を求める `prod` は 111.07 ms → 55.21 ms。
- 全頂点が一つの閉路に乗るFunctional Graphは 22.50 ms → 22.57 ms。
- HLDの構築は 63.54 ms → 59.92 ms。
- Cartesian Treeを同じ長さのランダム列から構築すると 19.09 ms → 17.77 ms。
- 10万頂点のパスの重心分解は 50.66 ms → 46.09 ms。重み付きの木の直径は 19.05 ms → 15.99 ms。
- 座標圧縮の入力が昇順なら 23.75 ms → 0.562 ms。整列済みの入力を1回走査します。
- 永続キューで毎回最新の版に追加する35万件は 16.75 ms → 0.853 ms。この履歴は祖先表を作らずに処理します。
- マンハッタン最小全域木で同じ点の座標を拡大し、内部で128ビット計算を使った場合は 266.43 ms → 269.33 ms。
- ラン列挙は4種類のランダムな文字列で 251.08 ms → 207.15 ms、4文字周期の入力で 100.12 ms → 85.60 ms。LCPの作業領域は $O(N)$ です。

Library Checkerの公式16題・359ケース、変更した20本のC++23テンプレート互換性と掲載例80件を確認しました。UBSanで、分岐する永続キューを `deque` と、二次元の幾何を愚直解と、順序付きHLDのパスを頂点列と照合しました。バイト列のラン列挙、64ビットの端点、非可換なBinary Lifting、重み付きUnion-Findの利用者定義型、各法のFPSも検証しました。

## グラフ・数論・文字列など20本の高速化（2026-12-01）

g++ 14.2、C++23、`-O2` で同じ入力を使い、旧版 [7276be1](https://github.com/yuki-4869/Algorithm/tree/7276be1f3d6456abc83570ea2ca4ae97dbcf8479) と比較しました。入力生成と出力を除き、旧版と新版で実行順を入れ替えながら各5回計測した中央値です。線形篩の100万のケースは各7回、Aho–Corasickの構築・全体照合は各9回です。

| 対象 | 旧版 | 新版 | 倍率 |
| --- | ---: | ---: | ---: |
| 静的区間の異種数。24万要素・24万照会、値の幅15万 | 57.89 ms | 12.85 ms | 4.50倍 |
| Wavelet Matrixの構築。24万要素、値の幅15万 | 53.79 ms | 42.48 ms | 1.27倍 |
| 法つきXOR畳み込み。長さ $2^{19}$ の列2本 | 92.05 ms | 30.17 ms | 3.05倍 |
| 最近点対。座標の絶対値が $10^9$ 以下の26万点 | 56.27 ms | 44.97 ms | 1.25倍 |
| 補グラフの連結成分。18万頂点・57万辺 | 56.30 ms | 6.91 ms | 8.15倍 |
| 三角形列挙。18万頂点・約57万辺の疎グラフ | 44.02 ms | 18.08 ms | 2.44倍 |
| 無向オイラー路。18万頂点・63万辺、多重辺を含む | 234.68 ms | 53.80 ms | 4.36倍 |
| Kruskal。18万頂点・100万辺、符号付き64ビット重み | 174.31 ms | 67.10 ms | 2.60倍 |
| 重み付きSCC。18万頂点・100万辺 | 304.94 ms | 171.32 ms | 1.78倍 |
| GF(2)ガウス消去。1800行・1800変数 | 30.38 ms | 14.30 ms | 2.12倍 |
| XOR基底。64ビット値65万件の挿入と存在判定 | 285.30 ms | 126.79 ms | 2.25倍 |
| 二項係数の前方和。$N=700{,}000$、$K=N-256$ から32件、階乗は前計算済み | 68.31 ms | 0.013 ms | 約5,400倍 |
| 離散対数。法 $10^{12}+39$ で3照会 | 232.15 ms | 94.80 ms | 2.45倍 |
| 約数ゼータ変換。200万要素 | 13.79 ms | 9.50 ms | 1.45倍 |
| 線形篩。100万までの `spf`・`phi`・`mu` の構築 | 6.52 ms | 4.96 ms | 1.32倍 |
| Pollard Rho。$10^{18}$ 付近の半素数90件 | 361.19 ms | 35.62 ms | 10.14倍 |
| 有界ナップサック。容量7万、上限が1個か容量から選べる個数以上の品物220種 | 49.01 ms | 16.08 ms | 3.05倍 |
| Aho–Corasickの `build()`。長さ9の英小文字パターン6.5万件 | 130.17 ms | 91.75 ms | 1.42倍 |
| Z配列。ランダムな英小文字400万字 | 6.49 ms | 2.99 ms | 2.17倍 |
| 根付き部分木同型判定。35万頂点のパス | 121.65 ms | 5.78 ms | 21.06倍 |

### 入力や操作による違い

- 800万字のうち約100文字目でパターンが一致する場合、`contains` 4回で 93.55 ms → 0.006 ms。
- Aho–Corasickで英小文字800万字を最後まで読む `count_all` は 397.30 ms → 425.15 ms。
- 二項係数前方和で同じ $N$ の中央の $K$ を1回求めると 1.14 ms → 0.52 ms。
- 有界ナップサックで全品物の上限を35個にすると 51.27 ms → 50.99 ms。
- 区間異種数で値を符号付き64ビット全域から選ぶと 60.39 ms → 59.44 ms。
- 600頂点・23,000辺の三角形列挙は 1.45 ms → 1.45 ms。
- 同じ辺構成で重みなしのSCCは 255.87 ms → 130.51 ms。
- 35万頂点のランダム木で部分木同型判定は 126.12 ms → 45.73 ms。
- 同じ26万点を拡大して128ビットで距離を計算すると 57.58 ms → 49.30 ms。
- 400万までの線形篩は 75.83 ms → 73.38 ms。

Kruskalの基数ソートと離散対数のハッシュ表は作業メモリを増やして実行時間を短縮します。離散対数はハッシュ表で衝突が続く場合にソートへ切り替えるため、最悪計算量は従来と同じです。

Library Checkerの公式16題・358ケース、変更した20本のC++23テンプレート互換性と掲載例80件を確認しました。UBSanを有効にして愚直解や旧版と比較し、32万件超の小さい法の離散対数、64ビット境界値のXOR畳み込みと素因数分解、等重みのKruskal、空区間、部分木の同型判定なども確認しました。

## 整数演算・グラフ・文字列など7本の高速化（2026-11-30）

g++ 14.2、C++23、`-O2` で入力を共通にして、ライブラリ操作を旧版 `85a7cf9` と新版で各5回ずつ計測した中央値です。入力生成や入出力は計測に含めていません。

| 対象 | 旧版 | 新版 | 倍率 |
| --- | ---: | ---: | ---: |
| 符号付き floor_sum、50万件。係数の絶対値・法は10億以下 | 147.34 ms | 74.63 ms | 1.97倍 |
| 符号付き floor_sum、50万件。符号付き64ビットの係数 | 176.32 ms | 99.92 ms | 1.76倍 |
| 整数平方根、64ビット入力50万件 | 109.98 ms | 3.62 ms | 30.37倍 |
| 整数根、指数2〜63の50万件 | 47.30 ms | 21.84 ms | 2.17倍 |
| 2-SAT、30万変数・60万節を登録して1回判定 | 106.71 ms | 59.08 ms | 1.81倍 |
| 同じ2-SATを節追加なしで3回判定 | 310.55 ms | 58.46 ms | 5.31倍 |
| 長方形加算・点取得、20万点で構築 | 94.33 ms | 72.78 ms | 1.30倍 |
| 接尾辞配列・LCP、50万バイトの列で150万照会 | 198.69 ms | 44.82 ms | 4.43倍 |
| ワイルドカードなし、40万バイトと10万バイト | 77.95 ms | 1.59 ms | 49.13倍 |
| 片方にワイルドカード、40万バイトと10万バイト | 79.28 ms | 45.68 ms | 1.74倍 |
| 両方にワイルドカード、40万バイトと10万バイト | 80.00 ms | 64.78 ms | 1.24倍 |
| 木の距離頻度表、15万頂点のパス | 1,490.83 ms | 451.63 ms | 3.30倍 |

単純な含意の鎖を1回だけ解く2-SATは10.23→11.97 ms、接尾辞配列・LCPの構築は43.38→46.41 msでした。木の距離頻度表のランダム木は246.38→251.72 ms、長方形加算・点取得の照会は306.71→292.38 msでした。

Library Checker公式152ケースとC++23の基本テンプレート・掲載例28件を検証しました。64ビットの境界値、LCPとワイルドカードの愚直比較、2-SATの全割り当て比較、木の距離頻度表の愚直比較と2法による復元もUBSanを有効にして確認しました。

## 区間転倒数・編集距離・片側凸 min-plus 畳み込みの高速化（2026-11-29）

g++ 14.2、C++23、`-O2` の同一環境で、ライブラリ呼び出しだけを新旧それぞれ5回ずつ計測した中央値です。入力を作る時間と入出力は含めていません。

| 対象・入力 | 変更前 | 変更後 |
| --- | ---: | ---: |
| 静的区間転倒数・10万要素と10万ランダム区間 | 497.70 ms | 89.32 ms |
| 編集距離・26種類の文字で各6,000文字 | 129.06 ms | 1.25 ms |
| min-plus 畳み込み・各524,288要素、片側が等差 | 15.19 ms | 7.98 ms |
| min-plus 畳み込み・各524,288要素、両側が凸 | 15.97 ms | 3.94 ms |

片側だけが二次式の凸列で、もう片方がランダムな各524,288要素の計測は17.98 msから17.67 msでした。静的区間転倒数は少数クエリで Fenwick 木を使います。編集距離は `string`・`string_view` の2入力でビット並列化し、一般の数列には1行DPを使います。

転倒数と min-plus 畳み込みの Library Checker 公式54ケース、転倒数4,000件と min-plus 畳み込み10,027件の愚直解との比較、編集距離の短い2値文字列65,025対の全探索と64ビット境界をまたぐランダム比較を行いました。基本テンプレートと掲載例の組み合わせ12件も確認しました。

## 全ページの説明見直し（2026-11-29）

公開コード [7bf3da2](https://github.com/yuki-4869/Algorithm/tree/7bf3da296e2f89ab1585bf9029f782e6ee8fcc37) のC++141本と素数表1件を、それぞれのページに対応付けて確認しました。C++23で掲載例141件、基本テンプレートと組み合わせた使用例415件をそれぞれコンパイル・実行し、計556件が成功しました。サイトの生成時には内部リンクと配布コードのハッシュも照合します。

```sh
python3 tests/check-library.py --source source --acl ac-library --output /tmp/algorithm-checks
SOURCE_DIR=source npm run build
npm run check
SOURCE_DIR=source npm test
```

以下の表と計測値は、それぞれの改訂当時の記録です。

## 重複を除いた上位・下位2つ（2026-11-14）

[Seg](DataStructureSegment/segtree_wrappers.md) にSegMaxSecond・SegMinSecond、[LazySeg](DataStructureSegment/lazy_segtree_wrappers.md) に区間加算版・区間代入版の計4型を追加しました。
すべてS={first,second,count}で、countは保持する異なる値の個数を0・1・2で表します。番兵値を使わずlong longの両端を保持できます。

| 検証 | 結果 |
| --- | --- |
| 通常・NDEBUG・ASan/UBSan | 各8,994,563件で成功 |
| 3種類の値からなる長さ7以下の全列挙 | 全区間の異なる上位・下位2つが直接ソート・重複除去と一致 |
| 6型・120,000回のランダム操作 | 点更新、区間加算・代入、境界探索、全体取得が通常配列と一致 |
| モノイド・写像の法則 | 単位元・結合則、加算・代入の分配、タグ合成順が一致 |
| 空区間・全要素同値・LLONG_MIN/MAX | 無効な第2値を参照せず、代入後はcount=1、空区間はcount=0 |
| 構築・コピー・ムーブ・200,000要素 | 成功。LazySegの不正入力検査とムーブ元の空状態も確認 |
| 既存のLazySeg・Beatsラッパー | 回帰テストと163,840グループステップが成功 |

専用テストは `tests/second_extrema_test.cpp` で、公開時にも通常・NDEBUGで実行します。
ASan/UBSanでは実行環境の制限によりLeakSanitizerを無効にしています。
Segのn構築は未設定の葉、LazySegの具体型のn構築は0の実要素です。加算後の値・加算タグの合成はlong longに収めてください。

## Link-Cut Tree 3版の追加（2026-11-14）

[基本版](Tree/link_cut_tree_basic.md)・[パス集計版](Tree/link_cut_tree.md)・[遅延更新版](Tree/lazy_link_cut_tree.md) を追加しました。
3版はそれぞれ単独で使用でき、同時に貼り付けても名前が衝突しません。
設定済みのLCTSum・LCTMin・LCTMax・LCTAddSum・LCTAssignMinも収録しています。

| 検証 | 結果 |
| --- | --- |
| 通常・NDEBUG・ASan/UBSan | 各12,074,850件で成功 |
| 5頂点以下の全ての単純な森 | 愚直なパス探索と連結性・根指定LCA・親・距離・k番目を照合 |
| 200,000回のランダム操作 | 辺の追加削除・失敗操作・一点更新・パス更新・境界探索を照合 |
| 非可換演算・更新 | 行列積と共役変換、アフィン更新の合成順を照合 |
| 200,000頂点のパス・星 | 反転、切断、再接続、集計・遅延更新・境界探索が成功 |
| 独立コピー・不正入力 | コピー元を変更せず、範囲外・非連結パスなどでは無出力停止 |
| 3テンプレート・掲載例 | 新規3本について12件のコンパイル・実行が成功 |

専用テストは `tests/link_cut_tree_test.cpp` で、公開時にも通常・NDEBUGで実行します。
ASan/UBSanでは実行環境の制限によりLeakSanitizerを無効にしています。
木の各操作は償却O(log N)です。コピーは独立したO(N)の複製で、部分木・成分の値の集計や更新は対象外です。

## FPS一式の復元・改訂（2026-11-06）

[998244353版](FPSandPolynomial/fps.md)・[1000000007版](FPSandPolynomial/fps_mod1000000007.md) と、Bostan–Mori、多点評価／補間、多項式総積、組合せ数列を追加しました。
提供された旧6ファイルから、主要な関数名を維持して改訂しています。4つの拡張の係数型を選択したFPSに合わせ、両方の法で利用できます。

| 検証 | 結果 |
| --- | --- |
| 両方の法×通常・NDEBUG・ASan/UBSanの6構成 | 各80,798件で成功 |
| 両方の法×code/codet/codecf×通常・NDEBUGの12構成 | 各80,798件で成功 |
| 負の項数・シフト、零の除数、不正な定数項、重複点補間、配列長不一致など | 各構成で12種類の無言停止を確認 |
| 新規6ファイルの末尾例×3テンプレート、および説明ページの例 | 24件のC++23コンパイル・実行成功 |
| 4拡張を個別に貼り、両方のFPS本体と末尾例を使用 | 本体を含め10件成功 |
| 逆数・sqrt・log/exp・微分恒等式 | 998244353で65,539項、1000000007で16,387項が成功 |
| 多点評価・補間の再利用、Stirling数、分割数 | 1,001点、8,193次、10,000までを独立計算と比較して一致 |

小規模では畳み込み・微積分・逆数・log/exp・累乗・平方根・筆算除算・Taylor shift、漸化式、補間、組合せ数列を愚直解と比較しています。
閾値32・60・2冪の前後、空・零・定数、先頭0、LLONG_MAXの指数・添字も確認しました。有限列の最短漸化式は小さい列で独立した連立方程式の判定とも比較しています。
ASan/UBSanでは実行環境の制限でLeakSanitizerを無効にしています。

整数逆元・階乗のキャッシュ、必要な接頭辞のみの処理、998244353版逆数のNTT再利用、補間用逆元の一括計算、総積のコピー削減、第一種Stirling数の倍長化、分割数のFPS逆数による計算を行っています。
旧版と同じ入力・g++ -O2・3回の中央値では、998244353版の逆数65,536項が29.41→9.73ms、分割数100,000項が123.73→20.26msでした。測定値は環境・入力に依存します。

`FPSPointSet`の内部データn・sz・x・pは非公開にしています。外部から直接変更する旧コードは移行が必要です。
旧版CRTの整数復元は長さ制限内で安全であり、この部分を誤りとして修正したものではありません。今回の検証は全入力の正当性の証明ではありません。

専用テストは `tests/check-fps.py`・`tests/check-fps-large.py` と対応するhppです。公開時にも両法と3テンプレート、大きい次数を検証します。

```sh
python3 tests/check-fps.py --source source --acl ac-library --templates --output /tmp/fps-templates
python3 tests/check-fps.py --source source --acl ac-library --sanitizers --output /tmp/fps-sanitizers
python3 tests/check-fps-large.py --source source --acl ac-library --output /tmp/fps-large
```

## 二部最大マッチングの追加検証（2026-10-23）

[Hopcroft–Karp法](Graph/hopcroft_karp.md) を追加しました。専用テストは `tests/hopcroft_karp_test.cpp` です。

| 検証 | 結果 |
| --- | --- |
| 左右各0〜4頂点の全74,963グラフを部分集合DPの全探索と比較 | 最大対応数が一致 |
| 復元した辺・対応先の対称性・端点の一意性・最小頂点被覆 | 全辺を被覆し、被覆頂点数と最適対応数が一致 |
| 36,000回の辺の逐次追加、多重辺、1,200個の追加ランダムグラフをACLの最大流と比較 | 一致 |
| 左右0頂点・孤立点・コピー・ムーブ・範囲違反 | 成功。範囲違反はNDEBUGでも無言で停止 |
| 左右各200,000頂点の長い増加路、200,000対1の星 | 再帰なしで正しい最大対応と被覆を取得 |
| 通常・NDEBUG・AddressSanitizer/UBSan | 各4,523,282件、87,566状態で成功。環境の制限でLeakSanitizerは無効 |

## 永続セグメント木のACL形式・永続遅延版の検証（2026-10-22）

通常版の全公開操作をACL形式に揃え、永続遅延版を追加しました。両方とも木のコピーでO(1)の版の保存を行います。

| 対象 | 検証 | 結果 |
| --- | --- | --- |
| [永続セグメント木](DataStructureSegment/persistent_segment_tree.md) | 三値列の全区間、二値列の左右探索、48,000回の過去の版からの分岐更新をACL・通常配列と比較 | 4,688,873件成功 |
| [永続遅延セグメント木](DataStructureSegment/persistent_lazy_segment_tree.md) | 三値列の全区間更新・取得、アフィン変換48,000回・区間代入12,000回の分岐をACL・通常配列と比較 | 5,531,354件成功 |
| 両方 | N=0・1・LLONG_MAX、非可換集約、左右探索、容量、コピー・ムーブ、元の木を破棄した後の利用、ノードの破棄 | 成功 |
| 遅延版 | 非可換な更新合成、単位元を変える写像、等値比較・デフォルト構築を持たない型、constな読み取りで追加確保0個 | 成功 |
| 両方 | 通常ビルド・NDEBUG・AddressSanitizer/UBSanで同じ専用テスト | 成功。実行環境の制限でLeakSanitizerは無効 |

専用テストは `tests/persistent_segment_tree_test.cpp` と `tests/persistent_lazy_segment_tree_test.cpp` に保存し、公開時にも通常ビルド・NDEBUGで実行します。
通常版の旧根ポインタAPIからの移行方法は、使い方ページに記載しています。
全67本について、3種類の基本テンプレートとの貼り付け・末尾の基本例・サイトの使用例を合わせた260件のC++23コンパイル・実行も成功しています。

## 2026-10-17の全体整形後の検証

`code`・`codet`・`codecf` の3テンプレートは、先頭のGitHubコードページへのリンク1行だけをコメントとして残しています。それ以外の62ファイルの末尾は「細かい注意点 → 使える関数一覧 → 基本の関数」の順です。実装本体から余分なコメントとライブラリ側のincludeを除去しました。
`code`・`codet`・`codecf`との貼り付け、基本例とサイトの使用例で252件のコンパイル・実行を確認しています。codecfには共通設定に記したACLヘッダーを補います。
RangeSetの524,288操作、座標圧縮の131,072ステップ、セグ木の163,840グループステップを含む回帰テスト、およびAND順列の独立した二部マッチングとの比較も成功しています。
前提違反のテストは子プロセスで実行し、無言で停止することを確認します。座標圧縮・セグ木はNDEBUGでも検証しています。テストはサイト用リポジトリのtestsに保存しています。

以下は従来の改訂・検証記録です。例外に関する記述は当時の結果であり、現在の検出時の動作は「メッセージなしで停止」に統一されています。


[使い方の目次](index.md) · [優先して確認・修正する項目](../review-notes.md#優先して確認修正する項目)

確認日: 2026-10-15（日本時間）

## RangeSet改訂後の追加確認

[改訂版コード](https://github.com/yuki-4869/Algorithm/blob/56ecc78753f54a85b653e23783dcab7ea0c48eb6/DataStructureBasic/range_set.cpp) と [専用テスト](../../tests/range_set_test.cpp) を確認しました。
RangeSetの新しい掲載例と旧不具合の再現ケースは、ソースを書き換えずC++23で成功しています。
その後の座標圧縮・遅延セグ木・Beats拡張の追加改訂と確認は、下の節を参照してください。

| 確認内容 | 結果 |
| --- | --- |
| 新しい掲載例と基本テンプレートとの組み合わせ | コンパイル・実行成功 |
| 専用テスト（ソースの標準ヘッダだけで使用） | コンパイル・実行成功 |
| 整数集合とのランダム比較 | int / long long各262,144操作、合計524,288操作で一致 |
| 座標・個数の型の端、空区間、コピー・ムーブ | 成功 |
| AddressSanitizer・UBSan・デバッグイテレータ | エラーなし。実行環境の制限でLeakSanitizerは無効 |

```sh
g++ -std=c++23 -O2 tests/range_set_test.cpp -o /tmp/range_set_test
/tmp/range_set_test
python3 tests/check_examples.py \
  --only DataStructureBasic/range_set.cpp \
  --acl /path/to/ac-library --output /tmp/range_set_examples
```

以下の全ファイル検証のうち、RangeSet・座標圧縮・遅延セグ木・Beats拡張の結果は改訂版で更新しています。

## 座標圧縮改訂後の追加確認

[改訂版コード](https://github.com/yuki-4869/Algorithm/blob/0eacd5e38b1bf98e3870a77821d54cee82f011e0/DataStructureBasic/coordinate_compression.cpp) と [専用テスト](../../tests/coordinate_compression_test.cpp) を確認しました。
新しい掲載例は、宣言順の書き換えなどをせず、そのままC++23で成功しています。座標圧縮の改訂時点では、他の64ファイルのソースを変更していません。その後の変更は次の節に記録しています。

| 確認内容 | 結果 |
| --- | --- |
| 専用テストと基本テンプレートを併用する掲載例 | コンパイル・実行成功 |
| 独立な集合とのランダム比較 | 昇順long long / 降順int各65,536ステップ、計131,072ステップで一致 |
| 空表・未構築・未登録値・範囲外番号・自己参照・コピー・ムーブ | 成功 |
| 型の最小値・最大値、文字列・pair・tuple・bool、独自の比較器 | 成功 |
| NDEBUGを有効にした検証 | 成功。未構築・境界の検出も有効 |
| AddressSanitizer・UBSan・デバッグイテレータ | エラーなし。実行環境の制限でLeakSanitizerは無効 |

```sh
g++ -std=c++23 -O2 tests/coordinate_compression_test.cpp -o /tmp/coordinate_zip_test
/tmp/coordinate_zip_test
python3 tests/check_examples.py \
  --only DataStructureBasic/coordinate_compression.cpp \
  --acl /path/to/ac-library --output /tmp/coordinate_zip_examples
```

## 遅延セグ木・Beats拡張改訂後の追加確認

[遅延セグ木の改訂コード](https://github.com/yuki-4869/Algorithm/blob/f9177dec185cbc540c81fa7c94c944c1e87348ac/DataStructureSegment/lazy_segtree_wrappers.cpp)、[Beats拡張の改訂コード](https://github.com/yuki-4869/Algorithm/blob/f9177dec185cbc540c81fa7c94c944c1e87348ac/DataStructureSegment/segment_tree_beats_extra.cpp) と [専用テスト](../../tests/segment_wrappers_test.cpp) を確認しました。
この改訂で変更した配布ソースはこの2ファイルだけです。他の63ファイルの結果は直前の検証結果を引き継いでいます。

| 確認内容 | 結果 |
| --- | --- |
| 改訂前・改訂後それぞれの掲載例 | 2 / 2件ともコンパイル・実行成功。ソース修正による対処は不要 |
| 遅延セグ木17種類・Beats拡張4種類 | 既定構築・要素数・配列・コピー・ムーブ・空状態・入力検査に成功 |
| 独立な配列とのランダム比較 | 32 seed × 1,024ステップ × 5群、計163,840グループステップで一致 |
| 個別確認 | 負係数の一次変換・別mod・転倒数・等差数列・境界探索・商の一括更新・整数平方根・bit62に成功 |
| 最適化・警告・NDEBUG | `-O2 -DNDEBUG -Wall -Wextra -Wconversion -Wshadow -Werror`で成功 |
| AddressSanitizer・UBSan・デバッグイテレータ | エラーなし。実行環境の制限でLeakSanitizerは無効 |

各グループステップでは複数の木を同時に照合しています。Beatsの非線形更新は単発最悪O(N)で、任意の混在操作列への一律の対数償却評価はしていません。値・中間結果・和のlong longへの収まりは利用側の制約です。

```sh
g++ -std=c++23 -O2 -DNDEBUG -Wall -Wextra -Wconversion -Wshadow -Werror \
  -I/path/to/ac-library tests/segment_wrappers_test.cpp -o /tmp/segment_wrappers_test
/tmp/segment_wrappers_test
python3 tests/check_examples.py \
  --only DataStructureSegment/lazy_segtree_wrappers.cpp \
  --only DataStructureSegment/segment_tree_beats_extra.cpp \
  --acl /path/to/ac-library --output /tmp/segment_wrappers_examples
```

## 初回整理時の結果

| 確認内容 | 結果 |
| --- | --- |
| 各ページの準備・対処を行った掲載例 | **65 / 65件でコンパイル・実行成功** |
| 同じ依存定義で元ファイルの不備を直さずにコンパイル | **61 / 65件で成功、4件でエラー** |
| 掲載例以外の個別確認 | RangeSet・座標圧縮・遅延セグ木・Beats拡張の旧不具合は修正・再確認済み。負の完全平方数の約数列挙には不具合が残る |

65件はC++コード64ファイルと素数データ1ファイルです。
このライブラリは貼り付け用スニペット集なので、元ファイルの確認でも型エイリアス・マクロ・ACLなどの依存定義とmainを用意しています。
追記用main、関数内スニペット、穴埋め用の演算は完成例として確認しています。成功件数は各ファイルが単独でコンパイルできることや、全APIの成功を表すものではありません。

## 環境・再現方法

| 項目 | 使用した環境 |
| --- | --- |
| コンパイラ | GCC 13.3.0（Ubuntu 13.3.0-6ubuntu2~24.04） |
| 言語・オプション | `-std=c++23 -O0`（assertを有効にして実行） |
| ACL | [864245a00b00dd008d1abfdc239618fdb7d139da](https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da) |
| 実行環境 | Linux、64bit |

[検証スクリプト](../../tests/check_examples.py)は、説明ページの「使用例」を読み取り、一時フォルダ内でコードを組み立てます。配布するC++ファイルは書き換えません。

```sh
python3 tests/check_examples.py \
  --acl /path/to/ac-library \
  --output /tmp/algorithm-cpp23-checks
```

コンパイルログと結果のJSONは指定した出力先に保存します。
スクリプトの終了コード0は選択した掲載例（指定なしなら65件）とRangeSet・座標圧縮・遅延セグ木・Beats拡張の回帰ケースの成功を表します。元コードのエラーと個別の不具合確認はJSONの `raw` と `targeted` を参照してください。

## 初回整理時の旧ソースでコンパイルできなかったもの

| 対象 | 原因 | 掲載例で行った対処 |
| --- | --- | --- |
| [動的連結性（オンライン）](DataStructureAdvanced/dynamic_connectivity.md) | 全角空白が識別子として解釈される | コメント外の全角空白を半角に置換 |
| [Cartesian Tree](Tree/cartesian_tree.md) | グローバル使用例のvが未宣言 | クラス定義を使い、呼び出し例をmainへ移動 |
| [全方位木DP](Tree/rerooting.md) | 未記入のDP identity()がreturn;のまま | 汎用クラスだけを使用するか、問題固有のDP例を完成 |
| [動的連結性（オフライン）](Graph/offline_dynamic_connectivity.md) | 基本テンプレートのpマクロとp(n)が衝突 | 定義の前で#undef pを行う、またはマクロ名を変更 |

現在の公開コードでは上記の4本を実際の掲載例と基本テンプレートで確認しています。

## 旧版の再現結果と改訂後の状態

| 対象 | 確認した操作 | 旧版の結果 | 現行版の結果 |
| --- | --- | --- | --- |
| [RangeSet::erase](DataStructureBasic/range_set.md) | insert(1,10) → erase(3,7) | setの要素への代入でコンパイルエラー | 成功。削除数4、総被覆数5 |
| [RangeSet::covered / mex](DataStructureBasic/range_set.md) | insert(5,10) → insert(1,5) → covered(1,10), mex(1) | false, 5 | true, 10 |
| [RangeSet::erase](DataStructureBasic/range_set.md) | 旧版の代入エラーだけを除去して部分削除を確認 | 削除数7、総被覆数2 | 改訂版は検証用修正不要。削除数4、総被覆数5 |
| [座標圧縮](DataStructureBasic/coordinate_compression.md) | 既定のusing宣言と構築状態 | 旧版は宣言順でコンパイルエラー。NDEBUGでは未構築の検査も消える | 宣言順を修正。状態・境界検査をNDEBUGでも実施 |
| [永続セグメント木](DataStructureSegment/persistent_segment_tree.md) | NODES=1の上限超過更新、N=LLONG_MAXの末尾更新 | AddressSanitizerで範囲外書き込み、UBSanで中点の整数オーバーフローを再現 | 容量超過は書き込み前に停止。中点計算を修正し、巨大な添字での更新・取得・境界探索が成功 |
| [約数列挙](MathNumberTheory/divisors.md) | get_divisors(-4) | -4 -2 -2 -1 1 2 2 4 | 未修正。期待値は -4 -2 -1 1 2 4 |

旧RangeSetの結果は [改訂前の版](https://github.com/yuki-4869/Algorithm/blob/335d61be5c0f520c94a7bc0a81b3257b52dae4f4/DataStructureBasic/range_set.cpp) に対する記録です。

## ファイル別の確認結果

| 説明ページ | 掲載例（C++23） | 元コードのコンパイル・準備 |
| --- | --- | --- |
| [約数列挙](MathNumberTheory/divisors.md) | コンパイル・実行成功 | 成功 |
| [mod累乗・逆元](MathNumberTheory/mod_pow_inverse.md) | コンパイル・実行成功 | 成功 |
| [10^6 以下の素数表](MathNumberTheory/primes_upto_1000000.md) | コンパイル・実行成功 | 成功（全78,498個を初期化子として使用） |
| [回文半径](String/palindrome_radius.md) | コンパイル・実行成功 | 成功（Sを用意し関数内に配置） |
| [動的連結性（オンライン）](DataStructureAdvanced/dynamic_connectivity.md) | コンパイル・実行成功 | エラー（対処は上表） |
| [動的連結性（重み付き・オフライン）](Graph/offline_dynamic_connectivity_weighted.md) | コンパイル・実行成功 | 成功 |
| [区間集合（改訂版）](DataStructureBasic/range_set.md) | コンパイル・実行成功 | 成功。回帰・ランダム・型の端も追加確認 |
| [Cartesian Tree](Tree/cartesian_tree.md) | コンパイル・実行成功 | エラー（対処は上表） |
| [永続セグメント木](DataStructureSegment/persistent_segment_tree.md) | コンパイル・実行成功 | 成功。分岐更新・境界探索・容量・巨大な添字も追加確認 |
| [第二種スターリング数](MathCombinatorics/stirling_second.md) | コンパイル・実行成功 | 成功 |
| [偏角ソート](Geometry/argument_sort.md) | コンパイル・実行成功 | 成功 |
| [Implicit Treap](DataStructureAdvanced/implicit_treap.md) | コンパイル・実行成功 | 成功 |
| [二項係数の累積和](MathCombinatorics/binomial_prefix_sum.md) | コンパイル・実行成功 | 成功 |
| [約数・倍数ゼータ／メビウス変換](MathNumberTheory/divisor_multiple_transforms.md) | コンパイル・実行成功 | 成功 |
| [Sorted Implicit Treap](DataStructureAdvanced/sorted_implicit_treap.md) | コンパイル・実行成功 | 成功 |
| [重み付きUnion-Find](DataStructureBasic/weighted_union_find.md) | コンパイル・実行成功 | 成功 |
| [LCA](Tree/lca.md) | コンパイル・実行成功 | 成功 |
| [Heavy-Light Decomposition](Tree/hld.md) | コンパイル・実行成功 | 成功 |
| [Rollback Union-Find](DataStructureBasic/rollback_union_find.md) | コンパイル・実行成功 | 成功 |
| [Li Chao Tree](DiscreteConvexity/li_chao_tree.md) | コンパイル・実行成功 | 成功 |
| [Convex Hull Trick](DiscreteConvexity/convex_hull_trick.md) | コンパイル・実行成功 | 成功 |
| [Deque CHT](DiscreteConvexity/deque_cht.md) | コンパイル・実行成功 | 成功 |
| [全方位木DP](Tree/rerooting.md) | コンパイル・実行成功 | エラー（対処は上表） |
| [Aho-Corasick](String/aho_corasick.md) | コンパイル・実行成功 | 成功 |
| [Mo法](Search/mo.md) | コンパイル・実行成功 | 成功 |
| [XOR基底](LinearAlgebra/xor_basis.md) | コンパイル・実行成功 | 成功 |
| [Miller-Rabin / Pollard Rho](MathNumberTheory/miller_rabin_pollard_rho.md) | コンパイル・実行成功 | 成功 |
| [SCCと縮約DAG](Graph/scc_condensation.md) | コンパイル・実行成功 | 成功 |
| [木の直径・最遠距離](Tree/tree_diameter.md) | コンパイル・実行成功 | 成功 |
| [静的Rolling Hash](String/static_rolling_hash.md) | コンパイル・実行成功 | 成功 |
| [Wavelet Matrix](DataStructureSegment/wavelet_matrix.md) | コンパイル・実行成功 | 成功 |
| [動的重み付きWavelet Matrix](DataStructureSegment/dynamic_weighted_wavelet_matrix.md) | コンパイル・実行成功 | 成功 |
| [動的Rolling Hash](String/dynamic_rolling_hash.md) | コンパイル・実行成功 | 成功 |
| [木の重心](Tree/tree_centroid.md) | コンパイル・実行成功 | 成功 |
| [XOR畳み込み（FWHT）](FPSandPolynomial/xor_convolution.md) | コンパイル・実行成功 | 成功 |
| [Segment Tree Beats](DataStructureSegment/segment_tree_beats.md) | コンパイル・実行成功 | 成功 |
| [Segment Tree Beats の拡張（改訂版）](DataStructureSegment/segment_tree_beats_extra.md) | コンパイル・実行成功 | 成功。ソース修正不要。境界・ランダム比較も確認 |
| [拡張ユークリッド互除法](MathNumberTheory/extended_euclid.md) | コンパイル・実行成功 | 成功 |
| [座標圧縮（改訂版）](DataStructureBasic/coordinate_compression.md) | コンパイル・実行成功 | 成功。回帰・ランダム・複数型・比較器も確認 |
| [二分探索の穴埋めテンプレート](Snippets/binary_search.md) | コンパイル・実行成功 | 成功（穴埋めを記入） |
| [modintのみをincludeするテンプレート](Templates/modint_only.md) | コンパイル・実行成功 | 成功（mainを記入） |
| [Functional Graph](Graph/functional_graph.md) | コンパイル・実行成功 | 成功 |
| [オイラー路・閉路](Graph/euler_trail.md) | コンパイル・実行成功 | 成功 |
| [線形篩](MathNumberTheory/linear_sieve.md) | コンパイル・実行成功 | 成功 |
| [Binary Lifting](Graph/binary_lifting.md) | コンパイル・実行成功 | 成功 |
| [ガウス消去法](LinearAlgebra/gaussian_elimination.md) | コンパイル・実行成功 | 成功 |
| [GF(2) のガウス消去法](LinearAlgebra/gf2_gaussian_elimination.md) | コンパイル・実行成功 | 成功 |
| [Virtual Tree](Tree/virtual_tree.md) | コンパイル・実行成功 | 成功（HLDの定義を併用） |
| [DSU on Tree](Tree/dsu_on_tree.md) | コンパイル・実行成功 | 成功 |
| [動的連結性（オフライン）](Graph/offline_dynamic_connectivity.md) | コンパイル・実行成功 | エラー（対処は上表） |
| [二進文字列の順序管理](String/binary_string_order_set.md) | コンパイル・実行成功 | 成功 |
| [Trie（英小文字）](String/trie_lowercase.md) | コンパイル・実行成功 | 成功 |
| [Trie（英小文字・英大文字）](String/trie_letters.md) | コンパイル・実行成功 | 成功 |
| [Trie（数字）](String/trie_digits.md) | コンパイル・実行成功 | 成功 |
| [Trie（英小文字・数字）](String/trie_lowercase_digits.md) | コンパイル・実行成功 | 成功 |
| [ACL segtree の各種ラッパー](DataStructureSegment/segtree_wrappers.md) | コンパイル・実行成功 | 成功 |
| [ACL segtree の穴埋めテンプレート](Snippets/segtree_custom.md) | コンパイル・実行成功 | 成功（穴埋めを記入） |
| [ACL lazy_segtree の各種ラッパー（改訂版）](DataStructureSegment/lazy_segtree_wrappers.md) | コンパイル・実行成功 | 成功。ソース修正不要。全17種類・境界探索も確認 |
| [ACL lazy_segtree の穴埋めテンプレート](Snippets/lazy_segtree_custom.md) | コンパイル・実行成功 | 成功（穴埋めを記入） |
| [複数テストケース用テンプレート](Templates/multiple_test_cases.md) | コンパイル・実行成功 | 成功（mainを記入） |
| [Codeforces用テンプレート](Templates/codeforces.md) | コンパイル・実行成功 | 成功（mainを記入） |
| [整数論のまとめ](MathNumberTheory/number_theory_bundle.md) | コンパイル・実行成功 | 成功 |
| [Binary Trie](DataStructureBasic/binary_trie.md) | コンパイル・実行成功 | 成功 |
| [LowLink](Graph/lowlink.md) | コンパイル・実行成功 | 成功 |
| [基本テンプレート](template.md) | コンパイル・実行成功 | 成功（mainを記入） |

## 確認範囲

掲載例に含まれるassertと、上記の個別不具合の再現を確認しました。改訂版RangeSet・座標圧縮・遅延セグ木・Beats拡張には追加で回帰・ランダム比較・型の端・サニタイザ検証を行っています。素数データは全78,498個の初期化子をC++23で使用し、個数・先頭・末尾を確認しています。
全API・全境界値・ランダム入力・性能・オーバーフローを網羅する検証ではありません。
別バージョンのGCC、Clang、MSVCやAtCoderの実行環境で同じ結果になるかは、この確認結果に含めていません。
