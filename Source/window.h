/* Antarmuka Win32, satu jendela 820 x 610 pada 96 dpi. */
#define BG RGB(50,53,63)
#define PAPER RGB(63,68,80)
#define INK RGB(240,242,249)
#define MUTED RGB(194,201,219)
#define STROKE RGB(91,97,115)
#define PURPLE RGB(195,184,255)
#define TINT RGB(78,75,106)
#define HOVER RGB(85,91,110)
#define GREEN RGB(146,232,197)
#define AMBER RGB(255,207,143)
#define DEEP RGB(39,35,62)
#define ALIGN_C 1
#define ALIGN_R 2
enum {RESCAN=1,ADD_AE,ADD_PLUGIN,CLEAR,ALL,PREVF,NEXTF,PREVV,NEXTV,REVIEW,BACK,INSTALL,CLOSEWIN,RETURNHOME,HELP,DEL=100,VER=200,REP_ALL=320,SKIP_ALL,PREVC,NEXTC,TO_REVIEW,REP_ROW=500,SKIP_ROW=600};
typedef struct {RECT r;int id;} Hit;
static Hit hits[70];static int nh,hover,pressed,focused;
static HFONT fonts[7];
static HBRUSH logBrush;
static HDC canvas;
static int scale=100,winW,winH;
static int px(int x){return (x*scale+50)/100;}
static RECT box(int x,int y,int w,int h){RECT r={px(x),px(y),px(x+w),px(y+h)};return r;}
static void rect(int x,int y,int w,int h,DWORD color,int radius){
    HBRUSH b=CreateSolidBrush(color);RECT r=box(x,y,w,h);
    if(radius){
        HGDIOBJ old=SelectObject(canvas,b),pen=SelectObject(canvas,GetStockObject(8));
        RoundRect(canvas,r.left,r.top,r.right,r.bottom,px(radius*2),px(radius*2));
        SelectObject(canvas,pen);SelectObject(canvas,old);
    }else FillRect(canvas,&r,b);
    DeleteObject(b);
}
static void textAt(int x,int y,int w,int h,const W*text,int font,DWORD color,UINT align){
    RECT r=box(x,y,w,h);SetTextColor(canvas,color);
    HGDIOBJ old=SelectObject(canvas,fonts[font]);
    DrawTextW(canvas,text,-1,&r,align|4|32|0x800|0x8000);
    SelectObject(canvas,old);
}
static void hit(int id,int x,int y,int w,int h){
    if(nh>=N(hits))return;RECT r=box(x,y,w,h);hits[nh].id=id;hits[nh++].r=r;
    if(id==focused){r.left+=2;r.right-=2;r.top+=2;r.bottom-=2;DrawFocusRect(canvas,&r);}
}
static int at(int x,int y){
    for(int i=nh-1;i>=0;--i){RECT r=hits[i].r;if(r.left<=x&&x<r.right&&r.top<=y&&y<r.bottom)return hits[i].id;}
    return 0;
}
static void button(int id,int x,int y,int w,int h,const W*label,int style,int enabled){
    int hot=id==hover||id==pressed;DWORD fill=style==1?PURPLE:PAPER,ink=style==1?DEEP:PURPLE;
    if(style==0)ink=INK;
    if(hot)fill=style==1?RGB(215,207,255):HOVER;
    if(!enabled){fill=RGB(70,75,89);ink=RGB(167,173,191);}
    if(style==0){rect(x,y,w,h,STROKE,8);rect(x+1,y+1,w-2,h-2,fill,7);}
    else if(style==1||hot)rect(x,y,w,h,fill,9);
    textAt(x+3,y,w-6,h,label,style==1?3:2,ink,ALIGN_C);
    if(enabled)hit(id,x,y,w,h);
}
static void card(int x,int y,int w,int h){
    rect(x,y,w,h,STROKE,14);rect(x+1,y+1,w-2,h-2,PAPER,13);
}
static void logo(void){
    const DWORD tile=RGB(108,81,224),mint=RGB(171,248,212);
    rect(28,20,42,42,tile,11);
    /* Monogram B dan tanda tambah. Sesuaikan juga balos.svg jika diganti. */
    rect(36,29,17,13,INK,6);rect(36,40,18,13,INK,6);
    rect(36,29,6,24,INK,1);
    rect(41,33,7,6,tile,3);rect(41,43,8,6,tile,3);
    rect(41,33,3,6,tile,0);rect(41,43,3,6,tile,0);
    rect(55,39,10,4,mint,2);rect(58,36,4,10,mint,2);
}
static void counts(W*s,int cap,int n,const W*tail){
    W b[18];num(b,(DWORD)n,1);append(s,cap,b);append(s,cap,tail);
}
static void pager(int x,int y,int first,int count,int per,int prev,int next){
    if(count<=per)return;
    W t[50]={0};counts(t,N(t),first/per+1,L" / ");counts(t,N(t),(count+per-1)/per,L"");
    button(prev,x,y,33,28,L"<",0,first>0);
    textAt(x+37,y,65,28,t,1,MUTED,ALIGN_C);
    button(next,x+106,y,33,28,L">",0,first+per<count);
}
static void home(void){
    W s[150];Path path;
    button(RESCAN,615,24,131,34,L"Pindai ulang",0,1);
    button(HELP,754,24,38,34,L"?",0,1);
    card(28,94,372,392);card(416,94,376,392);
    textAt(49,108,215,35,L"1    File plug-in",4,INK,0);
    if(nf)button(CLEAR,283,111,98,28,L"Kosongkan",2,1);
    rect(47,155,334,90,hover==ADD_PLUGIN?HOVER:TINT,11);
    textAt(58,168,312,30,L"+   Tarik file .aex ke sini",4,PURPLE,ALIGN_C);
    textAt(58,199,312,28,L"atau klik untuk memilih file",1,MUTED,ALIGN_C);
    hit(ADD_PLUGIN,47,155,334,90);
    if(!nf){
        textAt(51,290,325,26,L"Belum ada file",3,INK,ALIGN_C);
        textAt(51,321,325,24,L"Khusus plug-in mandiri Windows x64.",1,MUTED,ALIGN_C);
        textAt(51,343,325,24,L"Ekstrak ZIP sebelum menambahkan file.",1,MUTED,ALIGN_C);
    }
    for(int i=firstF;i<nf&&i<firstF+4;++i){
        int y=252+(i-firstF)*47;const W*p=sources[i].path;
        pathcpy(path,p);parent(path);
        textAt(50,y,290,24,leaf(p),2,INK,0);textAt(50,y+21,288,19,path,0,MUTED,0);
        button(DEL+i,345,y+5,32,31,L"×",2,1);
    }
    s[0]=0;counts(s,N(s),nf,L" file");textAt(49,446,145,27,s,1,MUTED,0);
    pager(241,445,firstF,nf,4,PREVF,NEXTF);
    textAt(436,108,221,35,L"2    After Effects",4,INK,0);
    button(ALL,657,111,118,28,availableVersions()&&numSelected()==availableVersions()?L"Batal semua":L"Pilih semua",2,availableVersions()>0);
    if(!nv){
        textAt(432,239,344,30,L"AE belum terdeteksi",3,INK,ALIGN_C);
        textAt(432,273,344,23,L"Klik Tambah AE, lalu pilih AfterFX.exe",1,MUTED,ALIGN_C);
        textAt(432,295,344,23,L"di dalam folder Support Files.",1,MUTED,ALIGN_C);
    }
    for(int i=firstV;i<nv&&i<firstV+5;i++){
        int locked=busy[i]==ACTIVE_AE,on=!locked&&versions[i].checked,y=151+(i-firstV)*56;
        pathcpy(path,versions[i].path);parent(path);
        rect(433,y,342,52,locked?BG:on?TINT:hover==VER+i?HOVER:PAPER,9);
        rect(445,y+16,19,19,on?PURPLE:locked?STROKE:RGB(161,169,191),5);
        if(on)textAt(444,y+13,21,24,L"✓",3,DEEP,ALIGN_C);
        else rect(447,y+18,15,15,locked?BG:PAPER,3);
        textAt(475,y+3,291,24,leaf(path),2,on?PURPLE:INK,0);
        if(busy[i]!=IDLE_AE){
            textAt(475,y+25,291,20,locked?L"Terbuka   ·   Dilewati":L"Status diperiksa saat tinjauan",0,AMBER,0);
        }else if(length(path)>38){
            W shortPath[140]={path[0],':',0};
            append(shortPath,N(shortPath),L"\\…\\");
            append(shortPath,N(shortPath),leaf(path));
            textAt(475,y+25,291,20,shortPath,0,MUTED,0);
        }else textAt(475,y+25,291,20,path,0,MUTED,0);
        if(!locked)hit(VER+i,433,y,342,52);
    }
    button(ADD_AE,433,441,145,32,L"+   Tambah AE",0,1);pager(631,443,firstV,nv,5,PREVV,NEXTV);
    s[0]=0;counts(s,N(s),nf,L" file   ×   ");counts(s,N(s),numSelected(),L" versi dipilih");
    textAt(30,502,535,34,s,4,INK,0);
    textAt(30,537,535,20,L"Versi yang sedang dipakai atau merender akan dilewati.",1,MUTED,0);
    textAt(30,560,535,20,L"Windows mungkin meminta izin administrator saat tinjauan.",1,MUTED,0);
    button(REVIEW,579,518,213,49,L"Tinjau pemasangan",1,nf&&numSelected());
}
static void review(void){
    W s[170]={0};
    card(28,94,764,395);
    if(page==1){
        counts(s,N(s),toWrite-modified,L" baru     /     ");counts(s,N(s),modified,L" pembaruan     /     ");counts(s,N(s),skipped,L" dilewati");
    }else if(page==2)copystr(s,N(s),L"Menyalin dan memeriksa file…");
    else{
        counts(s,N(s),done,L" terpasang     /     ");counts(s,N(s),skipped,L" dilewati     /     ");counts(s,N(s),failed,L" gagal");
    }
    textAt(49,105,724,40,s,4,page==3&&!failed?GREEN:INK,0);
    rect(47,151,726,1,STROKE,0);
    if(page==2){
        textAt(55,265,710,40,L"Tunggu sampai verifikasi selesai.",4,PURPLE,ALIGN_C);
        textAt(55,320,710,25,L"Biarkan versi AE tujuan tertutup sampai selesai.",1,MUTED,ALIGN_C);
    }else if(page==1){
        textAt(29,503,746,29,toWrite?L"Pasang hanya plug-in dari sumber yang kamu percaya.":L"Semua file dilewati. Tidak ada yang akan dipasang.",3,INK,0);
        textAt(29,535,472,28,!toWrite?L"Klik Kembali untuk mengubah pilihan.":modified?L"File lama dicadangkan sebelum diganti.":L"Periksa daftar tujuan sebelum melanjutkan.",1,MUTED,0);
        button(BACK,509,533,113,41,child&&!conflictCount?L"Batal":L"Kembali",0,1);
        button(toWrite?INSTALL:RETURNHOME,634,533,158,41,toWrite?L"Pasang":L"Selesai",1,1);
    }else{
        textAt(29,510,536,28,failed?L"Periksa baris GAGAL di laporan.":!done?L"Semua tujuan dilewati. Periksa laporan.":L"Buka AE tujuan dan cek Effects & Presets.",3,INK,0);
        textAt(29,542,536,24,L"Pilih teks laporan dan tekan Ctrl+C untuk menyalinnya.",1,MUTED,0);
        button(RETURNHOME,578,522,214,46,child?L"Selesai":L"Kembali ke awal",1,1);
    }
}
/* Satu pilihan per pasangan file dan versi AE. Keputusan baru diterapkan saat Pasang. */
static void choices(void){
    W s[150]={0};int count=0;
    for(int i=0;i<conflictCount;i++)if(ops[conflicts[i]].replace)++count;
    card(28,87,764,403);
    counts(s,N(s),conflictCount,L" file dengan nama yang sama");
    textAt(49,98,422,37,s,4,INK,0);
    button(REP_ALL,495,100,145,32,L"Replace semua",0,1);
    button(SKIP_ALL,650,100,120,32,L"Skip semua",0,1);
    for(int i=firstC;i<conflictCount&&i<firstC+4;i++){
        int row=i-firstC,y=143+74*row;
        Operation*o=ops+conflicts[i];Path path;
        pathcpy(path,versions[o->version].path);parent(path);
        rect(48,y,722,1,STROKE,0);
        textAt(49,y+7,343,22,leaf(sources[o->file].path),3,INK,0);
        textAt(393,y+7,153,22,o->equal?L"Isi identik":L"Isi berbeda",2,o->equal?MUTED:AMBER,ALIGN_R);
        textAt(49,y+30,495,19,leaf(path),2,PURPLE,0);
        textAt(49,y+50,495,18,o->dest+length(versions[o->version].path)+1,0,MUTED,0);
        button(REP_ROW+row,566,y+19,107,36,L"Replace",o->replace,1);
        button(SKIP_ROW+row,681,y+19,89,36,L"Skip",!o->replace,1);
    }
    s[0]=0;counts(s,N(s),count,L" Replace     /     ");counts(s,N(s),conflictCount-count,L" Skip");
    textAt(49,448,441,29,s,2,INK,0);pager(631,448,firstC,conflictCount,4,PREVC,NEXTC);
    textAt(29,510,427,28,L"Replace mencadangkan lalu mengganti file lama.",2,INK,0);
    textAt(29,538,427,26,L"Skip mempertahankan file lama.",1,MUTED,0);
    button(BACK,466,520,109,45,child?L"Batal":L"Kembali",0,1);
    button(TO_REVIEW,587,520,205,45,L"Lanjut ke tinjauan",1,1);
}
static void drawContent(void){
    nh=0;rect(0,0,820,610,BG,0);logo();
    const W*heading=page==0?L"Balos Plugin Installer":page==1?L"Tinjau pemasangan":page==2?L"Memasang plug-in":page==4?L"File sudah ada":L"Laporan pemasangan";
    textAt(84,13,513,34,heading,5,INK,0);
    textAt(85,45,525,21,page==0?L"After Effects   /   Windows x64   /   v1.1":page==4?L"Pilih tindakan untuk setiap file di tiap versi After Effects.":L"Balos Plugin Installer   /   After Effects",1,MUTED,0);
    if(!page)home();else if(page==4)choices();else review();
}


static void paint(HWND w){
    PAINTSTRUCT ps;HDC dest=BeginPaint(w,&ps);canvas=CreateCompatibleDC(dest);
    HBITMAP bm=CreateCompatibleBitmap(dest,winW,winH);HGDIOBJ old=SelectObject(canvas,bm);
    SetBkMode(canvas,1);drawContent();
    BitBlt(dest,0,0,winW,winH,canvas,0,0,0x00cc0020);
    SelectObject(canvas,old);DeleteObject(bm);DeleteDC(canvas);EndPaint(w,&ps);
}
static void showPage(int n){
    page=n;hover=focused=pressed=nh=0;
    if(n==1||n==3){SetWindowTextW(viewer,report);SendMessageW(viewer,0xb1,0,0);ShowWindow(viewer,5);}
    else ShowWindow(viewer,0);
    SetFocus(win);refresh();UpdateWindow(win);
}
static DWORD WINAPI worker(void*unused){
    (void)unused;installPlan();PostMessageW(win,0x8001,0,0);return 0;
}
static void openPlan(void){
    if(!child&&!IsUserAnAdmin()){
        for(int v=0;v<nv;v++)if(versions[v].checked&&!canWriteDir(v)){
            if(!elevate())alert(L"Izin tidak diberikan atau jendela tinjauan gagal dibuka. Tidak ada plug-in yang disalin.");
            return;
        }
    }
    if(!plan()){alert(L"Sumber atau folder AE sudah berubah. Pindai ulang dan periksa file.");if(child)DestroyWindow(win);return;}
    showPage(conflictCount?4:1);
}
static void act(int id){
    if(page==2||!id)return;
    if(page==4&&id!=BACK){
        if(id==TO_REVIEW){reviewLog();showPage(1);return;}
        if(id==REP_ALL||id==SKIP_ALL)for(int i=0;i<conflictCount;++i)ops[conflicts[i]].replace=(id==REP_ALL);
        if(id==PREVC&&firstC>=4)firstC-=4;
        if(id==NEXTC&&firstC+4<conflictCount)firstC+=4;
        int row=id>=SKIP_ROW?id-SKIP_ROW:id-REP_ROW;
        if(row>=0&&row<4&&firstC+row<conflictCount)ops[conflicts[firstC+row]].replace=(id<SKIP_ROW);
        refresh();return;
    }
    if(page==1&&id==BACK&&conflictCount){showPage(4);return;}
    if(page==1&&id==INSTALL&&toWrite){
        showPage(2);HANDLE th=CreateThread(0,0,worker,0,0,0);
        if(th)CloseHandle(th);else{showPage(1);alert(L"Tidak bisa memulai penyalinan. Silakan coba lagi.");}return;
    }
    if(((page==1||page==4)&&id==BACK)||((page==3||(page==1&&!toWrite))&&id==RETURNHOME)){
        if(child){DestroyWindow(win);return;}statusHome();showPage(0);return;
    }
    if(page)return;
    if(id==HELP){
        MessageBoxW(win,L"1. Tambahkan file .aex mandiri Windows x64 dari sumber tepercaya.\r\n\r\n2. Centang satu atau beberapa versi AE. Jika belum terdeteksi, pilih Tambah AE lalu arahkan ke Support Files\\AfterFX.exe.\r\n\r\n3. Versi yang sedang terbuka dilewati. Klik Pindai ulang setelah menutup AE atau menghentikan render.\r\n\r\n4. Jika nama sama, pilih Replace untuk mencadangkan dan mengganti atau Skip untuk melewati. Periksa tinjauan, lalu klik Pasang.\r\n\r\nHindari paket dengan installer khusus, lisensi atau file pendamping. Buka aplikasi ini secara normal agar drag-and-drop berfungsi.",title,0x40);return;
    }
    if(id==RESCAN)scan();
    if(id==ADD_AE)choose(1);
    if(id==ADD_PLUGIN)choose(0);
    if(id==CLEAR)nf=firstF=0;
    if(id==ALL){statusHome();int on=numSelected()!=availableVersions();for(int i=0;i<nv;i++)versions[i].checked=on&&busy[i]!=ACTIVE_AE;}
    if(id==PREVF&&firstF>=4)firstF-=4;
    if(id==NEXTF&&firstF+4<nf)firstF+=4;
    if(id==PREVV&&firstV>=5)firstV-=5;
    if(id==NEXTV&&firstV+5<nv)firstV+=5;
    if(id>=DEL&&id<DEL+nf){
        for(int i=id-DEL+1;i<nf;i++)sources[i-1]=sources[i];
        nf--;if(firstF&&firstF>=nf)firstF-=4;
    }
    if(id>=VER&&id<VER+nv&&busy[id-VER]!=ACTIVE_AE)versions[id-VER].checked=!versions[id-VER].checked;
    if(id==REVIEW&&nf&&numSelected()){openPlan();return;}
    focused=0;refresh();
}
static void nextFocus(int backward){
    if(!nh)return;
    int i=0;while(i<nh&&hits[i].id!=focused)i++;
    if(i==nh)i=backward?0:-1;
    focused=hits[(i+(backward?nh-1:1))%nh].id;SetFocus(win);refresh();
}
static LRESULT CALLBACK proc(HWND w,UINT m,WPARAM a,LPARAM b){
    int x=(short)(b&65535),y=(short)((b>>16)&65535);
    switch(m){
      case 6:if((a&65535)&&w==win&&!page&&!child){statusHome();refresh();}break;
      case 0xf:paint(w);return 0;
      case 0x14:return 1;
      case 0x138:case 0x133:SetTextColor((HDC)a,INK);SetBkColor((HDC)a,PAPER);return (LRESULT)logBrush;
      case 0x233:acceptDrop((HDROP)a);return 0;
      case 0x200:{
        int id=at(x,y);if(hover!=id){hover=id;refresh();}
        if(id)SetCursor(LoadCursorW(0,MAKEINTRESOURCEW(32649)));return 0;
      }
      case 0x201:SetFocus(w);pressed=at(x,y);focused=0;refresh();return 0;
      case 0x202:{int click=pressed;pressed=0;if(click&&click==at(x,y))act(click);return 0;}
      case 0x100:
        if(a==13||a==32){act(focused);return 0;}
        if(a==27&&(page==1||page==3||page==4)){act(page==3?RETURNHOME:BACK);return 0;}
        break;
      case 0x8001:if(page==2)showPage(3);return 0;
      case 0x8002:if(child&&page==1)openPlan();return 0;
      case 0x10:if(page!=2)DestroyWindow(w);return 0;
      case 2:PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(w,m,a,b);
}
static int startUI(void){
    SetProcessDPIAware();instance=GetModuleHandleW(0);
    int argc=0;W**argv=CommandLineToArgvW(GetCommandLineW(),&argc);
    if(!argv)return 1;
    if(argc>1&&same(argv[1],L"--tinjau")){
        child=1;if(!fromArgs(argc,argv)){alert(L"Daftar sumber atau folder tidak valid. Buka ulang dari jendela utama.");LocalFree(argv);return 2;}
    }else{
        scan();
        for(int i=1;i<argc;i++)inputPath(argv[i]);
    }
    LocalFree(argv);
    HDC dc=GetDC(0);scale=GetDeviceCaps(dc,88)*100/96;ReleaseDC(0,dc);
    RECT work={0,0,1280,760};SystemParametersInfoW(48,0,&work,0);
    while(scale>60&&(px(820)>work.right-work.left-25||px(610)>work.bottom-work.top-72))scale-=2;
    winW=px(820);winH=px(610);
    int fs[6]={12,14,14,16,18,23};
    for(int i=0;i<6;i++)fonts[i]=CreateFontW(-px(fs[i]),0,0,0,i>=2?600:400,0,0,0,1,0,0,5,0,L"Segoe UI");
    logBrush=CreateSolidBrush(PAPER);
    WNDCLASSW wc={0};wc.lpfnWndProc=proc;wc.hInstance=instance;wc.hCursor=LoadCursorW(0,MAKEINTRESOURCEW(32512));
    wc.hIcon=LoadIconW(instance,MAKEINTRESOURCEW(1));wc.lpszClassName=L"BalosPluginInstallerMain";
    if(!RegisterClassW(&wc))return 3;
    DWORD style=0x02ca0000u;RECT bounds={0,0,winW,winH};AdjustWindowRectEx(&bounds,style,0,0);
    int ww=bounds.right-bounds.left,hh=bounds.bottom-bounds.top;
    win=CreateWindowExW(0,wc.lpszClassName,child?L"Balos Plugin Installer  |  Tinjauan administrator":title,style,
        (work.left+work.right-ww)/2,(work.top+work.bottom-hh)/2,ww,hh,0,0,instance,0);
    if(!win){alert(L"Jendela tidak dapat dibuat.");return 4;}
    int on=1;DWORD chrome=BG;
    DwmSetWindowAttribute(win,20,&on,sizeof(on));
    DwmSetWindowAttribute(win,35,&chrome,sizeof(chrome));
    viewer=CreateWindowExW(0,L"EDIT",L"",0x40200844u,px(49),px(163),px(720),px(309),win,0,instance,0);
    if(!viewer){alert(L"Tinjauan tidak dapat dibuat.");return 5;}
    SendMessageW(viewer,0x30,(WPARAM)fonts[1],0);SendMessageW(viewer,0xc5,N(report)-1,0);
    if(!child)DragAcceptFiles(win,1);
    if(child){page=1;PostMessageW(win,0x8002,0,0);}
    ShowWindow(win,1);UpdateWindow(win);if(!child)afterInput();
    MSG msg;
    while(GetMessageW(&msg,0,0,0)>0){
        if(msg.message==0x100&&msg.wParam==9){nextFocus(GetKeyState(16)<0);continue;}
        TranslateMessage(&msg);DispatchMessageW(&msg);
    }
    for(int i=0;i<6;i++)DeleteObject(fonts[i]);DeleteObject(logBrush);
    return 0;
}
