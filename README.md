**[下载 BlackScreen.exe（Windows x64）](https://github.com/ruhui12621-hub/BlackScreen/releases/latest/download/BlackScreen.exe)**

# BlackScreen

启动后，鼠标所在的显示器会全屏显示纯黑色，并隐藏鼠标指针和任务栏。

- 按 Esc、普通按键或点击鼠标即可最小化。移动鼠标不会收起窗口。
- 用 Alt + Tab 切换到其他应用时自动最小化。点击任务栏图标可以恢复黑屏。
- 同一 Windows 登录会话只运行一个实例。再次启动会尝试唤回已有窗口。
- 按 Alt + F4 退出程序。

程序使用原生 Win32 消息循环，空闲时等待系统消息，无定时器或持续刷新。

在 Visual Studio 的 x64 Native Tools Command Prompt 中运行 `build.cmd` 即可编译，生成的 `BlackScreen.exe` 位于项目根目录。

## 自动发布

推送 C 源文件、头文件、`build.cmd` 或发布工作流的修改到 `main` 后，GitHub Actions 会编译 Windows x64 版本，并将 EXE 和 SHA256 校验值发布到 [Releases](https://github.com/ruhui12621-hub/BlackScreen/releases)。也可以在 [Actions](https://github.com/ruhui12621-hub/BlackScreen/actions/workflows/release.yml) 中选择 `main` 手动运行。
