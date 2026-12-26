[English](README.md) · [Bahasa Indonesia](README.id.md) · [日本語](README.ja.md) · **简体中文**

# Balos Plugin Installer

**Windows x64 · v1.2**   ·   [从源码构建（英文）](BUILDING.md)   ·   [离线指南](START.zh-CN.html)

一次为多个版本的 Adobe After Effects 安装独立的 `.aex` 插件。你可以在 AE 2026 中继续工作，同时为已关闭的 AE 2025 和 2023 安装插件。

![切换语言](Guide/home-zh-CN.png)

## 切换语言

点击主窗口上方的 **地球图标** 即可选择语言。默认显示英语。切换后界面立即更新，已选文件和目标版本保持不变。语言偏好会保存在当前 Windows 账户中。系统对话框使用 Windows 的显示语言。

## 安装插件

1. 从 Releases 下载并解压 **BalosPluginInstaller-1.2-Windows-x64.zip**，以普通权限运行 **BalosPluginInstaller.exe**。
2. 拖入来自可信来源的 Windows x64 版 .aex 文件。需要附加文件或激活的插件，请使用开发商提供的安装程序。
3. 选择目标版本。如果列表中没有所需的版本，请点击 **添加 AE** 并选择 `Support Files\AfterFX.exe`。正在运行或渲染的版本会被跳过。
4. 点击 **预览安装**。如果 Windows 请求管理员权限，请核对应用名称，并检查新打开的预览窗口。
5. 遇到同名文件时，选择 **替换** 或 **跳过**。确认目标路径后点击 **安装**。完成后，启动目标 AE 版本并在“效果和预设”面板中查看。

## 同名文件

默认选项 **跳过** 会保留原文件。选择 **替换** 时，程序会先备份原文件并验证副本，然后再替换。程序只比较文件内容，无法判断哪个文件更新。

![同名文件](Guide/compare-zh-CN.png)

## 恢复备份

关闭目标 AE 版本。根据报告中的路径，打开 `Support Files\Balos Plugin Backups` 下带有日期的文件夹。将 .aex.bak 文件复制到 Plug-ins 文件夹以外的位置，删除副本末尾的 .bak，然后将其作为 .aex 文件重新安装。

## 测试状态

此 Windows 版本通过交叉编译生成，尚未进行数字签名。测试使用了模拟进程和示例文件，配图为界面模拟图。尚未在 Windows 环境中使用真实的 After Effects 进行测试。
