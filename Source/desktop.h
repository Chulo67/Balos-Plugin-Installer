/* Lokasi AE dan pemilihan file. */
static HWND win,viewer;
static HINSTANCE instance;
static int page=0,child=0,firstF=0,firstV=0;
static W title[]=L"Balos Plugin Installer";
static W prefs[]=L"Software\\Balos\\Plugin Installer";
static W errList[4096];
static int rejected=0;
static void alert(const W*s){MessageBoxW(win,s,title,0x30);}
/* Language is per Windows user. An elevated review inherits the selected language. */
static int languageIndex(const W*tag){
    for(int i=0;i<LANG_COUNT;i++)if(same(tag,languageCodes[i]))return i;
    return -1;
}
static void loadLanguage(void){
    W value[16]={0};DWORD bytes=sizeof(value);
    uiLang=LANG_EN;
    if(!RegGetValueW(HKEY_CURRENT_USER,prefs,L"Language",2,0,value,&bytes)){
        value[N(value)-1]=0;
        int i=languageIndex(value);if(i>=0)uiLang=i;
    }
}
static int saveLanguage(void){
    const W*tag=languageCodes[uiLang];
    return RegSetKeyValueW(HKEY_CURRENT_USER,prefs,L"Language",1,tag,(DWORD)((length(tag)+1)*sizeof(W)))==0;
}

static void refresh(void){InvalidateRect(win,0,0);}
static void enumerateAdobe(const W*dir){
    Path pat,name;WIN32_FIND_DATAW fd;
    if(!join(pat,dir,L"Adobe After Effects*"))return;
    HANDLE h=FindFirstFileW(pat,&fd);if(h==INVALID_HANDLE_VALUE)return;
    do{if((fd.dwFileAttributes&16)&&join(name,dir,fd.cFileName))addTarget(name,0);}while(FindNextFileW(h,&fd));
    FindClose(h);
}
static int regString(HKEY h,const W*sub,const W*key,W*out){
    DWORD size=PATHN*sizeof(W);
    return RegGetValueW(h,sub,key,6,0,out,&size)==0&&out[0];
}
static void regScan(const W*key,int uninstall){
    HKEY h;Path sub,p;
    if(RegOpenKeyExW(HKEY_LOCAL_MACHINE,key,0,0x20119,&h))return;
    for(DWORD i=0;i<4096;i++){
        DWORD len=PATHN;LONG r=RegEnumKeyExW(h,i,sub,&len,0,0,0,0);
        if(r==259)break;if(r)continue;
        if(uninstall){
            if(regString(h,sub,L"DisplayName",p)&&length(p)>=19&&CompareStringOrdinal(p,19,L"Adobe After Effects",19,1)==2&&
                regString(h,sub,L"InstallLocation",p))addTarget(p,0);
        }else{
            if(regString(h,sub,L"PluginInstallPath",p))addTarget(p,0);
            if(regString(h,sub,L"InstallPath",p))addTarget(p,0);
        }
    }
    RegCloseKey(h);
}
static void scan(void){
    Path p,q;static Target previous[MAXV];
    int old=nv;for(int i=0;i<old;i++)previous[i]=versions[i];
    nv=0;firstV=0;
    regScan(L"SOFTWARE\\Adobe\\After Effects",0);
    regScan(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall",1);
    DWORD n=GetEnvironmentVariableW(L"ProgramFiles",p,PATHN);if(n>0&&n<PATHN&&join(q,p,L"Adobe"))enumerateAdobe(q);
    DWORD drives=GetLogicalDrives();
    for(int i=0;i<26;++i)if(drives&(1u<<i)){
        W root[4]={(W)('A'+i),':','\\',0};
        if(GetDriveTypeW(root)==3){
            pathcpy(p,root);append(p,PATHN,L"Program Files\\Adobe");enumerateAdobe(p);
            pathcpy(p,root);append(p,PATHN,L"Adobe");enumerateAdobe(p);
        }
    }
    for(int i=0;i<MAXV;i++){
        W k[16];num(k,i,1);
        if(regString(HKEY_CURRENT_USER,prefs,k,p))addTarget(p,0);
    }
    for(int i=0;i<nv;i++)for(int j=0;j<old;j++)if(same(versions[i].path,previous[j].path))versions[i].checked=previous[j].checked;
    for(int i=0;i<nv;i++)for(int j=i+1;j<nv;j++)if(CompareStringOrdinal(versions[i].path,-1,versions[j].path,-1,1)==1){
        Target tmp=versions[i];versions[i]=versions[j];versions[j]=tmp;
    }
    statusHome();
}
static void remember(const W*p){
    Path old;W k[16];
    for(int i=0;i<MAXV;i++){
        num(k,i,1);
        if(regString(HKEY_CURRENT_USER,prefs,k,old)&&validAE(old)){if(same(old,p))return;continue;}
        RegSetKeyValueW(HKEY_CURRENT_USER,prefs,k,1,p,(DWORD)((length(p)+1)*sizeof(W)));return;
    }
}
static void reject(const W*f,const W*why){
    if(rejected++<6){append(errList,N(errList),leaf(f));append(errList,N(errList),L"  —  ");append(errList,N(errList),why);append(errList,N(errList),L"\r\n");}
}
static void inputPath(const W*f){
    if(same(leaf(f),L"AfterFX.exe")){
        int t=addTarget(f,1);
        if(t<0)reject(f,TXT(check_ae));
        else {remember(versions[t].path);firstV=(t/5)*5;}
    }else{
        int n=addSource(f);
        if(n==-1)reject(f,TXT(invalid_aex));
        if(n==-2){
            for(int i=0;i<nf;++i)if(same(leaf(f),leaf(sources[i].path))){
                W msg[800]={0};
                append(msg,N(msg),TXT(duplicate));
                append(msg,N(msg),sources[i].path);append(msg,N(msg),TXT(source_new));append(msg,N(msg),f);
                append(msg,N(msg),TXT(replace_source));
                if(MessageBoxW(win,msg,title,0x124)==6){pathcpy(sources[i].path,f);firstF=(i/4)*4;}
                break;
            }
        }
        if(n==-3)reject(f,TXT(file_limit));
        if(n==1)firstF=((nf-1)/4)*4;
    }
}
static void afterInput(void){
    if(page!=0)return;
    statusHome();
    if(rejected){
        if(rejected>6)append(errList,N(errList),TXT(more_skipped));
        alert(errList);
    }
    rejected=0;errList[0]=0;refresh();
}
static void acceptDrop(HDROP drop){
    if(page==0){
        UINT n=DragQueryFileW(drop,0xffffffff,0,0);
        for(UINT i=0;i<n;++i){
            Path p;if(DragQueryFileW(drop,i,0,0)>=PATHN){reject(TXT(file),TXT(path_long));continue;}
            if(DragQueryFileW(drop,i,p,PATHN))inputPath(p);
        }
    }
    DragFinish(drop);afterInput();
}
static W picked[32768];
static void choose(int ae){
    OPENFILENAMEW dlg={0};picked[0]=0;
    dlg.lStructSize=sizeof(dlg);dlg.hwndOwner=win;dlg.lpstrFile=picked;dlg.nMaxFile=N(picked);
    dlg.lpstrFilter=ae?L"After Effects (AfterFX.exe)\0AfterFX.exe\0":TXT(filter);
    dlg.lpstrTitle=ae?TXT(choose_ae):TXT(choose_plugins);
    dlg.Flags=0x80000|0x1000|0x800|8|4|(ae?0:0x200);
    if(!GetOpenFileNameW(&dlg)){if(CommDlgExtendedError())alert(TXT(picker_error));return;}
    W*next=picked+length(picked)+1;
    if(ae||dlg.nFileOffset<length(picked))inputPath(picked);
    else for(;next<picked+N(picked)&&*next;next+=length(next)+1){
        Path p;if(join(p,picked,next))inputPath(p);else reject(next,TXT(path_long));
    }
    afterInput();
}
static int canWriteDir(int v){
    Path p;if(!join(p,versions[v].path,L"Plug-ins"))return 0;
    HANDLE h=CreateFileW(p,2,7,0,3,0x02000000,0);
    if(h==INVALID_HANDLE_VALUE)return 0;CloseHandle(h);return 1;
}
static W cmd[30000];
static int quoted(const W*p){
    return validPath(p)&&append(cmd,N(cmd),L" \"")&&append(cmd,N(cmd),p)&&append(cmd,N(cmd),L"\"");
}
static int elevate(void){
    Path exe;DWORD n=GetModuleFileNameW(0,exe,PATHN);
    if(!n||n>=PATHN)return 0;
    copystr(cmd,N(cmd),L"--tinjau --lang ");
    if(!append(cmd,N(cmd),languageCodes[uiLang]))return 0;
    for(int i=0;i<nf;i++)if(!quoted(sources[i].path))return 0;
    if(!append(cmd,N(cmd),L" --tujuan"))return 0;
    for(int i=0;i<nv;i++)if(versions[i].checked&&!quoted(versions[i].path))return 0;
    /* Proses kedua hanya menyajikan tinjauan. Tidak ada fungsi instal otomatis lewat CLI. */
    return (LONG_PTR)ShellExecuteW(win,L"runas",exe,cmd,0,1)>32;
}
static int fromArgs(int n,W**a){
    if(n<5||!same(a[1],L"--tinjau"))return 0;
    int mode=0,start=2;
    if(same(a[2],L"--lang")){
        if(n<7)return 0;
        int i=languageIndex(a[3]);if(i<0)return 0;
        uiLang=i;start=4;
    }
    for(int i=start;i<n;i++){
        if(!mode&&same(a[i],L"--tujuan")){mode=1;continue;}
        if(!mode){if(addSource(a[i])!=1)return 0;}
        else if(addTarget(a[i],1)<0)return 0;
    }
    return nf&&numSelected();
}
