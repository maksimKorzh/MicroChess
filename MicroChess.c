/*

    O - orthogonals
    D - diagonals
    P - pawns
    K - knights
    o - o
    b - board
    s - side
    e - en passant
    c - castling rights
    X - user/best source square
    Y - user/best target square
    n - nodes
    E - engine function
    x - source square
    p - moving piece
    t - piece type
    d - move offset direction
    i - direction counter
    y - target square
    v - captured square
    w - captured piece
    f - old castling rights
    g - old en passsant square
    q - rook source square
    r - rook target square

*/

#include <stdio.h>

#define KIWIPETE

#define O -16,-1,16,1
#define D -17,-15,17,15
#define P 15,16,17
#define K -33,-31,33,31,-18,-14,18,14

int o[7][8]={{0},{O,D},{P},{K},{D},{O},{O,D}};

#ifdef KIWIPETE
// DEBUG r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 
int b[128] = {
    21,  0,  0,  0, 17,  0,  0, 21,    7, 15, 15, 15,  3, 15, 15, 11,
    18,  0, 18, 18, 22, 18, 20,  0,   15, 15, 15, 15, 15, 15, 15, 15,
    20, 19,  0,  0, 18, 19, 18,  0,   15, 15, 15, 15, 15, 15, 15, 15,
     0,  0,  0, 10, 11,  0,  0,  0,   15, 15, 15, 15, 15, 15, 15, 15,
     0, 18,  0,  0, 10,  0,  0,  0,   15, 15, 15, 15, 15, 15, 15, 15,
     0,  0, 11,  0,  0, 14,  0, 18,   15, 15, 15, 15, 15, 15, 15, 15,
    10, 10, 10, 12, 12, 10, 10, 10,   15, 15, 15, 15, 15, 15, 15, 15,
    13,  0,  0,  0,  9,  0,  0, 13,   13, 15, 15, 15, 12, 15, 15, 14
};
#else
int b[128];
#endif

int s=8,e=-1,c=15,X,Y,n=0;

typedef struct {
  int x,y,z;
} Move;

typedef struct {
  Move moves[256];
  int count;
} MList;

int E(MList *mList,int X,int Y,int Z){
 if(mList)mList->count=0;
 int x,p,t,d,i,y,v,w,f,g,q,r,z,j;
 for(x=0;x<120;x++){
  p = b[x];
  if(!(p&s)||(x&0x88))continue;
  t=p&7;for(i=0;i<8;i++){
   d=o[t][i];if(!d)break;
   if(p==10)d*=-1;y=x+d;
   while(!(y&0x88)){
    v=y;if(t==2&&y==e)v^=16;
    w=b[v];if(w&s)break;
    if(e>0&&b[e]&&((y-e)<2)&&((e-y)<2))return 0;
    if(t==2&&!(d&7)!=!w)break;
    if((w&7)==1)return 0;
    f=c;g=e;e=-1;c&=b[x+8];c&=b[y+8];
    b[v]=0;b[x]=0;b[y]=p;q=-1;
    if(t==1&&((x-y)==2||(y-x)==2)){
     q=y>x?x+3:x-4;r=y>x?x+1:x-1;    
     b[r]=b[q];b[q]=0;
    }z=t==2&&(y>>4)==(s==8?0:7);
    if(z)b[y]=(Z>0?Z:6)|s;
    
    if(mList){
     if(z)for(j=6;j>2;j--)mList->moves[mList->count++]=(Move){x,y,j};
     else mList->moves[mList->count++]=(Move){x,y,0};
    }
    
    if(t==2&&(x>>4)==(s==8?6:1)&&(y>>4)==((x>>4)^2))e=y^16;
    else if(t==1&&((x-y)==2||(y-x)==2))e=y+(y>x?-1:1);
    
    if(x==X&&y==Y){s=24-s;return -1;}
    
    c=f;e=g;b[y]=0;b[x]=p;b[v]=w;
    if(q>=0){b[q]=b[r];b[r]=0;}
    if(t==2&&((x>>4)!=(s==8?6:1)||(y>>4)!=((x>>4)^3)))break;
    else if(t==1){
     if((d!=1&&d!=-1)||x!=(s==8?116:4)||((x-y)>1||(y-x)>1)||
         b[x+d*2]||(d<0&&b[x-3])||
         !(c&((d<0?2:1)<<(s==8?0:2))))break;
    }if(w&(24-s))break;
    if(!(t&4)&&t!=2&&t!=1)break;
    y += d;
   }
  }
 }return 1;
}

void print() {
  for (int row = 0; row < 8; row++) {
      for (int col = 0; col < 8; col++) {
          int sq = row * 16 + col;
          if (sq & 0x88) continue;
          printf("%c ", ".kpnbrq--KPNBRQ"[b[sq]&15]);
      } printf("\n");
  } printf("\nn %d\n", n);
}

void perft(int deth) {
    if (!deth) { n++; return; }
    MList mList; E(&mList, -1, -1, -1);
    for (int i = 0; i < mList.count; i++) {
        int oldBoard[128]; int oldSide = s, g = e, f = c;
        for (int sq = 0; sq < 128; sq++) oldBoard[sq] = b[sq];
        Move move = mList.moves[i]; E(0, move.x, move.y, move.z);
        //print(); getchar();
        if (!E(0, -1, -1, -1)) {
            for (int sq = 0; sq < 128; sq++) b[sq] = oldBoard[sq];
            s = oldSide, e = g, c = f;
            continue;
        } perft(deth - 1);
        for (int sq = 0; sq < 128; sq++) b[sq] = oldBoard[sq];
        s = oldSide, e = g, c = f;
        //print(); getchar();
    }
}

int main() {
    #ifndef KIWIPETE
    int i = 8; while (i--) {
        int white[] = {13, 11, 12, 14, 9, 12, 11, 13};
        b[i] = (b[i+112] = white[i])+8;
        b[i+16] = 18; b[i+32] = 0; b[i+48] = 0; b[i+64] = 0;
        b[i+80] = 0; b[i+96] = 10;
    } b[8] = 7; b[12] = 3; b[15] = 11;
    b[120] = 13; b[124] = 12; b[127] = 14;
    #endif

    perft(4);
    print();  
    return 0;
}