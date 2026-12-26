/* Versi 1.1. Tentukan pemilik proses dari jalur instalasi yang sebenarnya.
   Hanya meminta PROCESS_QUERY_LIMITED_INFORMATION. Tidak ada perintah menutup AE. */
enum { IDLE_AE=0, ACTIVE_AE=1, UNKNOWN_AE=2 };
static int busy[MAXV];
static int availableVersions(void){int n=0;for(int i=0;i<nv;i++)if(busy[i]!=ACTIVE_AE)++n;return n;}
static int finalName(const W*path,W*result,DWORD cap){
    HANDLE h=CreateFileW(path,0,7,0,3,0x02000000u,0);
    if(h==INVALID_HANDLE_VALUE)return 0;
    DWORD n=GetFinalPathNameByHandleW(h,result,cap,0);
    CloseHandle(h);return n>0&&n<cap;
}
static int underSupport(const W*full,const W*base){
    int n=length(base);
    return n>0&&length(full)>n&&full[n]=='\\'&&CompareStringOrdinal(full,n,base,n,1)==2;
}
static int scanActivity(int result[MAXV]){
    static W realSupport[MAXV][560],image[32768],realImage[32768];
    int unknown=0;
    for(int i=0;i<nv;i++){result[i]=IDLE_AE;realSupport[i][0]=0;}
    HANDLE snap=CreateToolhelp32Snapshot(2,0);
    if(snap==INVALID_HANDLE_VALUE)unknown=1;
    else{
        PROCESSENTRY32W p;p.dwSize=sizeof(p);
        if(!Process32FirstW(snap,&p))unknown=1;
        else{
            do{
                if(!same(p.szExeFile,L"AfterFX.exe")&&!same(p.szExeFile,L"AfterFX.com")&&
                   !same(p.szExeFile,L"aerender.exe")&&!same(p.szExeFile,L"aerendercore.exe"))continue;
                HANDLE h=OpenProcess(0x1000u,0,p.th32ProcessID);
                if(!h){if(GetLastError()!=87)unknown=1;continue;}
                DWORD len=N(image);
                int ok=QueryFullProcessImageNameW(h,0,image,&len);
                CloseHandle(h);
                if(!ok||!len||len>=N(image)){unknown=1;continue;}
                image[len]=0;
                int canonical=finalName(image,realImage,N(realImage));
                for(int i=0;i<nv;i++){
                    if(result[i]==ACTIVE_AE)continue;
                    if(underSupport(image,versions[i].path)){result[i]=ACTIVE_AE;continue;}
                    if(!canonical||(!realSupport[i][0]&&!finalName(versions[i].path,realSupport[i],N(realSupport[i])))){
                        result[i]=UNKNOWN_AE;continue;
                    }
                    if(underSupport(realImage,realSupport[i]))result[i]=ACTIVE_AE;
                }
            }while(Process32NextW(snap,&p));
            if(GetLastError()!=18)unknown=1;
        }
        CloseHandle(snap);
    }
    if(unknown)for(int i=0;i<nv;i++)if(result[i]==IDLE_AE)result[i]=UNKNOWN_AE;
    return !unknown;
}
static void statusHome(void){
    scanActivity(busy);
    for(int v=0;v<nv;++v)if(busy[v]==ACTIVE_AE)versions[v].checked=0;
}
static int targetStatus(int v){
    int flags[MAXV];scanActivity(flags);return flags[v];
}
