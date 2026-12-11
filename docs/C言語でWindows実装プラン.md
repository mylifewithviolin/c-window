# C言語による Windows GUI 実装プラン

## 目的と方式

このフォルダを VS Code で開き、C言語で作成した Windows のウィンドウをビルドし、ブレークポイントを使ってデバッグできるようにする。

Windows Forms は .NET の GUI フレームワークであり、通常のネイティブ C 言語だけでは直接使用できない。そのため本プランでは、Windows Forms そのものではなく、Windows 標準の **Win32 API によるネイティブウィンドウ**を使用する。C++、C++/CLI、C#、.NET ランタイムは使用しない。Windows Forms 自体が必須の場合は、別途言語・方式の変更が必要となる。

## 確認済みの環境

2026-12-12 にこの環境で確認した内容:

| 項目 | 確認結果 |
| --- | --- |
| OS | Windows |
| Visual Studio | Community 2022 17.14.46 |
| C/C++ コンパイラ | MSVC 19.44.35230、x64 |
| 開発環境設定 | `C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat` |
| Windows SDK | インクルードディレクトリに 10.0.22621.0、10.0.26100.0 を確認 |
| VS Code | 1.150.0、x64 |
| C/C++ 拡張機能 | `ms-vscode.cpptools` 1.35.6 |

`cl.exe` は通常の PATH 上にはないため、ビルド時に `vcvars64.bat` を呼び出す。同バッチによって設定された環境変数は別プロセスに引き継がれないので、バッチの呼び出しとコンパイルを同一の `cmd.exe` プロセス内で行う。

## 作成予定の構成

```text
.
├─ .vscode
│  ├─ c_cpp_properties.json  IntelliSense 設定
│  ├─ launch.json            デバッグ起動設定
│  └─ tasks.json             ビルドタスク
├─ src
│  └─ main.c                 ウィンドウとメッセージ処理
├─ build.cmd                 MSVC の環境設定とデバッグビルド
├─ build                     ビルド時に作成する出力先
└─ docs
   └─ C言語でWindows実装プラン.md
```

`build` 内の生成物はソースとして管理せず、Git を利用する場合は除外する。

## 実装手順

### 1. C言語の GUI アプリケーション

- `src\main.c` を C 言語で作成し、`windows.h` と Win32 API を使用する。Unicode 版 API を使用し、ウィンドウタイトルは日本語も扱えるようワイド文字列にする。
- `wWinMain` でウィンドウクラスの登録、ウィンドウの作成・表示、メッセージループを実装する。ウィンドウプロシージャは未処理のメッセージを `DefWindowProcW` に渡す。
- `WM_DESTROY` で `PostQuitMessage` を呼び、閉じる操作で終了する。クラス登録やウィンドウ作成の失敗は `MessageBoxW` 等で通知し、異常終了する。`GetMessageW` の `-1` もエラーとして扱う。
- 最初の成果物はタイトル付きの空のウィンドウとする。ボタン等のコントロールは必要になった時点で追加する。

### 2. ビルド

- `build.cmd` で作業ディレクトリをスクリプトのあるフォルダに合わせ、`build` を作成する。
- 確認済みの `vcvars64.bat` を `call` で実行してから、同じコマンドプロセスで `cl.exe` を実行する。バッチやコンパイルの失敗時は非ゼロの終了コードを返す。Visual Studio の移動・変更時はバッチのパスを更新する。
- C としてコンパイルし、デバッグ情報と GUI サブシステムを指定する。想定するコンパイラ呼び出しは次のとおり。

```cmd
cl /nologo /TC /W4 /utf-8 /Od /Zi /DUNICODE /D_UNICODE src\main.c /Fo:build\main.obj /Fd:build\compiler.pdb /Fe:build\app.exe /link /DEBUG /INCREMENTAL:NO /SUBSYSTEM:WINDOWS /PDB:build\app.pdb user32.lib
```

- `.vscode\tasks.json` に `build.cmd` を実行するビルドタスクを定義し、作業ディレクトリを `${workspaceFolder}`、問題マッチャーを `$msCompile` に設定する。

### 3. VS Code でのデバッグ

- `.vscode\launch.json` に C/C++ 拡張機能の `cppvsdbg` 起動構成を定義する。`program` は `${workspaceFolder}\\build\\app.exe`、`cwd` は `${workspaceFolder}`、`preLaunchTask` は上記ビルドタスクのラベルに合わせる。JSON 内のパス区切りは、この例のようにバックスラッシュを重ねてエスケープする。
- `.vscode\c_cpp_properties.json` に C 言語モード、x64、および MSVC の実際の `cl.exe` のパスを設定する。Windows SDK のヘッダーを解決できることを確認し、必要なら開発者環境で VS Code を起動する。
- VS Code でこのフォルダを開き、`main.c` にブレークポイントを置いて F5 を押す。ビルド後にウィンドウが表示され、ブレークポイントで停止することを確認する。

## 完了条件

1. VS Code のビルドタスクがエラーなく完了し、`build\app.exe` とデバッグ用 PDB が生成される。
2. F5 でウィンドウが起動し、`wWinMain` またはウィンドウプロシージャのブレークポイントで停止できる。
3. 実行を再開するとウィンドウを表示でき、閉じる操作でプロセスが終了する。
4. ビルド失敗時はデバッグ起動を成功扱いにせず、エラーを VS Code で確認できる。

## 補足

実施結果は [完了レポート](C言語でWindows実装プラン完了レポート.md) を参照する。
