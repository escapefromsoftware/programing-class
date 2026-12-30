# 二分探索木による集合

本体: `set.h`、実行例: `example.c`。

mainの外で `SET(values);` と宣言します。

| メソッド | 意味 |
|---|---|
| insert(x) | 重複がなければ追加してtrue、既にあればfalse |
| erase(x) | 存在すれば削除してtrue、なければfalse |
| contains(x) / count(x) | 存在するか / 0または1 |
| find(x) | 一致ノードへのconstポインタ。なければNULL |
| begin() / end() | 最小値のノード / NULL |
| lower_bound(x) / upper_bound(x) | x以上 / xより大きい最小のノード。なければNULL |
| preorder(visitor) | 先行順で値をvisitor(int)へ渡す |
| inorder(visitor) | 中間順で値を渡す（昇順） |
| postorder(visitor) | 後行順で値を渡す |
| size() / empty() / clear() / destroy() | 要素数 / 空か / 全ノードを解放 / 同じく解放 |

```c
for (const CCppSetNode *it = values.begin(); it != values.end(); it = set_next(it))
    printf("%d\n", it->value);
```

平衡化しない二分探索木です。挿入・探索・削除はO(木の高さ)、最悪O(n)。
std::setと同じO(log n)の保証はありません。授業の木構造を確認するための実装です。
巡回・全ノード解放には再帰を使わないため、偏った木でも再帰スタックは増えません。
外からノードの値やリンクを書き換えません。削除したノードのポインタは無効になります。


このフォルダで次を実行します。

```powershell
gcc -std=c11 -Wall -Wextra example.c -o example.exe
.\example.exe
```

直接このヘッダーをincludeするか、libraryルートのc_cpp.hでまとめて読み込めます。
