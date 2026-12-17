# C(Cpp)：C++に近い感覚で使うC版

本体は `cpp_style.h`。`cpp_style.c` はそれをincludeする実行例。IDEOneには `ideone.c` の1ファイル版を貼り付ける。
最後のmainは使用例なので、解く問題に合わせて書き換える。

## 優先度付きキュー

```c
pq.clear();
pq.push(8);
pq.push(3);
int x = pq.top();  /* 8を見る */
pq.pop();         /* 8を削除。戻り値はvoid */
pq.push(x / 2);   /* 4を追加 */
```

| C++ | このC版 |
|---|---|
| `pq.push(x)` | `pq.push(x)` |
| `pq.top()` | `pq.top()` |
| `pq.pop()` | `pq.pop()` |
| `pq.size()` | `pq.size()` |
| `pq.empty()` | `pq.empty()` |

Cの構造体と関数ポインタで、`pq.push(x)` のように呼び出せる。
既定のキューは `pq`。`pq.clear()` で空にできる。
追加のキューは `PRIORITY_QUEUE(pq2);` のようにmainの外で宣言でき、それぞれ独立した配列と要素数を持つ。
`PriorityQueue copy = pq;` のように関数表をコピーすると、同じキューの別名になる。独立したキューの作成にはマクロを使う。
容量はHEAP_CAPACITY（既定100,000個）。空でtop/popを呼ぶ、満杯でpushする操作はエラーを表示して終了する。
負の値や重複も使える。内部の保存領域は直接書き換えない。

## ソート・探索

```c
int a[] = {8, 3, 5, 3};
int n = 4;
sort(a, a + n);
int *p = lower_bound(a, a + n, 5);
int index = (int)(p - a);  /* 2 */
bool found = binary_search(a, a + n, 5);  /* true */
```

| 関数 | 意味 |
|---|---|
| `sort(a, a + n)` | 昇順に並べ替える |
| `sort_desc(a, a + n)` | 降順に並べ替える |
| `find(a, a + n, x)` | 最初の一致位置のポインタ。未ソートでも可 |
| `lower_bound(a, a + n, x)` | x以上になる最初の位置のポインタ |
| `upper_bound(a, a + n, x)` | xより大きくなる最初の位置のポインタ |
| `binary_search(a, a + n, x)` | 存在すればtrue、なければfalse |

範囲はC++と同じ `[first, last)`。末尾のポインタが指す要素は含めない。
両方のポインタは同じ配列の範囲内（末尾の1つ先を含む）とし、firstがlastを越えないようにする。
空の範囲も扱える。lower_bound・upper_bound・binary_searchは昇順ソート後に使う。
find・lower_bound・upper_boundで該当位置がない場合はlastを返す。
`p == a + n` なら、そのポインタで要素を読まない。

`gcd(a, b)` と `lcm(a, b)` も使用可。引数は0以上のint。
最小公倍数の戻り値はlong long。

C11のint用の関数で、C++のテンプレート・比較関数の指定・実行時のキュー生成には対応していない。
元の `heap_push` など、失敗を戻り値で確認できる関数も同じファイルに入っている。

## 実行

このフォルダで実行する。

```powershell
gcc -std=c11 -Wall -Wextra cpp_style.c -o cpp_style.exe
.\cpp_style.exe
```

## 出力

```text
size: 3
heap: 8 5 3
independent: pq=8 pq2=100
pq2 after pop: 30
sort: 3 3 5 8
lower_bound 5: 2
count 3: 2
binary_search 5: 1
gcd: 6
lcm: 36
```


## ドットで呼べる理由

`pq` は関数ポインタをメンバーに持つCの構造体。
例えば `pq.push` は既存の `push` 関数を指すので、`pq.push(8)` でその関数を呼べる。
クラスやC++コンパイラは使っていない。ドットなしの `push` なども使え、同じヒープを共有する。


## pq2や別の名前のキューを使う

ライブラリ内で `pq` は定義済み。次の宣言を、ライブラリのマクロ定義より後、mainより前へ追加する。

```c
PRIORITY_QUEUE(pq2);
PRIORITY_QUEUE(waiting);

int main(void){
    pq.push(8);
    pq2.push(100);
    waiting.push(-5);

    printf("%d %d %d\n", pq.top(), pq2.top(), waiting.top());
    /* 8 100 -5 */
    pq2.pop();
    /* pqとwaitingの値は変わらない */
    return 0;
}
```

この例を使う場合、ファイル末尾の使用例のpq2宣言とmainを置き換える。pq2を二重に宣言しないこと。
別のCファイルからincludeする場合は、先に `#define CPP_STYLE_NO_EXAMPLE` と書くと使用例の宣言とmainを除外できる。
マクロは関数も生成するため、mainの中では宣言できない。
名前は他の関数・変数と衝突しないものにする。
容量は各キューでHEAP_CAPACITY個。キューごとに約 `sizeof(int) * (HEAP_CAPACITY + 1)` バイトの配列を確保する。
通常の4バイトintで既定の容量なら、1つのキューにつき約400KB。
ドットなしのpush/top/popやheap_pushなどは、引き続き既定のpqだけを操作する。


## ヘッダーと最小ヒープ

`#include "cpp_style.h"` で関数とpqを読み込む。ヘッダーにはmainは含まれない。
`PRIORITY_QUEUE_MIN(smallest);` をmainの外に書くと、最小値がtopになる独立したキューを作れる。
最大ヒープと同様、容量はキューごとにHEAP_CAPACITY個（既定100,000個）。
vector/string等も必要なら、ルートの `#include "c_cpp.h"` を使う。
ヘッダーのpqはファイル内staticなので、別のCファイルのpqとは共有されない。
