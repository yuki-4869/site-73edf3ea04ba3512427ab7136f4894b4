# 時間計測（AHC）

単調増加する `std::chrono::steady_clock` で実時間をミリ秒単位で計測します。入出力も計測に含めるなら入力前に作ります。

## API

### コンストラクタ / reset

```cpp
explicit Timer(double limit_ms);
void reset();
```

構築した時点を起点とします。`reset()` は同じ時間予算のまま起点を現在に移します。

**制約**

- `limit_ms` は有限な非負値。

**計算量**　$O(1)$

### limit_ms / elapsed_ms / remaining_ms

```cpp
double limit_ms() const;
double elapsed_ms() const;
double remaining_ms() const;
```

時間予算、起点からの経過時間、現在の残り時間をそれぞれミリ秒で返します。残り時間の下限は0です。

**計算量**　$O(1)$

### expired / progress

```cpp
bool expired() const;
double progress() const;
```

期限に達したか、経過時間が予算に占める割合を返します。割合は最大1で、予算0なら作成直後から期限切れで割合1です。

**計算量**　$O(1)$

## 使用例

1 msだけ回す例です。2秒制限なら、入力・出力と1バッチにかかる時間を見込んで、たとえば1900 msを予算にします。

```cpp
ahc::Timer timer(1);
for (double progress; (progress = timer.progress()) < 1.0; ) {
    // 近傍を数回試す。progressを温度スケジュールに渡してもよい。
}
```
