# 最大公約数・最小公倍数

`gcd_int(a, b)` は最大公約数をintで返す。
`lcm_int(a, b)` は最小公倍数をlong longで返す。
引数はどちらも0以上のint。

`gcd_int(0, 0)` は0と定義し、片方が0の最小公倍数も0とする。
最小公倍数の表示には `printf("%lld", ...)` を使う。

## 実行

このフォルダで実行する。

```powershell
gcc -std=c11 -Wall -Wextra math.c -o math.exe
.\math.exe
```

本体は `math.h`、実行例は `math.c` に分離した。ローカルでは実行例だけをコンパイルすればよい。IDEOneには library/all_in_one/ideone.c の1ファイル版を貼り付ける。最後の `main()` は使用例なので、解く問題に合わせて書き換える。

## 使用例の出力

```text
gcd: 6
lcm: 36
```

ヘッダーとして使う場合は `#include "math.h"`。
