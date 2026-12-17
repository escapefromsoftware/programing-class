# キュー

本体: `queue.h`、実行例: `example.c`。

mainの外で `QUEUE(q);` と宣言します。
`q.push(x)` で追加、`q.front()` で最初に入れた値を見て、`q.pop()` で削除します。
back()で最後の値も見られます。popは値を返しません。
size()/empty()/clear()/destroy()も使えます。
clearは要素数だけを0にし、destroyは確保したメモリも解放します。
リングバッファにより追加は償却O(1)、front/back/popはO(1)。int用です。


このフォルダで次を実行します。

```powershell
gcc -std=c11 -Wall -Wextra example.c -o example.exe
.\example.exe
```

直接このヘッダーをincludeするか、libraryルートのc_cpp.hでまとめて読み込めます。
