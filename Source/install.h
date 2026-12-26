/* Balos Plugin Installer | operasi berkas, tanpa menjalankan plug-in. */
#define MAXF 32
#define MAXV 16
#define PATHN 260
#define MAXOP (MAXF*MAXV)
#define N(a) ((int)(sizeof(a)/sizeof((a)[0])))
typedef wchar_t W;
typedef W Path[PATHN];
typedef unsigned char Byte;
typedef struct {Path path;int checked;} Target;
typedef struct {Path path;} Source;
typedef struct {int file,version,state,replace,equal;Path dest;WIN32_FILE_ATTRIBUTE_DATA src,old;} Operation;
static Target versions[MAXV];static Source sources[MAXF];
static int nv,nf,opCount,toWrite,modified,skipped,failed,done;
static Operation ops[MAXOP];
static W report[600000],runID[60];
static int logPos;
static Byte readA[65536],readB[65536];
static int length(const W*s){int n=0;while(s&&s[n])++n;return n;}
static int same(const W*a,const W*b){return CompareStringOrdinal(a,-1,b,-1,1)==2;}
static int ends(const W*s,const W*suffix){int i=length(s)-length(suffix);return i>=0&&same(s+i,suffix);}
static int append(W*d,int cap,const W*s){
    int a=length(d),b=length(s);if(a+b>=cap)return 0;
    for(int i=0;i<=b;++i)d[a+i]=s[i];return 1;
}
static int copystr(W*d,int cap,const W*s){d[0]=0;return append(d,cap,s);}
static int pathcpy(W*d,const W*s){return copystr(d,PATHN,s);}
static int join(W*d,const W*base,const W*part){
    return pathcpy(d,base)&&append(d,PATHN,L"\\")&&append(d,PATHN,part);
}
static const W* leaf(const W*p){const W*r=p;for(;*p;p++)if(*p==L'\\'||*p==L'/')r=p+1;return r;}
static int parent(W*p){int i=length(p);while(i&&p[i-1]!=L'\\')--i;if(i<4)return 0;p[i-1]=0;return 1;}
static void num(W*buf,DWORD value,int min){
    W rev[16];int n=0;
    do{rev[n++]=(W)('0'+value%10);value/=10;}while(value||n<min);
    while(n)*buf++=rev[--n];*buf=0;
}
static void logS(const W*s){while(*s&&logPos<N(report)-2)report[logPos++]=*s++;report[logPos]=0;}
static void logN(DWORD d){W b[16];num(b,d,1);logS(b);}
static void ln(const W*s){logS(s);logS(L"\r\n");}
static void resetLog(void){logPos=0;report[0]=0;}
static int plainDir(const W*p){
    DWORD a=GetFileAttributesW(p);
    return a!=0xffffffffu&&(a&16)&&!(a&0x400);
}
static int fileInfo(const W*p,WIN32_FILE_ATTRIBUTE_DATA*o){
    if(!GetFileAttributesExW(p,0,o))return 0;
    return !(o->dwFileAttributes&(16|0x400|64));
}
static int fileExists(const W*p){WIN32_FILE_ATTRIBUTE_DATA d;return fileInfo(p,&d);}
static int sameStamp(const WIN32_FILE_ATTRIBUTE_DATA*a,const WIN32_FILE_ATTRIBUTE_DATA*b){
    const Byte*x=(const Byte*)&a->ftLastWriteTime,*y=(const Byte*)&b->ftLastWriteTime;
    for(int i=0;i<8;i++)if(x[i]!=y[i])return 0;
    return a->nFileSizeLow==b->nFileSizeLow&&a->nFileSizeHigh==b->nFileSizeHigh;
}
static int validPath(const W*p){
    if(!p||length(p)<4||length(p)>=PATHN||p[1]!=':'||p[2]!='\\')return 0;
    W root[4]={p[0],':','\\',0};
    UINT drive=GetDriveTypeW(root);if(drive!=2&&drive!=3)return 0;
    for(int i=2;p[i];++i)if(p[i]=='"'||p[i]==':'||p[i]=='*'||p[i]=='?'||p[i]=='/'||p[i]<32||
       (p[i]>=0x202a&&p[i]<=0x202e)||(p[i]>=0x2066&&p[i]<=0x2069))return 0;
    Path full;DWORD n=GetFullPathNameW(p,PATHN,full,0);
    return n>0&&n<PATHN&&same(p,full);
}
static int noLinks(const W*directory){
    Path p;if(!pathcpy(p,directory))return 0;
    do{if(!plainDir(p))return 0;}while(parent(p));return 1;
}
static int validAE(const W*support){
    Path p;
    return validPath(support)&&same(leaf(support),L"Support Files")&&noLinks(support)
        &&join(p,support,L"AfterFX.exe")&&fileExists(p)&&join(p,support,L"Plug-ins")&&plainDir(p);
}
static HANDLE openRead(const W*p){return CreateFileW(p,0x80000000u,1,0,3,0x80,0);}
static DWORD le32(const Byte*b){return (DWORD)b[0]|((DWORD)b[1]<<8)|((DWORD)b[2]<<16)|((DWORD)b[3]<<24);}
static int validPlugin(const W*path){
    const W*name=leaf(path);
    if(!validPath(path)||!ends(name,L".aex")||length(name)<5||!fileExists(path))return 0;
    HANDLE h=openRead(path);if(h==INVALID_HANDLE_VALUE)return 0;
    Byte b[64];DWORD got=0;int ok=0;
    if(ReadFile(h,b,64,&got,0)&&got==64&&b[0]=='M'&&b[1]=='Z'){
        DWORD offset=le32(b+60);
        if(offset>=64&&offset<=0x1000000&&SetFilePointer(h,(LONG)offset,0,0)==offset&&
          ReadFile(h,b,64,&got,0)&&got==64){
            ok=le32(b)==0x4550&&b[4]==0x64&&b[5]==0x86&&(b[23]&0x20)&&b[24]==11&&b[25]==2;
        }
    }
    CloseHandle(h);return ok;
}
static int compareFiles(const W*a,const W*b){
    HANDLE x=openRead(a);if(x==INVALID_HANDLE_VALUE)return -1;
    HANDLE y=openRead(b);if(y==INVALID_HANDLE_VALUE){CloseHandle(x);return -1;}
    int result=1;
    for(;;){
        DWORD nx=0,ny=0;
        if(!ReadFile(x,readA,sizeof(readA),&nx,0)||!ReadFile(y,readB,sizeof(readB),&ny,0)){result=-1;break;}
        if(nx!=ny){result=0;break;}if(!nx)break;
        for(DWORD i=0;i<nx;i++)if(readA[i]!=readB[i]){result=0;break;}
        if(!result)break;
    }
    CloseHandle(y);CloseHandle(x);return result;
}
static int addSource(const W*p){
    if(!validPlugin(p))return -1;
    for(int i=0;i<nf;i++)if(same(leaf(sources[i].path),leaf(p)))return same(sources[i].path,p)?0:-2;
    if(nf>=MAXF)return -3;
    pathcpy(sources[nf++].path,p);return 1;
}
static int addTarget(const W*p,int checked){
    Path dir;if(!pathcpy(dir,p))return -1;
    int n=length(dir);while(n>3&&(dir[n-1]=='\\'||dir[n-1]=='/'))dir[--n]=0;
    if(same(leaf(dir),L"AfterFX.exe")||same(leaf(dir),L"Plug-ins")){if(!parent(dir))return -1;}
    if(!same(leaf(dir),L"Support Files")&&!append(dir,PATHN,L"\\Support Files"))return -1;
    if(!validAE(dir))return -1;
    for(int i=0;i<nv;i++)if(same(dir,versions[i].path)){
        if(checked)versions[i].checked=1;return i;
    }
    if(nv==MAXV)return -1;
    versions[nv].checked=checked;pathcpy(versions[nv].path,dir);return nv++;
}
static int numSelected(void){int n=0;for(int i=0;i<nv;i++)if(versions[i].checked)n++;return n;}
static int buildDest(int v,int f,W*dest){
    Path dir;return join(dir,versions[v].path,L"Plug-ins")&&join(dest,dir,leaf(sources[f].path));
}
static void makeID(void){
    SYSTEMTIME st;GetLocalTime(&st);
    DWORD parts[]={st.wYear,st.wMonth,st.wDay,st.wHour,st.wMinute,st.wSecond,st.wMilliseconds,GetCurrentProcessId()};
    runID[0]=0;
    for(int i=0;i<N(parts);i++){
        W b[16];num(b,parts[i],i==0?4:i==6?3:2);
        if(i==3||i==6||i==7)append(runID,N(runID),L"-");
        append(runID,N(runID),b);
    }
}
static int backupPath(int v,int f,W*dest,int create){
    Path root,folder;
    if(!join(root,versions[v].path,L"Balos Plugin Backups")||!join(folder,root,runID)||
       !join(dest,folder,leaf(sources[f].path))||!append(dest,PATHN,L".bak"))return 0;
    if(create){
        if(!plainDir(root)&&!CreateDirectoryW(root,0))return 0;
        if(!plainDir(root))return 0;
        if(!plainDir(folder)&&!CreateDirectoryW(folder,0))return 0;
        if(!plainDir(folder))return 0;
    }
    return 1;
}
/* Scan subfolder yang nyata. Jangan mengikuti junction. */
static Path walkPath[18];static WIN32_FIND_DATAW walkInfo[18];static Path nested[MAXF];static int occurrences[MAXF];
static int searchChild(const W*dir,int depth){
    if(depth>=N(walkPath))return 0;
    W*buf=walkPath[depth];WIN32_FIND_DATAW*fd=&walkInfo[depth];
    if(!join(buf,dir,L"*"))return 0;
    HANDLE h=FindFirstFileW(buf,fd);
    if(h==INVALID_HANDLE_VALUE)return GetLastError()==2;
    int ok=1;
    do{
        if(same(fd->cFileName,L".")||same(fd->cFileName,L".."))continue;
        if(fd->dwFileAttributes&16){
            if(fd->dwFileAttributes&0x400)continue;
            if(!join(buf,dir,fd->cFileName)||!searchChild(buf,depth+1)){ok=0;break;}
        }else if(depth&&ends(fd->cFileName,L".aex")){
            for(int f=0;f<nf;f++)if(same(fd->cFileName,leaf(sources[f].path))){
                ++occurrences[f];if(!join(nested[f],dir,fd->cFileName))ok=0;
            }
        }
    }while(FindNextFileW(h,fd));
    if(ok&&GetLastError()!=18)ok=0;
    FindClose(h);return ok;
}
#include "activity.h"
enum {NEW_FILE=1,CONFLICT,SKIP_ACTIVE,SKIP_UNKNOWN,SKIP_SCAN,SKIP_INVALID,SKIP_SELF,SKIP_MULTI};
static int conflicts[MAXOP],conflictCount,firstC;
static int willWrite(const Operation*o){
    return o->state==NEW_FILE||(o->state==CONFLICT&&o->replace);
}
static void describe(const Operation*o){
    switch(o->state){
        case NEW_FILE: logS(L"  [Baru] ");break;
        case CONFLICT: logS(o->replace?L"  [Replace + cadangan] ":L"  [Skip] ");break;
        case SKIP_ACTIVE: logS(L"  [Dilewati · AE atau render aktif] ");break;
        case SKIP_UNKNOWN: logS(L"  [Dilewati · proses AE belum terverifikasi] ");break;
        case SKIP_SCAN: logS(L"  [Dilewati · folder tidak terbaca lengkap] ");break;
        case SKIP_SELF: logS(L"  [Dilewati · sumber juga tujuan] ");break;
        case SKIP_MULTI: logS(L"  [Dilewati · beberapa lokasi bernama sama, periksa manual] ");break;
        default: logS(L"  [Dilewati · periksa izin, file atau panjang jalur] ");break;
    }
    ln(o->dest[0]?o->dest:leaf(sources[o->file].path));
}
static void reviewLog(void){
    resetLog();toWrite=modified=skipped=0;
    ln(L"SUMBER");for(int f=0;f<nf;++f)ln(sources[f].path);
    int last=-1;
    for(int j=0;j<opCount;++j){
        Operation*o=ops+j;
        if(last!=o->version){last=o->version;ln(L"");ln(versions[last].path);}
        if(willWrite(o)){++toWrite;if(o->state==CONFLICT)++modified;}else ++skipped;
        describe(o);
    }
    if(modified){ln(L"");ln(L"Cadangan di setiap Support Files yang diperbarui");logS(L"Balos Plugin Backups\\");ln(runID);}
}
static int safeDest(const Operation*o){
    Path dir,p;
    return join(dir,versions[o->version].path,L"Plug-ins")&&validPath(o->dest)&&underSupport(o->dest,dir)
        &&same(leaf(o->dest),leaf(sources[o->file].path))&&pathcpy(p,o->dest)&&parent(p)&&noLinks(p);
}
static int scanFolder(const W*dir){
    for(int f=0;f<nf;f++){nested[f][0]=0;occurrences[f]=0;}
    return searchChild(dir,0);
}
/* Tinjau tanpa mengubah file, termasuk bila isinya identik. */
static int plan(void){
    int activity[MAXV];
    firstC=conflictCount=opCount=toWrite=modified=skipped=failed=done=0;resetLog();makeID();
    for(int f=0;f<nf;f++)if(!validPlugin(sources[f].path))return 0;
    scanActivity(activity);
    for(int v=0;v<nv;v++)if(versions[v].checked){
        Path dir;const W*base=versions[v].path;
        if(!validAE(base)||!join(dir,base,L"Plug-ins"))return 0;
        int ok=activity[v]==IDLE_AE&&scanFolder(dir);
        for(int f=0;f<nf;f++){
            const W*src=sources[f].path;Path bak;
            Operation*o=ops+opCount++;
            o->file=f;o->version=v;o->replace=o->equal=0;o->dest[0]=0;o->state=SKIP_INVALID;
            if(!fileInfo(src,&o->src))return 0;
            if(!buildDest(v,f,o->dest)){o->dest[0]=0;continue;}
            if(!ok){o->state=activity[v]==ACTIVE_AE?SKIP_ACTIVE:activity[v]==UNKNOWN_AE?SKIP_UNKNOWN:SKIP_SCAN;continue;}
            DWORD attrs=GetFileAttributesW(o->dest);
            int root=attrs!=0xffffffffu;
            if(!root&&GetLastError()!=2)continue;
            if(root+occurrences[f]>1){o->state=SKIP_MULTI;continue;}
            if(occurrences[f])pathcpy(o->dest,nested[f]);
            if(!safeDest(o))continue;
            if(!root&&!occurrences[f]){o->state=NEW_FILE;continue;}
            if(same(src,o->dest)){o->state=SKIP_SELF;continue;}
            if(!fileInfo(o->dest,&o->old)||!backupPath(v,f,bak,0))continue;
            int eq=compareFiles(src,o->dest);
            if(eq<0)continue;
            o->equal=eq;o->state=CONFLICT;
            conflicts[conflictCount++]=opCount-1;
        }
    }
    reviewLog();return 1;
}
static int skipBusy(int v){
    int status=targetStatus(v);
    if(status==IDLE_AE)return 0;
    ++skipped;
    ln(status==ACTIVE_AE?L"  Dilewati karena AE atau render tujuan mulai berjalan.":L"  Dilewati karena lokasi proses AE belum terverifikasi.");
    return 1;
}

static int stillCurrent(const W*p,const WIN32_FILE_ATTRIBUTE_DATA*stamp){
    WIN32_FILE_ATTRIBUTE_DATA now;return fileInfo(p,&now)&&sameStamp(&now,stamp);
}
static void errorLine(const W*msg,DWORD code){
    failed++;logS(L"  GAGAL   ");logS(msg);if(code){logS(L" (Windows ");logN(code);logS(L")");}ln(L"");
}
static void installOne(Operation*o){
    const int f=o->file,v=o->version,update=o->state==CONFLICT;
    const W*src=sources[f].path;
    Path bak,tmp,dir;const W*dest=o->dest;
    ln(dest);
    if(skipBusy(v))return;
    if(!validAE(versions[v].path)||!safeDest(o)||!validPlugin(src)||!stillCurrent(src,&o->src)){
        errorLine(L"Berkas atau folder berubah sejak ditinjau. Tinjau ulang.",0);return;}
    if(update){
        if(!stillCurrent(dest,&o->old)){errorLine(L"Versi lama berubah. Tinjau ulang.",0);return;}
        if(!backupPath(v,f,bak,1)||!CopyFileW(dest,bak,1)){errorLine(L"Cadangan gagal. Berkas lama tetap ada.",GetLastError());return;}
        if(compareFiles(dest,bak)!=1){errorLine(L"Cadangan gagal diverifikasi.",0);return;}
        logS(L"  Cadangan   ");ln(bak);
    }
    if(!join(dir,versions[v].path,L"Plug-ins")||!join(tmp,dir,L"~Balos-")||!append(tmp,PATHN,runID)||!append(tmp,PATHN,L".tmp")){
        errorLine(L"Jalur sementara terlalu panjang.",0);return;}
    if(!CopyFileW(src,tmp,1)){errorLine(L"Penyalinan gagal.",GetLastError());return;}
    if(compareFiles(src,tmp)!=1||!stillCurrent(src,&o->src)||!validAE(versions[v].path)||!safeDest(o)||
       (update&&(!stillCurrent(dest,&o->old)||compareFiles(dest,bak)!=1))){
        DeleteFileW(tmp);errorLine(L"Verifikasi gagal atau berkas berubah.",0);return;}
    if(skipBusy(v)){DeleteFileW(tmp);return;}
    if(!MoveFileExW(tmp,dest,8|(update?1:0))){
        DWORD reason=GetLastError();DeleteFileW(tmp);errorLine(L"Periksa izin dan file yang sedang dipakai di tujuan.",reason);return;}
    if(compareFiles(src,dest)!=1){errorLine(L"Berkas sudah dipindah, tetapi verifikasi akhir gagal. Periksa tujuan.",0);return;}
    done++;ln(update?L"  OK   Diperbarui dan diverifikasi.":L"  OK   Terpasang dan diverifikasi.");
}
static void installPlan(void){
    resetLog();done=failed=0;
    skipped=0;int last=-1,ok=0;
    for(int i=0;i<opCount;i++){
        Operation*o=ops+i;
        if(!willWrite(o)){describe(o);++skipped;continue;}
        int v=o->version,f=o->file;
        if(last!=v){
            Path dir;last=v;
            ok=validAE(versions[v].path)&&join(dir,versions[v].path,L"Plug-ins")&&scanFolder(dir);
        }
        Path root;
        if(!ok||!buildDest(v,f,root)||
           (same(root,o->dest)?occurrences[f]!=0:(occurrences[f]!=1||!same(nested[f],o->dest)||GetFileAttributesW(root)!=0xffffffffu||GetLastError()!=2))){
            ln(o->dest);errorLine(L"Isi folder berubah atau tidak terbaca. Tinjau ulang.",0);continue;
        }
        installOne(o);
    }
    ln(L"");logS(L"Berhasil ");logN(done);logS(L"    Dilewati ");logN(skipped);logS(L"    Gagal ");logN(failed);ln(L"");
}
