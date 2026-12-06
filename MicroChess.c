/*

    O - orthogonals
    D - diagonals
    P - pawns
    K - knights
    S - Game state type
    T - Stack struct
    _ - game stack
    o - o
    b - board
    s - side
    e - en passant
    c - castling rights
    X - user source square
    Y - user target square
    V - best source square
    W - best target square
    n - nodes
    I - infinity
    a - CECP force flag
    C - material weights
    E - engine function
    l - depth
    m - ply
    A - alpha
    B - beta
    M - make move flag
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
    j - score
    k -
    h - user command

*/

#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#define O -16,-1,16,1
#define D -17,-15,17,15
#define P 15,16,17
#define K -33,-31,33,31,-18,-14,18,14
#define X() for(int n=0;n<120;n++)\
printf("%c",n&8&&(n+=7)?10:".kpnbrq--KPNBRQ"[b[n]&15]);\
printf("  nodes %d  side %d %d %d \n", n, s, e, c);
typedef struct{int b[128],s,e,c;}S;
typedef struct{S m[512];int c;}T;T _;
int o[7][8]={{0},{O,D},{P},{K},{D},{O},{O,D}},
b[128],s=8,e=-1,c=15,X,Y,V,W,Z=6,n=0,I=10000,a,
C[]={0,0,100,300,350,500,900};
int E(int l,int m,int A,int B,int M){
 if(!l){int v=0,x,c,t,p; for(x=0;x<120;x++){
  if((x&0x88)==0){p=b[x];c=C[p&7];
   t=((p&7)!=6)?(28.25-((x&7)-3.5)*((x&7)-3.5)-
   ((x>>4)-3.5)*((x>>4)-3.5)):0;
   if(p){v+=(p&8)?(c+t):(-c-t);
    if(p==9&&(x==114||x==118))v+=20;
    if(p==17&&(x==2||x==6))v-=20;}}
  }return (s==8)?v:-v;
 }int j=0,x,p,t,d,i,y,v,w,f,g,q,r,z;
 n++;for(x=0;x<120;x++){
  p = b[x];if(!(p&s)||(x&0x88))continue;
  t=p&7;for(i=0;i<8;i++){
   d=o[t][i];if(!d)break;
   if(p==10)d*=-1;
   y=x+d;while(!(y&0x88)){
    v=y;if(t==2&&y==e)v^=16;
    w=b[v];if(w&s)break;if(e>0&&b[e]&&
    ((y-e)<2)&&((e-y)<2))return I-m;
    if(t==2&&!(d&7)!=!w)break;
    if((w&7)==1)return I-m;
    f=c;g=e;e=-1;c&=b[x+8];c&=b[y+8];
    b[v]=0;b[x]=0;b[y]=p;q=-1;
    if(t==1&&((x-y)==2||(y-x)==2)){
     q=y>x?x+3:x-4;r=y>x?x+1:x-1;    
     b[r]=b[q];b[q]=0;
    }z=t==2&&(y>>4)==(s==8?0:7);
    if(z)b[y]=(Z>0?Z:6)|s;
    if(t==2&&(x>>4)==(s==8?6:1)&&
      (y>>4)==((x>>4)^2))e=y^16;
    else if(t==1&&((x-y)==2||(y-x)==2))
     e=y+(y>x?-1:1);
    s=24-s;if(M&&x==X&&y==Y){return -1;}
    if(!M){ if(l>5&&!w)l--; j=-E(l-1,m+1,-B,-A,M);}
    s=24-s;c=f;e=g;b[y]=0;b[x]=p;b[v]=w;
    if(q>=0){b[q]=b[r];b[r]=0;}
    if(j>A){if(j>=B)return B;A=j;
     if(!m){V=x;W=y;}
    }if(t==2&&((x>>4)!=(s==8?6:1)||
      (y>>4)!=((x>>4)^3)))break;
    else if(t==1){
     if((d!=1&&d!=-1)||x!=(s==8?116:4)||
       ((x-y)>1||(y-x)>1)||
       b[x+d*2]||(d<0&&b[x-3])||
       !(c&((d<0?2:1)<<(s==8?0:2))))break;
    }if(w&(24-s))break;
    if(!(t&4)&&t!=2&&t!=1)break;
    y+=d;}}}return A;
}int main() {
 signal(SIGINT, SIG_IGN);char i[32]="new";
 setbuf(stdout,0);setbuf(stdin,0);do{
  char h[32]={0};sscanf(i,"%31[^\n]",h);
  if(!strncmp(h,"protover",8)){
  printf("feature done=1\n");
  }if(!strcmp(h,"new")){
   _.c=0;for(int i=0;i<128;i++)b[i]=15;
   int i=8;while(i--){
    int w[]={13,11,12,14,9,12,11,13};
    b[i]=(b[i+112]=w[i])+8;b[i+16]=18;
    b[i+32]=0;b[i+48]=0;b[i+64]=0;
    b[i+80]=0;b[i+96]=10;
    }b[8]=7;b[12]=3;b[15]=11;
    b[120]=13;b[124]=12;b[127]=14;X();
  }if(!strcmp(h,"go")){a=0;strcpy(h,"i0");}
  if(h[0]>='a'&&h[0]<='z'&&h[1]>='0'&&h[1]<='9'){
   X=(8-(h[1]-'0'))*16+h[0]-'a';
   Y=(8-(h[3]-'0'))*16+h[2]-'a';
   Z=(Z=h[4]&0x5f)=='Q'?
   6:Z=='R'?5:Z=='B'?4:Z=='N'?3:0;
   for(int i=0;i<128;i++)_.m[_.c].b[i]=b[i];
   _.m[_.c].s=s;_.m[_.c].e=e;
   _.m[_.c].c=c;_.c++;E(1,0,0,0,1);X();
   if(E(1,0,-I,I,0)==10000)strcpy(h,"undo");
   else if(!a){V=-1;W=-1;n=0;
    int t=clock(),d=10,s=E(d,0,-I,I,0);// SEARCH DEPTH
    if(V!=-1){X=V;Y=W;E(1,0,0,0,1);X();
     char m[6];sprintf(m,"%c%c%c%c\n",
     (X&7)+'a',8-(X>>4)+'0',
     (Y&7)+'a',8-(Y>>4)+'0');
     printf("%d %d %f %d %s\n",
     d,s,(clock()-t)*1e2/CLOCKS_PER_SEC,n,m);
     printf("move %s",m);
    }}}if(!strcmp(h,"undo")){if(_.c){_.c--;
   for(int i=0;i<128;i++)b[i]=_.m[_.c].b[i];
   s=_.m[_.c].s;e=_.m[_.c].e;c=_.m[_.c].c;}X();
  }if(!strcmp(h,"force"))a=1;
  if(!strcmp(h,"white")){a=0;s=8;}
  if(!strcmp(h,"black")){a=0;s=16;}
  if(!strcmp(h,"quit"))break;
 }while(fgets(i,32,stdin)!=0);return 0;
}