# Cライブラリの使い方

`c_library.h` は基本APIのヘッダーで、`c_library.c` は実行例。全機能をIDEOneで使う場合は、ヘッダーを展開済みの `ideone.c` を丸ごと貼り付ける。問題を解くときは、最後の `main()` を書き換える。

## 入っている関数

| 関数 | 使い方・戻り値 |
|---|---|
| `heap_init()` | ヒープを空に戻す。別のテストケースを始めるときに呼ぶ |
| `heap_push(x)` | 追加する。成功1、満杯0 |
| `heap_top(&x)` | 最大値をxに入れる。成功1、空0。削除しない |
| `heap_pop(&x)` | 最大値を取り出してxに入れる。成功1、空0 |
| `heap_size()` / `heap_empty()` | 現在の要素数 / 空なら1 |
| `sort_int_asc(a, n)` | n個のintを昇順に並べ替える |
| `sort_int_desc(a, n)` | n個のintを降順に並べ替える |
| `linear_search_int(a, n, x)` | 未ソートでも検索できる。位置または-1 |
| `binary_search_int(a, n, x)` | 昇順配列から検索する。最初の一致位置または-1 |
| `lower_bound_int(a, n, x)` | 昇順配列で、x以上になる最初の位置。なければn |
| `upper_bound_int(a, n, x)` | 昇順配列で、xより大きくなる最初の位置。なければn |
| `gcd_int(a, b)` | 最大公約数。引数は0以上のint |
| `lcm_int(a, b)` | 最小公倍数。引数は0以上のint、結果はlong long |

ヒープは最大100,000個まで。負の値・0・重複も使える。最大値が先頭に来る。追加・取り出しはO(log n)、先頭を見る処理はO(1)。内部配列を直接書き換えず、追加・取り出しの関数で操作する。

ヒープは1つを使い回す設計。`heap_top` / `heap_pop` が0を返したとき、出力先の変数は変更されない。有効な変数のアドレス（`&x`）を渡すこと。

配列の探索関数の添字は0始まり。見つからなかった場合の `-1` や `n` を、そのまま配列の添字に使わない。配列長nは0以上とし、実際の配列の範囲内で指定する。

## 今日の課題2に使う例

`c_library.c` の最後の `main()` を次の内容に置き換える。

```c
int main(void){
    int n, q, x;
    if (scanf("%d %d", &n, &q) != 2) return 1;
    if (n < 1 || n > HEAP_CAPACITY || q < 0) return 1;

    heap_init();
    for (int i = 0; i < n; i++){
        if (scanf("%d", &x) != 1 || x < 0) return 1;
        if (!heap_push(x)) return 1;
    }

    for (int i = 0; i < q; i++){
        heap_pop(&x);
        heap_push(x / 2);
    }

    long long answer = 0;
    while (heap_pop(&x)) answer += x;
    printf("%lld\n", answer);
    return 0;
}
```

## 使用例の出力

```text
heap: 8 5 3
sort: 3 3 5 8
search 5: 2
count 3: 2
gcd: 6
lcm: 36
```

## ローカルでの実行

ファイルのあるフォルダで実行する。

```powershell
gcc -std=c11 -Wall -Wextra c_library.c -o c_library.exe
.\c_library.exe
```

