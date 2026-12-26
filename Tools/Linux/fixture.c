// Test the same install engine against a temporary directory on Linux.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include "win.h"
#include "../src/install.h"
#include "../src/desktop.h"
static char names[32][600];static int ns,active,copyFail,runNo;static DWORD last;static Path resolved;static int startDuringCopy;
char *narrow(const W*p){char*x=names[(ns++)%32];int i=0;for(;p[i]&&i<598;i++)x[i]=p[i]=='\\'?'/':p[i]<128?(char)p[i]:'_';x[i]=0;return x;}
void wide(W*d,const char*s){while(*s)*d++=(unsigned char)*s++;*d=0;}
static char*loc(const W*p){char*s=narrow(p);assert(s[0]=='C'&&s[1]==':'&&s[2]=='/'&&!strstr(s,".."));return s+3;}
int CompareStringOrdinal(const W*a,int n,const W*b,int m,int eq){for(int i=0;;i++){int x=n==i?0:a[i],y=m==i?0:b[i];if(eq){x=tolower(x);y=tolower(y);}if(x!=y)return x<y?1:3;if(!x)return 2;}}
DWORD GetLastError(void){return last;}
DWORD GetFullPathNameW(const W*p,DWORD size,W*d,W**nil){pathcpy(d,p);return length(p);}
UINT GetDriveTypeW(const W*p){return 3;}
DWORD GetFileAttributesW(const W*p){struct stat st;if(lstat(loc(p),&st)){last=2;return ~0u;}return S_ISDIR(st.st_mode)?16:S_ISLNK(st.st_mode)?0x400:128;}
int GetFileAttributesExW(const W*p,int mode,void*out){struct stat st;WIN32_FILE_ATTRIBUTE_DATA*o=out;o->dwFileAttributes=GetFileAttributesW(p);if(stat(loc(p),&st))return 0;o->ftLastWriteTime.lo=st.st_mtim.tv_nsec;o->ftLastWriteTime.hi=st.st_mtim.tv_sec;o->nFileSizeLow=st.st_size;o->nFileSizeHigh=0;return 1;}
HANDLE CreateFileW(const W*p,DWORD f,DWORD share,void*sa,DWORD mode,DWORD attr,HANDLE t){if(!f)pathcpy(resolved,p);FILE*x=fopen(loc(p),"rb");return x?x:INVALID_HANDLE_VALUE;}
int CloseHandle(HANDLE h){if(h!=(void*)1)fclose(h);return 1;}
int ReadFile(HANDLE h,void*b,DWORD n,DWORD*got,void*o){*got=fread(b,1,n,h);return !ferror(h);}
DWORD SetFilePointer(HANDLE h,LONG off,LONG*b,DWORD how){return fseek(h,off,SEEK_SET)?~0u:(DWORD)off;}
int CopyFileW(const W*a,const W*b,int excl){
 if(startDuringCopy&&ends(b,L".tmp")){active=startDuringCopy;startDuringCopy=0;}
 if(copyFail)return 0;FILE*i=fopen(loc(a),"rb");if(!i)return 0;
 FILE*o=fopen(loc(b),"wbx");if(!o){fclose(i);return 0;}
 char temp[256];size_t n;while((n=fread(temp,1,256,i))>0)assert(fwrite(temp,1,n,o)==n);fclose(o);fclose(i);return 1;}
int MoveFileExW(const W*a,const W*b,DWORD flags){if(!(flags&1)&&fileExists(b))return 0;return !rename(loc(a),loc(b));}
int DeleteFileW(const W*p){return !unlink(loc(p));}
int CreateDirectoryW(const W*p,void*s){return !mkdir(loc(p),0700);}
typedef struct {char path[600];DIR*d;} FS;
int FindNextFileW(HANDLE h,WIN32_FIND_DATAW*fd){FS*s=h;struct dirent*e=readdir(s->d);if(!e){last=18;return 0;}wide(fd->cFileName,e->d_name);fd->dwFileAttributes=e->d_type==DT_DIR?16:128;return 1;}
HANDLE FindFirstFileW(const W*pat,WIN32_FIND_DATAW*fd){
 FS*s=calloc(1,sizeof(*s));char*p=loc(pat);strcpy(s->path,p);*strrchr(s->path,'/')=0;s->d=opendir(s->path);
 if(!s->d){free(s);last=3;return INVALID_HANDLE_VALUE;}FindNextFileW(s,fd);return s;
}
int FindClose(HANDLE h){FS*s=h;closedir(s->d);free(s);return 1;}
void GetLocalTime(SYSTEMTIME*s){memset(s,0,sizeof(*s));s->wYear=2026;s->wMilliseconds=++runNo;}
DWORD GetCurrentProcessId(void){return 1900;}
HANDLE CreateToolhelp32Snapshot(DWORD a,DWORD b){return (void*)1;}
int Process32FirstW(HANDLE h,PROCESSENTRY32W*p){p->th32ProcessID=654;pathcpy(p->szExeFile,active==6?L"aerender.exe":active?L"AfterFX.exe":L"explorer.exe");return 1;}
int Process32NextW(HANDLE h,PROCESSENTRY32W*p){last=18;return 0;}
HANDLE OpenProcess(DWORD a,int b,DWORD pid){
 assert(a==0x1000&&pid==654);
 if(active==4){last=5;return 0;}return (void*)1;
}
int QueryFullProcessImageNameW(HANDLE h,DWORD f,LPWSTR path,DWORD*cap){
 if(active==5)return 0;
 pathcpy(path,L"C:\\Adobe\\Adobe After Effects ");
 append(path,PATHN,active==1?L"2026":active==2?L"2025":L"2023");
 append(path,PATHN,active==6?L"\\Support Files\\aerender.exe":L"\\Support Files\\AfterFX.exe");
 *cap=length(path);return 1;
}
DWORD GetFinalPathNameByHandleW(HANDLE h,LPWSTR path,DWORD cap,DWORD flags){copystr(path,cap,resolved);return length(path);}
void plugin(const W*path,int which){
    FILE*out=fopen(loc(path),"wb");assert(out);unsigned char b[256]={0};b[0]='M';b[1]='Z';b[60]=64;b[64]='P';b[65]='E';b[68]=100;b[69]=0x86;b[87]=32;b[88]=11;b[89]=2;b[128]=which;
    if(!which)b[69]=0;fwrite(b,1,sizeof(b),out);fclose(out);
}
static W*src=L"C:\\File\\BalosHalo11.aex",*src2=L"C:\\File\\BalosText.aex";
void setup(void){
 char temp[]="/tmp/balos-test-XXXXXX";assert(mkdtemp(temp));assert(!chdir(temp));
 mkdir("Adobe",0700);mkdir("File",0700);mkdir("Other",0700);
 for(int i=0;i<3;i++){
   Path a,b,c;pathcpy(a,L"C:\\Adobe\\Adobe After Effects ");append(a,PATHN,i==0?L"2026":i==1?L"2025":L"2023");CreateDirectoryW(a,0);
   join(b,a,L"Support Files");CreateDirectoryW(b,0);join(c,b,L"Plug-ins");CreateDirectoryW(c,0);join(c,b,L"AfterFX.exe");plugin(c,2);Path render;join(render,b,L"aerender.exe");plugin(render,3);
   assert(addTarget(i==0?a:i==1?b:c,1)==i);
   assert(addTarget(b,1)==i);
 }
 plugin(src,1);plugin(src2,8);assert(nv==3&&addSource(src)==1&&addSource(src2)==1);
}
static void chooseAll(int state){for(int j=0;j<conflictCount;j++)ops[conflicts[j]].replace=state;reviewLog();}
static void changeSize(const W*p){FILE*x=fopen(loc(p),"ab");assert(x);fputc(1,x);fclose(x);}
int test(void){
 setup();assert(addSource(src)==0&&nf==2);
 plugin(L"C:\\Other\\BalosText.aex",2);assert(addSource(L"C:\\Other\\BalosText.aex")==-2);
 plugin(L"C:\\File\\Wrong.aex",0);assert(addSource(L"C:\\File\\Wrong.aex")==-1);
 assert(addTarget(L"C:\\File",1)<0);
 Path d0,d1,d2,old,childDir,childName;
 assert(buildDest(0,0,d0)&&buildDest(1,0,d1)&&buildDest(2,0,d2));
 assert(!underSupport(L"C:\\Folder 2026\\AfterFX.exe",L"C:\\Folder 202"));
 active=1;statusHome();
 assert(busy[0]==ACTIVE_AE&&!versions[0].checked&&numSelected()==2&&availableVersions()==2);
 assert(plan()&&toWrite==4&&!conflictCount);installPlan();
 assert(done==4&&!failed&&!fileExists(d0)&&compareFiles(src,d1)==1&&compareFiles(src,d2)==1);
 puts("PASS   AE 2026 remains active while two .aex files install to 2025 and 2023");
 assert(plan()&&conflictCount==4&&skipped==4&&!toWrite&&ops[0].equal);
 installPlan();assert(!done&&skipped==4&&!failed);
 plugin(src,6);assert(plan()&&conflictCount==4&&skipped==4&&!toWrite);
 assert(!ops[0].equal&&ops[1].equal);ops[0].replace=1;reviewLog();
 assert(toWrite==1&&modified==1&&skipped==3&&backupPath(1,0,old,0));
 installPlan();assert(done==1&&skipped==3&&!failed);
 assert(compareFiles(src,d1)==1&&compareFiles(src,d2)==0&&compareFiles(d2,old)==1);
 puts("PASS   identical + changed content, default skip, replace only 2025, verify exact backup");
 versions[0].checked=1;
 assert(plan()&&skipped==6&&ops[0].state==SKIP_ACTIVE&&conflictCount==4);
 active=4;assert(plan()&&skipped==6&&ops[0].state==SKIP_UNKNOWN&&!toWrite);
 active=5;assert(plan()&&!toWrite&&skipped==6);active=0;
 assert(plan()&&toWrite==2&&conflictCount==4);
 chooseAll(1);assert(toWrite==6);active=1;installPlan();
 assert(done==4&&!failed&&skipped==2&&!fileExists(d0)&&compareFiles(src,d2)==1);
 active=0;assert(plan()&&toWrite==2);installPlan();assert(done==2&&skipped==4&&!failed&&fileExists(d0));
 puts("PASS   busy and unknown states, launch after review, replace-all and skip-all");
 versions[0].checked=0;versions[1].checked=0;nf=1;plugin(src,28);
 assert(plan()&&conflictCount==1);chooseAll(1);copyFail=1;installPlan();copyFail=0;
 assert(failed==1&&!done&&compareFiles(d2,d1)==1);
 assert(plan());chooseAll(1);changeSize(src);installPlan();assert(failed==1&&!done&&compareFiles(d2,d1)==1);
 assert(plan());chooseAll(1);changeSize(d2);installPlan();assert(failed==1&&!done&&compareFiles(src,d2)==0);
 assert(plan());chooseAll(1);startDuringCopy=3;installPlan();assert(!failed&&!done&&skipped==1&&compareFiles(src,d2)==0);
 assert(active==3);active=0;
 puts("PASS   backup failure, changed source/destination and AE opens mid-copy");
 join(childDir,versions[2].path,L"Plug-ins\\Tools");assert(CreateDirectoryW(childDir,0));join(childName,childDir,L"BalosHalo11.aex");
 assert(MoveFileExW(d2,childName,0));assert(plan()&&conflictCount==1&&same(ops[0].dest,childName));
 chooseAll(1);installPlan();assert(done==1&&!failed&&!fileExists(d2)&&compareFiles(src,childName)==1);
 plugin(d2,12);assert(plan()&&!toWrite&&skipped==1&&ops[0].state==SKIP_MULTI);
 assert(DeleteFileW(d2));assert(DeleteFileW(childName));assert(plan()&&toWrite==1);plugin(d2,15);
 installPlan();assert(failed==1&&!done&&compareFiles(d2,src)==0);
 pathcpy(sources[0].path,d2);assert(plan()&&ops[0].state==SKIP_SELF&&!toWrite);
 puts("PASS   nested replace, ambiguous duplicates, new file after review and source=destination");
 nf=nv=0;W*command[]={L"Installer",L"--tinjau",src,src2,L"--tujuan",L"C:\\Adobe\\Adobe After Effects 2025\\Support Files",L"C:\\Adobe\\Adobe After Effects 2023\\Support Files"};
 active=1;assert(fromArgs(7,command)&&nf==2&&numSelected()==2);assert(plan()&&!toWrite&&skipped==4&&conflictCount==4);
 active=2;assert(plan()&&ops[0].state==SKIP_ACTIVE&&conflictCount==2);
 active=6;assert(plan()&&ops[2].state==SKIP_ACTIVE&&conflictCount==2);
 puts("PASS   admin recheck by full path, active AE and active aerender");
 return 0;
}
#ifndef DRAW_SAMPLE
int main(void){return test();}
#endif
