/* Balos Plugin Installer, Windows x64. Semua teks dan jalur memakai Unicode. */
#if defined(_MSC_VER)
#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <shlobj.h>
#include <dwmapi.h>
#else
#include "abi_x64.h"
#endif
#include "install.h"
#include "desktop.h"
#include "window.h"
#if defined(_MSC_VER)
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE prev,LPWSTR cmdLine,int show){
    (void)inst;(void)prev;(void)cmdLine;(void)show;return startUI();
}
#else
void entry(void){ExitProcess((UINT)startUI());}
#endif
