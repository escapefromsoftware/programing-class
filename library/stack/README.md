# スタック

本体: `stack.h`、実行例: `example.c`。

mainの外で `STACK(st);` と宣言します。
`st.push(x)` で追加、`st.top()` で最後に入れた値を見て、`st.pop()` で削除します。
popは値を返しません。size()/empty()/clear()/destroy()も使えます。
clearは要素数だけを0にし、destroyは確保したメモリも解放します。
動的配列により追加は償却O(1)、top/popはO(1)。int用です。


このフォルダで次を実行します。

```powershell
gcc -std=c11 -Wall -Wextra example.c -o example.exe
.\example.exe
```

直接このヘッダーをincludeするか、libraryルートのc_cpp.hでまとめて読み込めます。
