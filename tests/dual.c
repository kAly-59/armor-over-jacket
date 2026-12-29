#define CLOSED_PACK 0x668EB5C3u
#define OPEN_PACK 0x44E21C90u
#include <assert.h>
#include <string.h>
#include "../src/jal.c"
U32 MS GetLastError(void){return 0;}
void MS SetLastError(U32 x){}
BOOL MS WriteFile(H f,const void*p,U32 n,U32*w,H h){return 1;}
BOOL MS ReadProcessMemory(H h,const void*p,void*out,SIZE n,SIZE*got){memcpy(out,p,n);*got=n;return 1;}
static U32 packs[3],seen[3],calls;
static U8 MS build(U64 p,U32 gender,U32 item,U32 pack,U32 parent,U8 flags,U64 extra){
 assert(calls<3);packs[calls]=pack;seen[calls++]=item;return 1;
}
static U32 ped[2][64],model[2][160],rows[64][6],head[16];
static struct Snapshot s[2];
static U64 current;
static U32 pb[]={0x63EEBFA8,0xAA9DECEF},coat[]={0x2520B585,0xCE38AC7F};
static void init(int i){
 U32*m=model[i];m[0x110/4]=m[0x114/4]=m[0x118/4]=m[0x218/4]=i?0x2fe5af54:0x257e5bac;
 m[0x170/4]=i?0xff31a8c6:0x2b161c68;m[0x174/4]=i?0xd058819f:0x072b3ff4;
 m[0x25c/4]=i?0x1f1bec15:0x080b4e9b;
 s[i].body=m[0x264/4]=0xf6a70676;s[i].ped=(U64)ped[i];s[i].model=(U64)m;
 ped[i][12]=3;ped[i][39]=s[i].ecs=0x60001+i;memcpy(ped[i]+8,&s[i].model,8);
 s[i].main.status=LIST_OK;s[i].main.n=65;
 for(int k=0;k<64;k++)s[i].main.part[k]=(struct Piece){1000+i*100+k,2000+k};
 s[i].main.part[64]=(struct Piece){coat[i],0xb82d0dba};
}
static void run(int i,int outfit,int ok){
 calls=0;
 for(int k=0;k<64;k++){rows[k][0]=1000+outfit*100+k;rows[k][3]=2000+k;}
 head[0]=head[8]=256;head[1]=64;head[9]=66;head[12]=i?0x8520D178:0xF8199576;head[13]=i?0x2eca5f61:0xe356c763;
 U64 r=(U64)rows;memcpy(head+2,&r,8);memcpy(head+10,&r,8);
 assert(source_hook((U64)head,0,pb[i],0x44e21c90,head[13],1,0)==1+ok);
 assert(calls==1+ok&&seen[ok]==pb[i]);
 if(ok){assert(seen[0]==coat[i]);memcpy(dedup_rows,rows,sizeof rows);
 assert(descriptor_matches(64,paired?&wardrobe[i].base:&owner,0));assert(!descriptor_matches(64,&wardrobe[1-i].base,0));}
}
int main(void){
 static struct Snapshot test; U32 def[22]={0},rec[6]={0};U64 entry[5]={(U64)def,(U64)rec};
 test.ecs=1;test.main.n=1;test.main.status=LIST_OK;def[20]=rec[0]=coat[0];def[21]=rec[3]=0xb82d0dba;
 test.main.part[0]=(struct Piece){coat[0],rec[3],(U64)entry,(U64)def};
 game_base=(U64)&current-PLAYER_GLOBAL;verified_outfit=source_installed=layer_installed=dedup_installed=1;source_original=build;
 init(0);init(1);
 s[0].main.part[64]=test.main.part[0];
 def[1]=1;def[15]=rec[1]=rec[2]=CLOSED_PACK;
 assert(jacket_pack(s,coat[0])==CLOSED_PACK);
 rec[2]=OPEN_PACK;assert(!jacket_pack(s,coat[0]));rec[2]=CLOSED_PACK;
 current=s[0].ped;source_arm(0,s);run(0,0,1);assert(packs[0]==CLOSED_PACK&&packs[1]==OPEN_PACK);source_disarm(0,"test");
 current=s[0].ped;publish_pair(0,s,s+1,2);run(0,0,1);
 assert(packs[0]==CLOSED_PACK&&packs[1]==OPEN_PACK);
 def[1]=0;def[15]=rec[1]=rec[2]=OPEN_PACK;
 publish_pair(0,s,s+1,2);run(0,0,1);assert(packs[0]==OPEN_PACK);
 def[1]=1;def[15]=rec[1]=rec[2]=CLOSED_PACK;
 for(int active=1;active>=0;active--){
  current=s[active].ped;publish_pair(0,s+active,s+1-active,2-active);
  run(1,1,1);assert(packs[0]==OPEN_PACK);run(0,0,1);assert(packs[0]==CLOSED_PACK&&packs[1]==OPEN_PACK);run(0,1,0);run(1,0,0);
  for(int i=0;i<2;i++)s[i].main.part[64]=(struct Piece){pb[i],0xf8bb65be};
 }
 init(0);init(1);current=s[1].ped;
 coat[1]=0x47656280u;def[20]=rec[0]=coat[1];def[1]=0;
 s[1].main.part[64]=(struct Piece){coat[1],0xb82d0dba,(U64)entry,(U64)def};
 def[15]=rec[1]=rec[2]=OPEN_PACK;publish_pair(0,s+1,s,1);run(1,1,1);assert(packs[0]==OPEN_PACK);
 def[15]=rec[1]=rec[2]=0xEFE9E5E4u;publish_pair(0,s+1,s,1);run(1,1,1);assert(packs[0]==0xEFE9E5E4u&&packs[1]==OPEN_PACK);
 current=s[0].ped;publish_pair(0,s,s+1,2);run(1,1,1);assert(packs[0]==0xEFE9E5E4u);run(0,0,1);assert(packs[0]==OPEN_PACK);

 {U32 items[]={0xCF6B169Fu,0x3CB0712Cu,0xEBE5BBEEu,0xE11D3A03u,0x63EEBFA8u,0x8B1E35E0u,0xAB4AAD24u,0x376EB31Cu,0x5599FB5Bu,0x22887958u,0xA49208A6u,0x95C86B13u,0x0A366B46u,0xB6190F0Cu,0xF15DF5EAu,0x20BD8EB6u,0x3754F40Bu,0xC361C738u,0x5EEAFD66u,0xE6DBB01Bu,0xE4E69D15u,0x49ABD2E8u,0x63E05668u}; int slot=0;
 for(unsigned k=0;k<sizeof(items)/sizeof(items[0]);k++){
  pb[slot]=items[k];assert(armor_slot(pb[slot])==slot);
  run(slot,slot,1);run(slot,1-slot,0);
 }}
 {U32 items[]={0xAA9DECEFu,0xB0BA1D17u,0x4336720Cu,0x087FAA9Fu,0xCBA8F54Au,0x24FA27F3u,0x05A365A9u}; int slot=1;
 for(unsigned k=0;k<sizeof(items)/sizeof(items[0]);k++){
  pb[slot]=items[k];assert(armor_slot(pb[slot])==slot);
  run(slot,slot,1);run(slot,1-slot,0);
 }}

 // VISE: verify actor selection and remembered jacket through armor swaps.
 U32 variants[2][8]={{0x63EEBFA8,0x2A434C52,0xA51741F8,0xCF6B169F,0x3CB0712C,0x92501C6A,0x03FC7FC1,0xE11D3A03},
 {0xAA9DECEF,0x4F08B5C2,0x5C535057,0x39FC8BAA,0xAA9DECEF}};
 for(int i=1;i>=0;i--){
  current=s[i].ped;
  for(int k=0;k<(i?5:8);k++){
   pb[i]=variants[i][k];assert(armor_slot(pb[i])==i);
   run(i,i,1);run(i,1-i,0);
   s[i].main.part[64]=(struct Piece){pb[i],0xf8bb65be};
   publish_pair(0,s+i,s+1-i,2-i);assert(wardrobe[i].j==coat[i]);
  }
 }
 assert(armor_slot(0xC07229A3)<0&&armor_slot(0x6EF3077F)<0);
 current=s[0].ped;
 pb[0]=0xdeadbeef;run(0,0,0);pb[0]=0x63EEBFA8;pb[1]=0xAA9DECEF;
 ped[0][39]++;run(0,0,0);run(1,1,0);
 return 0;
}
