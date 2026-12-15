# 42 School C++ Modules 00-09

C++98でC++の基礎からSTLまでを学ぶ42 Schoolの演習リポジトリです。実ディレクトリ数は全10 Module・38 Exerciseです。

## 最初の実行

ルートから実行します。C++98 対応の `c++` と `make` を使います。

```sh
make -C cpp00/ex00
./cpp00/ex00/megaphone "Hello, 42"
make -C cpp09/ex01
./cpp09/ex01/RPN "5 2 / 2 *"
```

最初の出力は `HELLO, 42` です。後者は逆ポーランド記法で 5 ÷ 2 × 2 を計算します。
途中の 2.5 を保持すると結果は 5 になります。

| 学びたいこと | 実装 | 確認するポイント |
|---|---|---|
| 値とアドレス | [CPP01/ex02](cpp01/ex02/main.cpp) | 変数・ポインタ・参照の表示で、アドレスと値がそれぞれ一致するか |
| ファイル入出力 | [CPP01/ex04](cpp01/ex04/main.cpp) | 置換後の文字列を再検索せず、改行や末尾のバイトを保てるか |
| 配列の所有権 | [CPP07/ex02](cpp07/ex02) | コピーした配列の要素を変えたときに元の配列が変わらないか |
| 比較ソート | [CPP09/ex02](cpp09/ex02) | vector と deque の整列結果と比較回数をどう検証するか |

## 全38課題を検証する

```sh
bash scripts/verify_all.sh
```

Bash、`timeout`、Python 3.9 以降が必要です。ローカルの一時コピーで次の順に検査し、
失敗した組があると終了コード 1 を返します。Valgrind 未導入時は該当検査をスキップします。

1. [CPP00〜04](scripts/verify_cpp00_04.sh) で22課題を再ビルドし、不要な再リンク、実行例、ファイルの入出力を確認します。
2. [CPP05〜09](scripts/verify_cpp05_09.sh) で16課題のビルド、ヘッダー単独のコンパイル、例外や境界値を確認します。
3. [CPP09 の追加検査](tests/cpp09/README.md) を `--quick` で実行し、換算、式の評価、ソートを独立した計算と比較します。

## Exercise構成

| Module | Exercise数 | 主題 |
|---|---:|---|
| CPP00 | 3 | namespaces, classes, member functions |
| CPP01 | 7 | memory allocation, references, file I/O |
| CPP02 | 4 | OCF, operator overloading, fixed point |
| CPP03 | 4 | inheritance |
| CPP04 | 4 | subtype polymorphism, abstract classes |
| CPP05 | 4 | exceptions, forms, factory |
| CPP06 | 3 | C++ casts |
| CPP07 | 3 | function/class templates |
| CPP08 | 3 | templated containers, iterators, algorithms |
| CPP09 | 3 | STL applications, Ford–Johnson |
| 合計 | 38 | |

## 個別Exerciseのビルド

各`exXX`ディレクトリで実行します。

```bash
make
make re
make fclean
```

すべてのMakefileは次の必須フラグを使用します。

```text
c++ -Wall -Wextra -Werror -std=c++98
```

実行ファイル名は各 Makefile の `NAME` を確認してください。課題ごとに `make test` の有無が異なります。

## CI

`.github/workflows/build.yml` が push（`main`）と Pull Request で次を実行します。

- 全 38 Exercise を `g++` と `clang++` でビルド（各 Makefile の必須フラグを使用）
- `python3 scripts/verify_cpp09.py --quick` と、ASan/UBSan 付きの `--sanitize --quick`
- `scripts/verify_cpp00_04.sh`（`g++`/`clang++`）：CPP00〜04 のビルド、subject 例との出力比較、全 22 実行ファイルの Valgrind
- `scripts/verify_cpp05_09.sh`：CPP05〜09 の一括検証（下記、Valgrind 込み）

## CPP05-09の一括検証

macOSまたは、g++/make/Valgrindが導入済みのLinuxでは次を実行します。

```bash
./scripts/verify_cpp05_09.sh
```

スクリプトは通常ビルド、再リンク判定、26ヘッダーのstandalone compile、subject例(実行例ブロックの完全一致照合を含む)、境界値、公開API制約、禁止パターン静的検査、`-pedantic-errors`、PmergeMe 3000件・500 property casesを実行します。Valgrindがあれば16 binaryとArrayの例外経路も検証し、終了時に生成物を`fclean`します。

DockerがあるホストではUbuntu 24.04コンテナで完全再現できます(リポジトリはread-onlyマウントで汚しません)。

```bash
docker run --rm -v /path/to/cpp:/src:ro ubuntu:24.04 bash -c \
  'apt-get update && apt-get install -y g++ make valgrind && \
   cp -a /src /work && cd /work && ./scripts/verify_cpp05_09.sh'
```

2026-07-21の実測ではこの手順(g++/make/valgrind導入済みイメージ)で実行しました。2026-07-20はUTMのUbuntu 24.04 guest内`/tmp`で同スクリプトを実行しています。

## 共通制約

- C++11以降の機能は禁止
- `*printf()`、`*alloc()`、`free()`は禁止
- `using namespace`と`friend`は禁止（subjectが明示的に許可する場合を除く）
- STLコンテナ/アルゴリズムはCPP07まで禁止、CPP08/09で使用
- Module 02以降はsubjectが除外した型を除きOrthodox Canonical Formを実装
- ヘッダーガードとstandalone includeを維持
- `new`を使う実装は例外経路を含めてリークさせない

## 過去の監査記録

- [CPP09 の修正レポート](docs/cpp09-repair.md) は2026年10月の換算・演算・比較回数の確認を扱います。
- [CPP05〜09 の評価レポート](COMPREHENSIVE_EVALUATION.md) と [口頭試問のメモ](REVIEW_NOTES.md) は2026年9月時点の資料です。

下表は当時の CPP05〜09 の記録です。

| 環境 | 結果 |
|---|---|
| macOS 26.6.2 arm64 / Apple clang 21（2026-09-02 fresh） | 176 PASS / 0 FAIL / Valgrindのみ1 SKIP |
| macOS ASan + UBSan（2026-09-02 fresh） | 16/16 binary PASS |
| current EvalHub `input.csv`（2026-09-02 fresh） | header+21 dataをexit 0で処理、exact/closest-lowerを手計算照合 |
| Docker Ubuntu 24.04 aarch64 / g++ 13.3.0 / Valgrind 3.22.0（2026-08-24履歴） | 193 PASS / 0 FAIL / 0 SKIP（Valgrind 17/17） |
