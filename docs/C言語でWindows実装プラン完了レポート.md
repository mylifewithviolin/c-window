# C言語でWindows実装プラン 実施レポート

## 実装内容

- C 言語と Win32 API により、日本語タイトルを持つネイティブウィンドウを作成した。Windows Forms や .NET は使用していない。
- MSVC の環境を設定してデバッグ情報付きでビルドする `build.cmd` を作成した。
- VS Code にビルドタスク、`cppvsdbg` によるデバッグ構成、C 言語の IntelliSense 構成を追加した。ビルドタスク失敗時はデバッグ起動を中止する設定とした。
- ウィンドウの作成などが失敗した場合はエラーメッセージを表示する。

## 主なファイル

| ファイル | 内容 |
| --- | --- |
| [main.c](../src/main.c) | ウィンドウとメッセージ処理 |
| [build.cmd](../build.cmd) | MSVC x64 デバッグビルド |
| [tasks.json](../.vscode/tasks.json) | ビルドタスク |
| [launch.json](../.vscode/launch.json) | デバッグ起動構成 |
| [c_cpp_properties.json](../.vscode/c_cpp_properties.json) | IntelliSense 構成 |
| [settings.json](../.vscode/settings.json) | ビルドエラー時のデバッグ中止設定 |
| [.gitignore](../.gitignore) | ビルド出力の除外 |

## 確認結果

2026-12-12、Visual Studio Community 2022 17.14.46、MSVC 19.44.35230 x64、VS Code 1.150.0、C/C++ 拡張機能 1.35.6 の環境で確認した。

| 項目 | 結果 |
| --- | --- |
| `build.cmd` の実行 | 成功。`build\app.exe` と `build\app.pdb` を生成 |
| ウィンドウの表示・終了 | 起動してタイトル「C言語のウィンドウ」を確認。閉じる操作後、終了コード 0 で終了 |
| ビルド失敗の検出 | ソースのない別ディレクトリで実行し、コンパイルエラーと非ゼロ終了コードを確認 |
| VS Code 設定 | JSON の構文を確認。IntelliSense は VS Code 上で「準備完了」と表示 |
| VS Code ビルドタスク | 設定を作成済み。自動実行ツールではタスクを検出できず、VS Code からの実行は未確認 |
| F5・ブレークポイント | 設定を作成済み。VS Code の操作がユーザー操作との競合で中断され、実動作は未確認 |

## 使い方

1. VS Code でこのフォルダを開く。
2. `src\main.c` を開き、停止したい行の左側をクリックしてブレークポイントを設定する。
3. F5 キーを押し、必要に応じて「C: Debug Win32」を選択する。ビルド後にデバッグが開始される。
4. 停止後は F5 で実行を再開し、ウィンドウ右上の閉じるボタンで終了する。

初回は上記の F5 操作とブレークポイントでの停止を確認すること。ビルドのみの場合は Ctrl+Shift+B、またはターミナルで `build.cmd` を実行する。

## 環境変更時

`build.cmd` の `vcvars64.bat` と `c_cpp_properties.json` の `cl.exe` は、この環境で確認した Visual Studio のインストール先を指定している。Visual Studio の移動、再インストール、ツールセットの更新後は、必要に応じて両方のパスを更新する。
