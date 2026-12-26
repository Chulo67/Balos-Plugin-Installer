#define DRAW_SAMPLE
#include "../cross/fixture.c"
#include "../src/window.h"
static int reply;
static W savedLang[16];
HFONT CreateFontW(int a,int b,int c,int d,int e,DWORD f,DWORD g,DWORD h,DWORD i,DWORD j,DWORD k,DWORD l,DWORD m,LPCWSTR face){return (HFONT)1;}
int DeleteObject(HGDIOBJ o){return 1;}
int MessageBoxW(HWND w,LPCWSTR text,LPCWSTR cap,UINT style){assert(style==0x124);return reply;}
int ShowWindow(HWND w,int m){return 1;}
int UpdateWindow(HWND w){return 1;}
int InvalidateRect(HWND w,const RECT*r,int b){return 1;}
HWND SetFocus(HWND w){return 0;}
int SetWindowTextW(HWND w,LPCWSTR p){return 1;}
LRESULT SendMessageW(HWND w,UINT m,WPARAM a,LPARAM b){return 1;}
int PostMessageW(HWND w,UINT m,WPARAM a,LPARAM b){assert(m==0x8001);showPage(3);return 1;}
int DestroyWindow(HWND w){return 1;}
HANDLE CreateThread(void*a,ULONG_PTR n,DWORD(*run)(void*),void*data,DWORD f,DWORD*id){run(data);return (void*)1;}
int IsUserAnAdmin(void){return 1;}
DWORD GetEnvironmentVariableW(LPCWSTR name,LPWSTR result,DWORD n){return 0;}
DWORD GetLogicalDrives(void){return 0;}
DWORD GetModuleFileNameW(HINSTANCE h,LPWSTR p,DWORD c){return 0;}
HINSTANCE ShellExecuteW(HWND w,LPCWSTR a,LPCWSTR b,LPCWSTR c,LPCWSTR d,int e){return 0;}
LONG RegGetValueW(HKEY h,LPCWSTR a,LPCWSTR b,DWORD c,DWORD*d,void*e,DWORD*f){
 if(!same(b,L"Language")||!savedLang[0])return 1;
 assert(c==2 && *f>=sizeof(savedLang));copystr(e,16,savedLang);return 0;}
LONG RegOpenKeyExW(HKEY h,LPCWSTR a,DWORD b,DWORD c,HKEY*d){return 1;}
LONG RegCloseKey(HKEY h){return 0;}
LONG RegEnumKeyExW(HKEY h,DWORD n,LPWSTR a,DWORD*b,DWORD*c,LPWSTR d,DWORD*e,FILETIME*f){return 259;}
LONG RegSetKeyValueW(HKEY h,LPCWSTR a,LPCWSTR b,DWORD c,const void*d,DWORD e){
 if(same(b,L"Language")){assert(c==1&&e<=sizeof(savedLang));copystr(savedLang,16,d);}return 0;}
int GetOpenFileNameW(OPENFILENAMEW*d){return 0;}
DWORD CommDlgExtendedError(void){return 0;}
int main(void){
 setup();
 uiLang=LANG_ZH;loadLanguage();assert(uiLang==LANG_EN);
 copystr(savedLang,16,L"unavailable");loadLanguage();assert(uiLang==LANG_EN);
 for(int j=0;j<LANG_COUNT;j++){
  for(int i=0;i<UI_KEY_COUNT;i++)assert(translations[i][j]&&translations[i][j][0]);
  act(LANG_TOGGLE);assert(langMenu);act(LANG_CHOICE+j);
  assert(!langMenu && uiLang==j && nf==2 && numSelected()==3 && same(savedLang,languageCodes[j]));
  uiLang=LANG_EN;loadLanguage();assert(uiLang==j);
  assert(same(TXT(filter)+length(TXT(filter))+1,L"*.aex"));
  act(REVIEW);assert(page==1&&toWrite==6);
  for(int k=0;k<length(TXT(sources));k++)assert(report[k]==TXT(sources)[k]);
  act(BACK);assert(!page);
 }
 puts("PASS   language menu, persisted settings, English fallback and localized review for all 4 languages");
 active=1;statusHome();act(VER);assert(!versions[0].checked);
 act(ALL);assert(!numSelected());act(ALL);assert(numSelected()==2&&!versions[0].checked);
 act(REVIEW);assert(page==1&&toWrite==4);act(INSTALL);assert(page==3&&done==4);act(RETURNHOME);assert(!page);
 active=0;statusHome();act(VER);act(REVIEW);assert(page==4&&conflictCount==4);
 act(TO_REVIEW);assert(page==1&&toWrite==2);act(INSTALL);assert(page==3&&done==2&&skipped==4);act(RETURNHOME);
 plugin(src,44);act(REVIEW);assert(page==4&&conflictCount==6);
 act(REP_ALL);act(TO_REVIEW);assert(page==1&&modified==6&&toWrite==6);
 act(BACK);assert(page==4);act(SKIP_ALL);act(NEXTC);assert(firstC==4);
 act(REP_ROW);act(SKIP_ROW);act(REP_ROW+1);act(PREVC);act(REP_ROW+2);
 act(TO_REVIEW);assert(modified==2&&skipped==4&&ops[2].replace&&ops[5].replace&&!ops[4].replace);
 act(INSTALL);assert(page==3&&done==2&&!failed&&skipped==4);act(RETURNHOME);
 act(REVIEW);act(TO_REVIEW);assert(page==1&&!toWrite&&skipped==6);act(RETURNHOME);assert(page==0);
 W*other=L"C:\\Other\\BalosText.aex";plugin(other,6);reply=7;inputPath(other);assert(same(sources[1].path,src2));
 reply=6;inputPath(other);assert(same(sources[1].path,other)&&nf==2);
 nf=nv=0;
 W*command[]={L"Installer",L"--tinjau",L"--lang",L"ja",src,L"--tujuan",L"C:\\Adobe\\Adobe After Effects 2025\\Support Files"};
 assert(fromArgs(7,command)&&nf==1&&nv==1&&uiLang==LANG_JA);command[3]=L"err";assert(!fromArgs(7,command));
 puts("PASS   elevated review keeps language even under another Windows account (simulated)");
 puts("PASS   actions: select all idle, lock active, review, skip, replace, back, pagination, finish, input queue conflict");
}
