# 双方向リスト

本体: `list.h`、実行例: `example.c`。

mainの外で `LIST(lst);` と宣言します。

| メソッド | 意味 |
|---|---|
| push_front/back(x) / pop_front/back() | 前後への追加 / 前後の削除 |
| front() / back() | 前後の値 |
| begin() / end() | 先頭ノード / NULL |
| find(x) | 最初に一致するノード。なければNULL |
| insert(position, x) | 指定ノードの直前へ挿入し、新ノードを返す。NULLなら末尾 |
| erase(position) | 指定ノードを削除し、次のノードを返す |
| remove(x) | 一致する値を全て削除し、削除数を返す |
| reverse() | リストの順序を逆転 |
| size() / empty() / clear() / destroy() | 要素数 / 空か / 全ノードを解放 / 同じく解放 |

```c
for (CCppListNode *it = lst.begin(); it != lst.end(); it = it->next)
    printf("%d\n", it->value);
```

ノードにはvalue・next・prevがあります。C++のイテレータの代わりにノードへのポインタを使います。
insert/eraseにはそのリスト内の有効なノードだけを渡します。
削除したノードのポインタは再利用しません。next/prevを自分で書き換えません。
位置が分かっている挿入・削除と前後の操作はO(1)、find/remove/clearはO(n)。


このフォルダで次を実行します。

```powershell
gcc -std=c11 -Wall -Wextra example.c -o example.exe
.\example.exe
```

直接このヘッダーをincludeするか、libraryルートのc_cpp.hでまとめて読み込めます。
