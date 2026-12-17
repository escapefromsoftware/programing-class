# 確認した授業資料と対応

2026年度「プログラミングおよび演習4」のKu-LMS上の事前学習資料、第1〜6回を確認しています。
授業スライドやひな形そのものは、このライブラリには同梱していません。
以下は授業の概念に対応する学習用のAPIで、各課題の指定ひな形をそのまま置き換えるものではありません。

| 回・資料の主題 | 確認した内容 | 対応する機能 |
|---|---|---|
| 第1回 文字列（全27ページ） | 終端文字、長さ、コピー、比較、連結、大文字変換 | STRING、size/length、assign、compare、append、to_upper |
| 第1回 授業内課題 | 特定文字の置換、大文字小文字を区別しない比較、回文判定 | at/set、equals_ignore_case、is_palindrome |
| 第2回 動的メモリ管理（全27ページ） | malloc/free、int・double・文字列の動的確保 | VECTOR、VECTOR_OF、STRING、destroy |
| 第2回 授業内課題 | 動的な2次元配列、構造体の配列 | MATRIX、VECTOR_OF(構造体の型, 名前) |
| 第3回 線形探索と二分探索（全37ページ） | 一致位置の検索、個数を数える、昇順配列の二分探索 | find、count、binary_search、lower_bound、upper_bound |
| 第4回 ソートアルゴリズム（全53ページ） | バブル・選択・挿入・バケット・マージ・クイックソート | bubble_sort、selection_sort、insertion_sort、bucket_sort、stable_sort、qsortを使うsort |
| 第5回 線形リスト（全50ページ） | 前後や途中の挿入・削除、検索、要素数、双方向リスト | LIST、push_front/back、insert、erase、find、size |
| 第5回のデータ構造の整理 | 配列・スタック・キューを既習事項として整理 | VECTOR、STACK、QUEUE |
| 第6回 木構造・二分木（全64ページ） | 二分探索木への挿入・探索、先行/中間/後行順、ヒープ | SET、preorder/inorder/postorder、PRIORITY_QUEUE、PRIORITY_QUEUE_MIN |

補助としてreverse・fill・copy・unique・min/max・accumulate・iota・gcd/lcmもまとめています。
連想配列は第5回資料で「プロ4では扱わない」とされているため、map/unordered_map等はこの版では追加していません。
ボゴソートやスリープソートなど、資料で参考紹介されている特殊なソートはC++風APIの対象外です。

注意：授業のbinary_searchは添字を返す仕様ですが、C++風のbinary_searchはboolを返します。
添字が必要なら `binary_search_int(a, n, x)`、または `lower_bound(a, a + n, x) - a` を使います。
