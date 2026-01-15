radix_sort(t_stack *a, t_stack *b)
座標圧縮済みなので、index は 0..n-1。
ここからは LSD（下位ビットから）の基数ソートを stack 操作で再現します。

アイデア

bit k を見ながら、

その bit が 0 の要素は pb して stack b へ

1 の要素は ra で a の末尾へ回す

1周したら、stack b の要素を全部 pa で a に戻す

これを k = 0..max_bit まで繰り返せば、index が昇順に並ぶ


sort_three(t_stack *a),sort_five(t_stack *a, t_stack *b)

'''
小さいケース（3 / 5 要素）

sort_three

上から3つの並びに応じて、sa, ra, rra を組み合わせたハードコーディング。

sort_five

index が最小・次に小さい要素を pb で B に逃がしつつ回す。

残り 3 個を sort_three で整列。

pa で2個戻して整列完了。
'''

構造体
typedef struct s_node {
    int             value;   // 元の値
    int             index;   // 座標圧縮後の値(0..n-1)
    struct s_node   *prev;
    struct s_node   *next;
} t_node;

typedef struct s_stack {
    t_node *top;
    t_node *bottom;
    int     size;
} t_stack;


1. プロジェクト全体の概要
あなたの実装は：

引数を読み込む（main.c / parse_and_fill）
    ▼
値が正しいかチェック（check_is_digits, ft_atol, val_error, has_duplicate）
    ▼
スタック a を連結リストで構築（push_back, new_node）
    ▼
値を座標圧縮して index に変換（compress_indices）
    ▼
要素数に応じて
2〜3個: sa, sort_three
4〜5個: sort_five
6〜10個: sort_small
それ以上: radix_sort
実際の操作は sa, pb, ra など → 内部ユーティリティ関数（swap_top, push_node, rotate_stack, rev_rotate_stack）でリスト操作
    ▼
終了時にスタックを解放（clear_stack）


2. データ構造 (push_swap.h)
スタックを両端キュー風の双方向リストで表現しています。
ほとんどの操作は top と bottom を動かすだけで実現できます。

3. 基本スタック操作（push_swap の命令）
・swap 系 (stack_ops1.c)
sa: スタック a の先頭 2 要素を入れ替える
内部で swap_top(a) を呼び、成功したら "sa\n" を出力
sb, ss も同様：

sb(b) → swap_top(b) + "sb\n"
ss(a,b) → swap_top(a) + swap_top(b) + "ss\n"

・push 系 (stack_ops2.c)
pa: スタック b の先頭要素を a の先頭へ移動（push）
実際のノード移動は push_node(from, to) がやる
pa(a, b) → b から a へ
pb(a, b) は逆（a から b へ）。

・rotate 系 (stack_ops3.c)
ra: a の先頭要素を末尾へ送る（上を下に回す）
1 2 3 4 → 2 3 4 1
rotate_stack(a) が実処理をし、成功したら "ra\n" を出力
rb(b) / rr(a,b) も同様：

rb は b に対して
rr は a と b の両方に回転をかけてから "rr\n" 出力
3.4 reverse rotate 系 (stack_ops4.c)
rra: 末尾要素を先頭へ持ってくる（下を上に回す）
1 2 3 4 → 4 1 2 3
実処理は rev_rotate_stack(a) 内
rrb, rrr も同様に b と両方に対する reverse rotate。

4. 内部スタック操作ユーティリティ (utils_ops.c)
4.1 swap_top
スタックの top とその次のノードを入れ替える。
サイズが 2 のときは bottom のポインタも更新。

4.2 push_node
ノード自体を再利用して移動する（malloc/free はしない）。
pa, pb から呼ばれている。

4.3 rotate_stack
スタック上の要素を 1 つ上にシフトし、元 top を bottom に移動。

4.4 rev_rotate_stack
rotate の逆操作。

5. ノードとスタック管理 (push_back.c, utils.c)
5.1 ノード生成と末尾追加 (push_back.c)
引数読み込み時に a に対してのみ使う。
5.2 スタック初期化・解放・ユーティリティ (utils.c)
init_stack は main で最初に使う。
clear_stack は終了時、エラー時の解放に使う。
以降の val_error で使用。
radix_sort で何ビット分ソートすればいいか決めるために使用。

6. 座標圧縮 (compress.c)
目的：値が INT_MIN〜INT_MAX とバラけていても、
0〜(N-1) の連番 index に変換すれば、ビット演算で扱いやすくなり、radix sort が使える。

6.1 配列コピー
6.2 配列ソート
6.3 二分探索
6.4 圧縮本体
これにより、元の value は保持しつつ index に 0..N-1 が入る。
以降のソートは index を基準に行う（is_sorted, radix_sort など）。

7. ソート戦略（小さいケースと大きいケース）
7.1 小規模用ヘルパー (utils_small_sort.c)
スタック a の上位 3 要素の index を簡単に取るヘルパー。
target と同じ index を持つ要素を
なるべく少ない回転回数で top に持ってきて
pb で b に退避する

7.2 3 要素ソート (sort_three in small_sort.c)
index を使うので、単純な大小比較で全パターンをカバーしている。

7.3 5 要素ソート (sort_five)
最初に最小 2 つを b に退避し、残り 3 つを sort_three で整えてから戻す定番パターン。

7.4 10 要素まで (sort_small)
0,1,2,... の順に小さい要素から b に飛ばし、最後に a に戻す。
10 要素までなら回転回数も許容範囲、という設計。

8. 大規模用：ビットごとの radix sort (radix_sort.c)
bit 番目のビットが 0 の要素を b に飛ばし、それ以外を ra で後ろに送る。
1 パスごとに「そのビットでの安定ソート」をしているイメージ。
index に対して LSD ラジックスオート（下位ビットから順に並べ替え）。
is_sorted で早期終了も入っている。

9. 判定・パース系
9.1 is_sorted.c
ここも value ではなく index を使う。
9.2 文字列 → long 変換 (parse_args.c / ft_atol)
正常に変換できなければ (long)INT_MAX + 1L を返し、あとで val_error で NG にする。
9.3 文字列が数値として妥当か (utils2.c)
9.4 値の範囲＆重複チェック (val_error)
0 → エラー、1 → OK。
9.5 main.c での全体の流れ

10. まとめ
スタック操作命令（sa, pb, ra, …）
→ 内部のリスト操作ユーティリティ（swap_top, push_node, rotate_stack, rev_rotate_stack）を呼び出し、操作名を write で出力するだけの薄いラッパ。






ソートロジック

小規模（≦10）は「最小値を b に飛ばす」戦略＋3要素の場合分け。
大規模は座標圧縮＋ビットごと radix sort で安定ソート。
パースとバリデーション

ft_split で空白区切り対応
文字列チェック → ft_atol → 範囲チェック＆重複チェック
どれか一つでも NG なら "Error\n" を出して即終了。
もし、

各操作のリスト操作の図解（ポインタの変化）
radix_sort の具体的なトレース（例: 5 3 2 1 4 のときのスタックの動き）
テスター push_swap_tester の使い方
など、どこかを詳しく見たい部分があれば、そこだけ深掘りして説明します。

ソートアルゴリズム
要素数 2〜3：sa / sort_three
3要素の並びのパターンを場合分けして
sa（先頭 2 つの入れ替え）
ra（先頭を末尾へ）
rra（末尾を先頭へ）
を 1〜2 回組み合わせるだけで、必ず昇順にできます。
3要素は組合せが 6 通りしかないので、
「今の順番がこのパターンならこの操作」という形でハードコードしている、というイメージ。


要素数 4〜5：sort_five
index=0（最小）と index=1（2 番目に小さい）を
push_min_to_b(a, b, target) で B に避難させる
A に 3 個残るので、それを sort_three(a) でソート
pa×2 で B から A に戻す
必要なら sa で微調整


要素数 6〜10：sort_small
戦略：
target = 0, 1, 2, ... と順番に
push_min_to_b でその index を B へ飛ばす
A のサイズが 3 になるまで続ける
残り 3 つを sort_three(a) でソート
B に溜めておいた小さい順の要素を pa で戻す
push_min_to_b は常に「今の target index」を最小回数で top に持ってきて pb しているので、
B には 小さい順（0,1,2,...）で積み上がる 形になります。

6〜10 個くらいなら、この「小さい順に抜き出す」方式でも手数（命令数）がそこまで増えない、という判断。


要素数 11 以上：radix_sort（基数ソート）
get_max_index(a) で最大 index を求める（最大は n-1）
calc_bit_len で、その最大値を 2 進数で書くのに必要なビット数 max_bits を出す
例：最大 index=13(=1101b) → max_bits = 4
bit=0 から bit=max_bits-1 まで、各ビットごとに radix_pass を行う
この一周でやっていること：

A の要素を 1 回ずつ見ていく（size 回）
対象のビット bit をチェックして
0 なら pb（A→B）
1 なら ra（A の末尾へ）
結果として
A: ビットが 1 の要素（もとの順番を保っている）
B: ビットが 0 の要素（もとの順番を保っている）
最後に pa で B をすべて A に戻す
→ 「ビット 0 の要素が前、1 の要素が後ろ」の順に並ぶ
これを bit=0,1,2,… と繰り返すと：

bit=0 で「下位 1 ビット」で安定ソート
bit=1 で「下位 2 ビット」で安定ソート
…
bit=k まで終わると、「下位 (k+1) ビット」まで見たときに正しく昇順に並ぶ
つまり、LSD（Least Significant Digit）方式の radix sort を、
「桁」→「ビット」、「配列操作」→「スタック命令」で置き換えたものになっています。

なぜ index が必要か
元の value が INT_MIN〜INT_MAX の範囲にバラバラにあると
値の範囲が広すぎてビット長も大きくなるし
重複もある
そこで compress_indices によって
重複なし
0〜(n-1) の狭い範囲の整数 に変換しておくことで、
ビット長 max_bits ≒ log2(n) に抑えられる
radix sort のパス回数も少なくできる