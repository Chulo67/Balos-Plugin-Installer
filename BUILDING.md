# Building Balos Plugin Installer

[Bahasa Indonesia](BUILDING.id.md) · [Main page](README.md)

Balos is a Windows x64 desktop application written in C11 and Win32. After Effects and the Adobe SDK are not required for compiling the installer.

## Windows

1. In Visual Studio Installer, select **Desktop development with C++**, the x64 MSVC tools and Windows SDK.
2. Extract the source archive or clone the project. Close any running copy of the installer from the same output folder.
3. Run **Source\Build.cmd**, or open **BalosPluginInstaller.sln** in Visual Studio and build **Release | x64**. To use VS Code, open the folder containing the solution and press **Ctrl+Shift+B**.
4. Start **Source\build\BalosPluginInstaller.exe**. Visual Studio Debug builds go into **Source\build\Debug**.

## Translation workflow

- **Source/languages.h** contains the display names, language codes and all four columns of text. In each row the order is English, Indonesian, Japanese, Simplified Chinese. Save in UTF-8. Preserve the spaces used in counters and the escape sequences in the file dialog filters.
- **Source/window.h** draws the globe menu and updates the fonts. **Source/desktop.h** saves the language in the current user's Windows registry under `Software\Balos\Plugin Installer` in the `Language` value. The elevated review also receives the language code.
- **Source/activity.h** checks running processes. **Source/install.h** plans and verifies installation. **Source/Balos.c** is the entry point. The resource file **Source/Balos.rc** embeds the icon and manifest.
- After a change, save the source and build again. Switch languages on the home screen and confirm the file list stays selected. Reopen the app to check persistence. Review file conflicts without clicking Install if you only want to test the interface.

## Optional Linux simulation

On Linux x86-64 with Bash, GCC, ASan and UBSan, run `bash Tools/Linux/check.sh`. Tests use temporary files and mock Windows APIs. The optional `--build` argument also cross-compiles a Win64 executable and produces simulated UI previews. This step requires Python 3, libLLVM-19.so, Inkscape, file and GNU ld with i386pep support. Output goes to Tools/Linux/out. Use Tools/Linux/res.py for the cross-build resource metadata.

Test the installer separately on a real Windows installation before relying on it for production work.
