# 動的文字列

本体: `cpp_string.h`、実行例: `example.c`。

mainの外で `STRING(s);` と宣言します。

| メソッド | 意味 |
|---|---|
| assign(text) / append(text) | コピーして置き換える / 末尾へ連結 |
| size() / length() / empty() | バイト数 / バイト数 / 空か |
| c_str() | 終端文字付きのconst char* |
| data() / begin() / end() | 文字領域の先頭 / 先頭 / 終端文字の位置 |
| at(i) / set(i, c) | 1文字を読む / 書き換える |
| push_back(c) / pop_back() | 末尾に1文字追加 / 1文字削除 |
| compare(text) | strcmpと同じ符号。等しい場合0 |
| find(text) / find_from(text, pos) | 一致開始位置。なければCCPP_NPOS |
| insert(pos, text) / erase(pos, count) | 挿入 / 指定数削除 |
| replace(pos, count, text) | 範囲の置換 |
| substr(pos, count) | 部分文字列を新規確保してchar*で返す。使った後freeが必要 |
| to_upper() / to_lower() | ASCIIの大文字 / 小文字へ変換 |
| equals_ignore_case(text) | ASCIIの大文字小文字を無視して比較 |
| is_palindrome() / reverse() | 回文判定 / 逆順にする |
| clear() / destroy() | 空文字列にする / 確保したメモリも解放する |

assign/append/insert/replaceには自分のc_str()や、その途中のポインタも渡せます。
内部の終端文字は自動管理します。入力textはNULLでない終端文字付き文字列とします。
文字列途中のゼロバイトは扱いません。文字数はバイト数で、UTF-8の日本語の文字数とは一致しません。
case変換・回文・逆順は授業と同じASCII等の1バイト文字向けです。
再確保する操作で、以前に取得したc_str/data/begin/endは無効になります。
終端文字やsize外をdata経由で書き換えません。
substrはC++と異なり文字列オブジェクトを返さず、freeが必要なchar*を返します。


このフォルダで次を実行します。

```powershell
gcc -std=c11 -Wall -Wextra example.c -o example.exe
.\example.exe
```

直接このヘッダーをincludeするか、libraryルートのc_cpp.hでまとめて読み込めます。
