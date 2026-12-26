#define DRAW_SAMPLE
#include "fixture.c"
#include "stdio.h"
#include "../src/window.h"
static unsigned bgc,tx;static int sf;
static unsigned rgb(unsigned col){return ((col>>16)&255)|(col&65280)|((col&255)<<16);}
int DrawFocusRect(HDC dc,const RECT*r){return 1;}
HBRUSH CreateSolidBrush(COLORREF c){bgc=rgb(c);return (HBRUSH)(ULONG_PTR)(bgc+1);}
HGDIOBJ GetStockObject(int v){return 0;}
HGDIOBJ SelectObject(HDC d,HGDIOBJ x){if((ULONG_PTR)x<=7)sf=(int)(ULONG_PTR)x;return 0;}
int DeleteObject(HGDIOBJ t){return 1;}
int RoundRect(HDC c,int x,int y,int x2,int y2,int r,int ry){printf("<rect x='%d' y='%d' width='%d' height='%d' rx='%d' fill='#%06x'/>",x,y,x2-x,y2-y,r/2,bgc);return 1;}
int FillRect(HDC d,const RECT*r,HBRUSH b){return RoundRect(d,r->left,r->top,r->right,r->bottom,0,0);}
COLORREF SetTextColor(HDC d,COLORREF c){tx=rgb(c);return 0;}
static void uprint(const W*s,int n){
 for(int i=0;s[i]&&i<n;i++){int c=s[i];if(c=='>'||c=='<'||c=='&'||c>126)printf("&#%d;",c);else putchar(c);}
}
int DrawTextW(HDC d,LPCWSTR s,int n,RECT*r,UINT flags){
 int size[]={12,14,14,16,18,23,14,14};
 printf("<text data-width=\'%d\' x='%d' y='%.2f' font-family='%s' font-size='%d' font-weight='%d' fill='#%06x' text-anchor='%s'>",r->right-r->left,flags&1?(r->left+r->right)/2:flags&2?r->right:r->left,(r->top+r->bottom)/2.+size[sf]*.34,sf==6?"Noto Sans CJK JP":sf==7?"Noto Sans CJK SC":uiLang==2?"Noto Sans CJK JP":uiLang==3?"Noto Sans CJK SC":"Open Sans",size[sf],sf>=2?700:400,tx,flags&1?"middle":flags&2?"end":"start");
 int max=(r->right-r->left)*100/(size[sf]*51);
 if(length(s)>max){uprint(s,max-2);printf("…");}else uprint(s,260);
 printf("</text>\n");return 1;
}
int main(int argc,char **argv){
 setup();for(int i=0;i<8;i++)fonts[i]=(void*)(ULONG_PTR)i;
 for(int i=0;i<nv;i++){Path b,t;pathcpy(b,versions[i].path);join(t,L"C:\\Program Files",b+3);pathcpy(versions[i].path,t);}
 pathcpy(sources[0].path,L"D:\\Balos\\Halo\\build\\BalosHalo11.aex");pathcpy(sources[1].path,L"D:\\Balos\\Text\\build\\BalosText.aex");
 busy[0]=ACTIVE_AE;versions[0].checked=0;
 if(argc>2)uiLang=atoi(argv[2]);
 assert(uiLang>=0&&uiLang<LANG_COUNT);
 if(argc>1&&!strcmp(argv[1],"menu"))langMenu=1;
 if(argc>1&&!strcmp(argv[1],"empty"))nv=nf=0;
 if(argc>1&&!strcmp(argv[1],"compare")){
  page=4;opCount=conflictCount=4;
  for(int i=0;i<4;++i){
     conflicts[i]=i;
     Operation*o=&ops[i];o->version=1+i/2;o->file=i%2;o->state=CONFLICT;
     o->equal=i==1||i==3;o->replace=!i;buildDest(o->version,o->file,o->dest);
  }
 }
 printf("<svg xmlns='http://www.w3.org/2000/svg' width='820' height='610' viewBox='0 0 820 610'>");
 drawContent();printf("</svg>");
 if(langMenu){assert(at(500,36)==LANG_TOGGLE&&at(430,163)==LANG_CHOICE+2&&at(120,182)==0);}
 else if(!page&&nf)assert(at(500,36)==LANG_TOGGLE&&at(123,182)==ADD_PLUGIN&&at(435,161)==0&&at(435,220)==VER+1&&at(600,540)==REVIEW&&at(361,265)==DEL&&at(447,451)==ADD_AE);
 else if(page==4)assert(at(581,170)==REP_ROW&&at(720,250)==SKIP_ROW+1&&at(600,540)==TO_REVIEW&&at(720,119)==SKIP_ALL&&at(523,115)==REP_ALL);
 return 0;
}
