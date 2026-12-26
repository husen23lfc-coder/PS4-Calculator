#include <SDL2/SDL.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>

// Font 3x5: tiap digit oktal = satu baris
static const int HURUF[26]={025755,065656,034443,065556,074647,074644,034553,055755,072227,011152,055655,044447,057755,
065555,025552,065644,025563,065655,034216,072222,055557,055552,055775,055255,055222,071247};
static const int ANGKA[10]={075557,026227,071747,071717,055711,074717,074757,071111,075757,075717};

static void box(SDL_Renderer* r,int x,int y,int w,int h,int cr,int cg,int cb){
  SDL_Rect q={x,y,w,h};
  SDL_SetRenderDrawColor(r,cr,cg,cb,255);
  SDL_RenderFillRect(r,&q);
}
static void text(SDL_Renderer* r,const char* s,int x,int y,int z,int c){
  for(;*s;s++,x+=4*z){
    int g=(*s>='A'&&*s<='Z')?HURUF[*s-'A']:(*s>='0'&&*s<='9')?ANGKA[*s-'0']:0;
    for(int i=0;i<15;i++) if(g&(1<<(14-i))) box(r,x+(i%3)*z,y+(i/3)*z,z,z,c,c,c);
  }
}

static const char* TAB[4]={"BERANDA","GAME","APLIKASI","PENGATURAN"};
static const char* NAMA[4][10]={
  {"TERAKHIR","GAME 2","GAME 3","GAME 4","GAME 5","TOKO","MUSIK","GAME SAYA","TOKO GAME","MEDIA"},
  {"GAME 1","GAME 2","GAME 3","GAME 4","GAME 5","GAME 6","GAME 7","GAME 8","GAME 9","GAME 10"},
  {"MUSIK","VIDEO","FILE","BROWSER","GALERI","TOKO","FOTO","RADIO","CATATAN","JAM"},
  {"TEMA","LATAR","KONTROL","BAHASA","SUARA","LAYAR","JARINGAN","AKUN","DATA","TENTANG"}};

int main(int,char**){
  SDL_Init(SDL_INIT_VIDEO);
  OrbisUserServiceInitializeParams up{};
  up.priority=767;
  sceUserServiceInitialize(&up);
  int user=-1,pad=-1;
  sceUserServiceGetInitialUser(&user);
  scePadInit();
  if(user>=0) pad=scePadOpen(user,ORBIS_PAD_PORT_TYPE_STANDARD,0,nullptr);

  SDL_Window* w=SDL_CreateWindow("Launcher",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,1280,720,SDL_WINDOW_SHOWN);
  SDL_Renderer* r=w?SDL_CreateRenderer(w,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC):nullptr;
  if(w&&!r) r=SDL_CreateRenderer(w,-1,0);
  if(!r) for(;;) SDL_Delay(100);
  SDL_RenderSetLogicalSize(r,1280,720);

  int tab=0,sel=0;
  OrbisPadData data{};
  unsigned int last=0;
  for(;;){
    SDL_Event e;
    while(SDL_PollEvent(&e)){}
    if(pad>=0&&scePadReadState(pad,&data)==0){
      unsigned int now=data.buttons, hit=now&~last;
      last=now;
      if((hit&ORBIS_PAD_BUTTON_LEFT)&&sel!=0&&sel!=7) sel--;
      if((hit&ORBIS_PAD_BUTTON_RIGHT)&&sel!=6&&sel!=9) sel++;
      if((hit&ORBIS_PAD_BUTTON_DOWN)&&sel<7) sel=7+sel*3/7;
      if((hit&ORBIS_PAD_BUTTON_UP)&&sel>=7) sel=(sel-7)*3;
      if(hit&ORBIS_PAD_BUTTON_L1){tab=(tab+3)%4;sel=0;}
      if(hit&ORBIS_PAD_BUTTON_R1){tab=(tab+1)%4;sel=0;}
    }
    box(r,0,0,1280,720,9,14,16);
    int x=58;
    for(int i=0;i<4;i++){
      text(r,TAB[i],x,50,5,i==tab?255:120);
      int lebar=(int)SDL_strlen(TAB[i])*20-5;
      if(i==tab) box(r,x,84,lebar,6,74,222,128);
      x+=lebar+50;
    }
    for(int i=0;i<10;i++){
      int tx,ty,tw,th;
      if(i==0){tx=58;ty=230;tw=236;th=236;}
      else if(i<7){tx=306+(i-1)*154;ty=230;tw=142;th=142;}
      else{tx=58+(i-7)*391;ty=482;tw=379;th=130;}
      if(i==sel) box(r,tx-5,ty-5,tw+10,th+10,255,255,255);
      if(i==0) box(r,tx,ty,tw,th,16,124,65);
      else box(r,tx,ty,tw,th,35,48,44);
      text(r,NAMA[tab][i],tx+12,ty+th-27,3,255);
    }
    text(r,"L1 R1 GANTI TAB",58,680,3,150);
    SDL_RenderPresent(r);
    SDL_Delay(12);
  }
}
