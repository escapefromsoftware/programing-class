# 動的な2次元配列

本体: `matrix.h`、実行例: `example.c`。

mainの外で `MATRIX(m);` と宣言します。

```c
m.resize(2, 3, 0);
m.set(1, 2, 7);
printf("%d\n", m.at(1, 2));
m.row(0)[1] = 5;
m.destroy();
```

rows()/cols()は行数・列数、size()は全要素数、empty()は要素がないかを返します。
resize(rows, cols, value)は重なる座標の値を保ち、増えた座標をvalueで埋めます。
row(i)は行の先頭、data()は全体の連続領域の先頭を返します。
添字は0始まり。列数0の行には要素がなく、row()はNULLになります。
clear()/destroy()はメモリを解放して行数・列数を0に戻します。
C++標準のmatrixではなく、授業の動的2次元配列用の補助APIです。


このフォルダで次を実行します。

```powershell
gcc -std=c11 -Wall -Wextra example.c -o example.exe
.\example.exe
```

直接このヘッダーをincludeするか、libraryルートのc_cpp.hでまとめて読み込めます。
