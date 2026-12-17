# 最大ヒープ（優先度付きキュー）

`heap_init()` で初期化し、`heap_push(x)` で追加する。
`heap_top(&x)` は最大値を見るだけ、`heap_pop(&x)` は最大値を取り出す。
どちらも成功時に1、空なら0を返す。空の場合、xは変更されない。
`heap_push` は満杯の場合に0を返す。

`heap_size()` は要素数、`heap_empty()` は空なら1を返す。
容量は `HEAP_CAPACITY`（既定100,000個）。負の値・重複も利用できる。
ヒープは1つを使い回す。別のケースでは `heap_init()` でリセットする。

内部の配列は1始まりで、親は `i / 2`、左の子は `2 * i`、右の子は `2 * i + 1`。
追加と取り出しはO(log n)、最大値を見るだけならO(1)。

## 実行

このフォルダで実行する。

```powershell
gcc -std=c11 -Wall -Wextra heap.c -o heap.exe
.\heap.exe
```

本体は `heap.h`、実行例は `heap.c` に分離した。ローカルでは実行例だけをコンパイルすればよい。IDEOneには library/all_in_one/ideone.c の1ファイル版を貼り付ける。最後の `main()` は使用例なので、解く問題に合わせて書き換える。

## 使用例の出力

```text
8 5 3
```

ヘッダーとして使う場合は `#include "heap.h"`。
