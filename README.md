**English** · [Bahasa Indonesia](README.id.md) · [日本語](README.ja.md) · [简体中文](README.zh-CN.md)

# Balos Plugin Installer

**Windows x64 · Adobe After Effects · v1.2**

[Download Latest Release](https://github.com/Chulo67/Balos-Plugin-Installer/releases/latest) · [Build from Source](BUILDING.md) · [Offline Guide](START.html)

**Balos Plugin Installer** is a lightweight, portable Windows utility for installing standalone `.aex` plug-ins into multiple versions of Adobe After Effects at once. For example, you can keep working in AE 2026 while installing plug-ins into closed copies of AE 2025 and AE 2023—Balos automatically detects running or rendering After Effects processes and safely skips them.

![Balos Plugin Installer main window showing AE 2026 running/skipped and AE 2025 & 2023 selected](Guide/home-en.png)

## Features

- **Batch Multi-Version Install:** Drag and drop one or more `.aex` files and install them across multiple After Effects versions in one pass.
- **Active Process Protection:** Automatically detects running or rendering After Effects instances and skips them so your active session is never interrupted.
- **Auto-Detection & Manual Add:** Automatically finds installed After Effects versions, with an **+ Add AE** button to manually point to custom `Support Files\AfterFX.exe` locations.
- **Safe Conflict Handling & Verified Backups:** Compares file contents when a matching filename already exists, lets you choose **Skip** or **Replace** per version, and creates a verified backup before replacing any file.
- **Multi-Language UI:** Instant in-app language switching between **English**, **Bahasa Indonesia**, **日本語**, and **简体中文**.
- **Portable & Dependency-Free:** Single native Win32 `.exe` written in C11—no runtime or installer setup required.

## Quick Start (How to Use)

1. **Download:** Go to [Releases](https://github.com/Chulo67/Balos-Plugin-Installer/releases/latest) and download **`BalosPluginInstaller-1.2-Windows-x64.zip`**.
2. **Extract & Run:** Extract the ZIP archive anywhere and run **`BalosPluginInstaller.exe`** normally.
3. **Add Plug-ins:** Drag and drop trusted Windows x64 `.aex` files onto the window (or click to browse).
4. **Select AE Versions:** Check the closed After Effects versions you want to install into. If a version is not listed, click **+ Add AE** and locate its `Support Files\AfterFX.exe`. Running or rendering versions are automatically skipped.
5. **Review & Install:** Click **Review installation**. If Windows prompts for administrator permission, verify the app and confirm in the review window.
6. **Verify in After Effects:** Choose **Replace** or **Skip** for any matching filenames, double-check the destination paths, and click **Install**. Open After Effects and look for your plug-in under **Effects & Presets**.

## Handling Matching Filenames

When a plug-in with the same filename already exists in a target version, Balos compares the file contents (`Identical` vs `Different`) and lets you decide per version:

- **Skip** *(selected by default)* — Keeps the existing installed file untouched.
- **Replace** — Backs up the existing file, verifies the backup copy, and then replaces it.

> **Note:** Content comparison only shows whether the files differ—it does not determine which version is newer.

![Matching filenames dialog with Replace and Skip options per After Effects version](Guide/compare-en.png)

## Changing the Language

Click the **globe** dropdown at the top of the main window to switch languages (**English** is the default). The interface updates immediately without clearing your selected files or AE targets, and your choice is saved for your Windows account. System file dialogs follow your Windows display language.

## Restoring a Backup

If you ever need to roll back a replaced plug-in:

1. Close the target version of After Effects.
2. Open the dated folder inside `Support Files\Balos Plugin Backups` (the exact path is shown in your installation report).
3. Copy the `.aex.bak` file outside the `Plug-ins` folder and remove the `.bak` extension from the copy.
4. Reinstall that `.aex` file using Balos Plugin Installer.

## Scope & Requirements

- **OS:** Windows x64
- **Plug-in type:** Standalone Windows x64 `.aex` files from trusted sources. For plug-ins that require activation, extra DLLs, or companion assets, use the vendor's official installer.
- **Install path:** Installs into each selected version's `Support Files\Plug-ins` folder. The shared `MediaCore` folder is never modified.

## Building from Source

Balos is written in C11 using the Win32 API—neither After Effects nor the Adobe SDK is required to compile it.

- Open **`BalosPluginInstaller.sln`** in Visual Studio (build `Release | x64`), or
- Run **`Source\Build.cmd`** from a Developer Command Prompt, or
- Open the repository in VS Code and press `Ctrl+Shift+B`.

See **[BUILDING.md](BUILDING.md)** ([Bahasa Indonesia](BUILDING.id.md)) for full setup instructions, translation workflow, and Linux cross-build/simulation tests.

## Build Status

The prebuilt Windows binary in Releases is currently unsigned and cross-compiled. Automated tests use simulated After Effects processes and sample files, and the screenshots above show simulated UI previews. Additional real-world testing on Windows with Adobe After Effects is still in progress.
