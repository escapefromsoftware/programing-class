# 動的配列

本体: `vector.h`、実行例: `example.c`。

```c
VECTOR(v);
VECTOR_OF(double, weights);
typedef struct { int hp; } Monster;
VECTOR_OF(Monster, monsters);
```

全てmainの外で宣言します。各オブジェクトは独立しています。

| メソッド | 意味 |
|---|---|
| push_back(x) / pop_back() | 末尾に追加 / 末尾を削除 |
| at(i) / set(i, x) | 値を読む / 値を書き換える |
| front() / back() | 先頭 / 末尾の値 |
| size() / capacity() / empty() | 要素数 / 確保済み容量 / 空か |
| reserve(n) | 容量をn以上にする。要素数は変えない |
| resize(n, value) | 要素数を変更し、増えた部分をvalueで埋める |
| assign(n, value) | 全体をn個のvalueに置き換える |
| insert(index, value) / erase(index) | 添字を指定して挿入 / 1個削除 |
| data() / begin() / end() | 連続領域の先頭 / 先頭 / 末尾の1つ先 |
| clear() / destroy() | 要素数を0にする / メモリも解放する |

添字は0始まり。atは値を返し、参照は返しません。
insert/eraseの引数はC++のイテレータと異なり、添字です。
再確保を伴う操作で、保存していたdata/begin/endのポインタは無効になります。
空のbeginとendは等しく、差も0になります。空のdataを要素として読み書きしません。
型付き版の型にはtypedefで名前を付けた構造体や、代入可能な基本型を使います。配列型は対象外です。
構造体中のポインタなどは浅いコピーで、指す先までは複製・解放しません。
int版の末尾追加は償却O(1)、途中の挿入・削除はO(n)。


このフォルダで次を実行します。

```powershell
gcc -std=c11 -Wall -Wextra example.c -o example.exe
.\example.exe
```

直接このヘッダーをincludeするか、libraryルートのc_cpp.hでまとめて読み込めます。
