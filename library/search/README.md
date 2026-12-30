# 線形探索・二分探索

全てint配列を扱い、添字は0始まり。
nは0以上で、実際の配列長以内にする。

| 関数 | 戻り値 |
|---|---|
| `linear_search_int(a, n, x)` | xと一致する最初の位置。なければ-1。未ソートでも使用可 |
| `binary_search_int(a, n, x)` | xと一致する最初の位置。なければ-1 |
| `lower_bound_int(a, n, x)` | x以上になる最初の位置。なければn |
| `upper_bound_int(a, n, x)` | xより大きくなる最初の位置。なければn |

二分探索・lower_bound・upper_boundには、昇順ソート済みの配列を渡す。
`upper_bound - lower_bound` で、その値の個数を求められる。
戻り値が-1やnのときは、その位置の配列を読まない。
線形探索はO(n)、他はO(log n)。

## 実行

このフォルダで実行する。

```powershell
gcc -std=c11 -Wall -Wextra search.c -o search.exe
.\search.exe
```

本体は `search.h`、実行例は `search.c` に分離した。ローカルでは実行例だけをコンパイルすればよい。IDEOneには library/all_in_one/ideone.c の1ファイル版を貼り付ける。最後の `main()` は使用例なので、解く問題に合わせて書き換える。

## 使用例の出力

```text
linear 5: 2
binary 5: 2
lower 3: 0
upper 3: 2
count 3: 2
```

ヘッダーとして使う場合は `#include "search.h"`。
