# C(Cpp)

C11で、C++に近い名前とドット記法を使うための学習用ライブラリです。
プログラミングおよび演習4の第1〜6回の事前学習資料を確認し、文字列・動的メモリ・探索・ソート・線形リスト・二分木に対応する機能をまとめています。
標準Cのヘッダーだけを利用します。

## まず使う

```c
#include "c_cpp.h"

VECTOR(v);                 /* mainの外で宣言 */
STRING(s);
PRIORITY_QUEUE(pq2);        /* pqは定義済み。pq2は独立したキュー */

int main(void){
    v.push_back(8);
    v.push_back(3);
    sort(v.begin(), v.end());
    s.assign("Hello");
    s.append(" C(Cpp)");
    pq2.push(100);
    printf("%d %s %d\n", v.front(), s.c_str(), pq2.top());
    v.destroy();
    s.destroy();
    return 0;
}
```

本体は `.h`、使い方の例は `.c` に分けています。
使う機能だけ、例えば `#include "vector/vector.h"` と読み込むこともできます。
各ヘッダーにinclude guardがあり、同じヘッダーを複数回読み込んでも定義が重複しません。

## ファイル構成

| フォルダ・ファイル | 内容 |
|---|---|
| [c_cpp.h](c_cpp.h) | 全機能を読み込むヘッダー |
| [vector](vector/) | 動的配列。int版と `VECTOR_OF(double, v)` などの型付き版 |
| [matrix](matrix/) | 動的なintの2次元配列 |
| [string](string/) | 動的文字列・連結・比較・検索・大文字小文字変換 |
| [stack](stack/) | 後入れ先出し |
| [queue](queue/) | 先入れ先出し。リングバッファ |
| [list](list/) | 双方向リスト・前後や途中への挿入・削除 |
| [set](set/) | 重複なしの二分探索木・探索・削除・3種類の巡回 |
| [cpp_style](cpp_style/) | `pq.push()`、独立した複数キュー、最小ヒープ、C++風探索・ソート |
| [algorithm](algorithm/) | count・reverse・fill・unique・accumulate・授業のソートなど |
| [heap](heap/) / [sort](sort/) / [search](search/) / [math](math/) | 戻り値や添字を直接扱う基本API |
| [examples/c_cpp_demo.c](examples/c_cpp_demo.c) | 全機能を組み合わせた実行例 |
| [all_in_one/ideone.c](all_in_one/ideone.c) | 全機能＋実行例を展開した1ファイル版 |
| [tests](tests/) | 既存機能と新しいコンテナのテスト |
| [MATERIALS.md](MATERIALS.md) | 授業資料との対応 |

## コンパイル

このlibraryフォルダで実行します。

```powershell
gcc -std=c11 -Wall -Wextra examples/c_cpp_demo.c -o demo.exe
.\demo.exe
```

自分のプログラムをリポジトリの別の場所からコンパイルする場合は、このフォルダを `-I` で指定して `#include "c_cpp.h"` を使えます。
各実行例にはmainがあるので、全ての `.c` を一度にリンクせず、使いたい実行例を1つ選びます。

IDEOneでは [all_in_one/ideone.c](all_in_one/ideone.c) を丸ごと貼り付け、最後の使用例mainとオブジェクト宣言を必要に応じて置き換えます。
ローカル用の短い `.c` はヘッダーをincludeするので、その `.c` だけをIDEOneに貼っても動きません。

## C++と異なる点

- 宣言は `VECTOR(v);` や `PRIORITY_QUEUE(pq2);` で行います。関数を生成するため、mainの外へ書きます。
- テンプレート・演算子オーバーロード・暗黙のthis・既定引数はありません。
- `v[i]` の代わりに `v.at(i)` や `v.data()[i]` を使います。`v.at(i)` は値なので、代入には `v.set(i, x)` を使います。
- resizeは `v.resize(n, 0)` のように埋める値を明示します。
- 動的メモリを持つオブジェクトは、最後に `.destroy()` で解放します。自動デストラクタはありません。
- 関数表を代入してコピーすると同じ保存領域の別名になります。独立したオブジェクトには別のマクロ宣言を使います。
- intが基本です。vectorだけは `VECTOR_OF(型, 名前)` でdouble・long long・構造体なども使えます。
- setは授業の二分探索木に沿った学習用の実装で、平衡化していません。操作はO(木の高さ)、最悪O(n)です。C++のstd::setと同じ速度保証はありません。
- マクロで宣言した状態と既定のpqは、そのCファイル内のstaticデータです。複数のCファイルにまたがる共有オブジェクトとしては使いません。

空のコンテナからの取り出し、範囲外アクセス、メモリ確保失敗などはエラーを表示して終了します。
各APIの前提条件とC++との差は、各フォルダのREADMEを参照してください。

## テスト

Pythonとgccがあれば、全実行例・1ファイル版・テスト・複数Cファイルからのincludeをまとめて確認できます。

```powershell
python tests/run_tests.py
```

出力先はgitignore対象の `build/tests/` です。テスト用のassertを有効にするため、テストに `-DNDEBUG` は指定しません。
コンテナのランダム操作・独立性・文字列の自己代入・ポインタ境界・メモリ確保と解放を確認します。

## Microsoft IME用の入力辞書

[ime/README.md](ime/README.md) に取り込み手順と読み方の例をまとめています。
`ime/Microsoft-IME-C-Cpp.txt` をMicrosoft IMEの「テキスト ファイルからの登録」で取り込めます。
154件の宣言・短い呼び出しを登録できます。`entries-UTF8.tsv` は読みと内容の確認用です。
登録語は60文字以内です。長いアルゴリズム本体は含まれず、ライブラリをincludeして使うための入力補助です。