# ソート

`sort_int_asc(a, n)` で昇順、`sort_int_desc(a, n)` で降順に並べ替える。
元のint配列を書き換える。標準ライブラリの `qsort` を利用する。
nは0以上で、実際の配列長以内にする。
比較関数は引き算を使わないので、`INT_MIN` と `INT_MAX` も比較できる。

## 実行

このフォルダで実行する。

```powershell
gcc -std=c11 -Wall -Wextra sort.c -o sort.exe
.\sort.exe
```

本体は `sort.h`、実行例は `sort.c` に分離した。ローカルでは実行例だけをコンパイルすればよい。IDEOneには library/all_in_one/ideone.c の1ファイル版を貼り付ける。最後の `main()` は使用例なので、解く問題に合わせて書き換える。

## 使用例の出力

```text
3 3 5 8
8 5 3 3
```

ヘッダーとして使う場合は `#include "sort.h"`。
