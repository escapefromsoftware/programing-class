# C(Cpp) IME登録用ファイル

WindowsのMicrosoft IME用です。ノートPCへファイルを移して取り込めます。
ライブラリ本体を展開し、Cのソースからc_cpp.hを読み込める状態で使います。

## 登録

1. `Microsoft-IME-C-Cpp.txt` をノートPCへ保存する。
2. タスクバーの「あ」または「A」を右クリックして「設定」を開く。
3. 「学習と辞書」→「ユーザー辞書ツールを開く」。
4. 辞書ツールの「ツール」→「テキスト ファイルからの登録」。
5. `Microsoft-IME-C-Cpp.txt` を選ぶ。

「単語の追加」画面から「ユーザー辞書ツール」を開く方法でも構いません。
登録後、日本語入力で読みを入力して変換します。

## 例

| 読み | 変換結果 |
|---|---|
| しーしーぴーぴー | `#include "c_cpp.h"` |
| ぷらいおりてぃーきゅー | `PRIORITY_QUEUE(pq2);` |
| べくたー | `VECTOR(v);` |
| べくたーだぶる | `VECTOR_OF(double, weights);` |
| ひーぷついか | `pq.push(x);` |
| ひーぷはんぶん | `int x = pq.top(); pq.pop(); pq.push(x / 2);` |
| べくたーそーと | `sort(v.begin(), v.end());` |
| もじれつれんけつ | `s.append("text");` |
| にぶんたんさく | `binary_search(a, a + n, x)` |

全件の読みと内容は `entries-UTF8.tsv` を参照してください。
変換結果は見本です。変数名・型・値は自分のコードに合わせて直します。
`PRIORITY_QUEUE`・`VECTOR`・`STRING`等の宣言はmainの外へ置きます。
関数名・短い呼び出しはc_cpp.hのAPIに合わせてあります。

## 形式と制限

- 登録ファイルはUTF-16LE BOM付き、CRLF改行、タブ区切りです。
- 品詞は全件「短縮よみ」。1行に1件を登録します。
- Microsoft IMEの登録語は1件60文字以内のため、長いアルゴリズム本体ではなく、宣言や短い呼び出しを登録しています。
- 辞書登録だけではライブラリ本体がCのコードへ追加されるわけではありません。`#include "c_cpp.h"`と本体ファイルが必要です。
- `entries-UTF8.tsv` は確認用で、Microsoft IMEに取り込むファイルではありません。
- 辞書ファイルは形式・文字数・文字コードを検査済みです。実機へのインポートは未実施です。
- 同じ読み・語句を既に登録している場合は、重複が失敗件数として表示されることがあります。

## 参照

- [NEC：複数の単語をテキストから一括登録する方法](https://faq.nec-lavie.jp/fa/qa/web/knowledge20533.html)
- [dynabook：Windows 11の単語登録・60文字の制限](https://dynabook.com/assistpc/faq/pcdata3/018994.htm)

登録件数：154件。
