# アルゴリズム

本体: `algorithm.h`、実行例: `example.c`。

int配列の `[first, last)` を扱います。lastの要素は含めません。
first/lastは同じ配列の有効な範囲とし、firstがlastを越えないようにします。

| API | 動作 |
|---|---|
| sort / sort_desc | qsortを使う昇順 / 降順ソート |
| stable_sort | 安定なマージソート。O(n log n)、補助領域O(n) |
| insertion_sort / bubble_sort / selection_sort | 授業で扱うソート。O(n²) |
| bucket_sort(first, last, max_value) | 0〜max_valueの整数向け。O(n+値域)、補助領域O(値域) |
| find / count | 最初の一致位置のポインタ / 一致数 |
| lower_bound / upper_bound / binary_search | 昇順配列の二分探索。位置のポインタ / 存在を示すbool |
| reverse / fill / replace | 逆順 / 値で埋める / 一致値を置換 |
| copy(first, last, out) | コピーし、出力の末尾を返す。出力には十分な領域が必要 |
| unique | 連続する重複を圧縮し、有効範囲の末尾を返す |
| remove_value | 指定した値を除いた要素を前に詰め、有効範囲の末尾を返す |
| is_sorted | 昇順に整列済みか |
| min_element / max_element | 最小 / 最大の最初の位置。空ならlast |
| min(a,b) / max(a,b) / swap(&a,&b) | intの最小値 / 最大値 / 交換 |
| accumulate(first,last,initial) | long longで合計 |
| iota(first,last,start) | startから1ずつ増えるintで埋める |
| gcd(a,b) / lcm(a,b) | 0以上のintの最大公約数 / 最小公倍数（戻り値long long） |

unique/remove_valueは配列そのものの要素数を変更しません。返された末尾までが有効範囲です。
find等で末尾が返ったら、そのポインタを使って要素を読みません。
copyはコピー元とコピー先が重ならない範囲に使います。
sortの計算量は利用するCライブラリのqsort実装に依存します。
Cのstdioにremove(filename)があるため、要素を除く関数はremove_valueという名前です。


このフォルダで次を実行します。

```powershell
gcc -std=c11 -Wall -Wextra example.c -o example.exe
.\example.exe
```

直接このヘッダーをincludeするか、libraryルートのc_cpp.hでまとめて読み込めます。
