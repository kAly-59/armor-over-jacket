#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <assert.h>
#include <setjmp.h>
#define MS __attribute__((ms_abi))
typedef unsigned short W;
static jmp_buf session_exit;static int session_stopped;
static char logbuf[1048576],logfile[2048];
static void dedup_test_call(void);
static void source_test_call(void);
static unsigned dedup_pass,original_calls,error_value;
static unsigned used,opened,closed,mode,slept,alt_reads,primary_reads,sub,fast_calls,marker_calls,ref_reads,header_flip;
static unsigned (MS *pending)(void*);static void *pending_arg;
static unsigned MS GetModuleFileNameW(void*h,W*b,unsigned cap){assert(h);const char*s="C:\\mods\\ArmorOverJacket.dll";unsigned n=strlen(s);assert(n<cap);for(unsigned i=0;i<=n;i++)b[i]=(unsigned char)s[i];return n;}
static void*MS CreateFileW(const W*s,unsigned a,unsigned share,void*sa,unsigned m,unsigned attr,void*t){(void)share;(void)sa;(void)attr;(void)t;unsigned i=0;for(;s[i];i++)logfile[i]=(char)s[i];logfile[i]=0;assert(a==0x40000000&&m==2);opened++;return(void*)0x1234;}
static int MS WriteFile(void*f,const char*p,unsigned n,unsigned*written,void*o){(void)o;assert(f==(void*)0x1234&&used+n<sizeof logbuf);memcpy(logbuf+used,p,n);used+=n;logbuf[used]=0;*written=n;return 1;}
static int MS CloseHandle(void*h){assert(h==(void*)0x1234||h==(void*)0x44);closed++;return 1;}
static int MS DisableThreadLibraryCalls(void*h){return h!=0;}
static void*MS GetModuleHandleW(const W*s){if(s&&s[0]=='A')return (mode==6||(mode>=59&&slept>=255))?(void*)1:0;return mode==7?0:(void*)0x140000000ULL;}
static int MS GetModuleHandleExW(unsigned flags,const W*addr,void**out){assert(flags==5&&addr);*out=(void*)1;return 1;}
static void*MS CreateThread(void*a,uint64_t sz,unsigned(MS*fn)(void*),void*arg,unsigned fl,unsigned*id){assert(!a&&!sz&&!fl&&!id);pending=fn;pending_arg=arg;return(void*)0x44;}
static void MS Sleep(unsigned ms){assert(ms==500||ms==2000||ms==10);if(mode>=73&&mode<=75&&sub==0&&(slept==30||slept==45)){if(mode!=75||slept==45)source_test_call();if(mode!=75&&slept==45){dedup_pass=0;dedup_test_call();}}if((mode==81||mode==86)&&sub==0&&(slept==35||slept==55)){source_test_call();dedup_pass=0;dedup_test_call();}if(ms==500&&mode>=53&&slept==10&&sub==0&&!marker_calls){if(mode>=59)source_test_call();dedup_test_call();}if(ms==10){if(mode>=53&&slept==10&&sub==0){if(mode>=59)source_test_call();dedup_test_call();}marker_calls++;sub+=10;if(sub%50==0)fast_calls++;if(sub==500){sub=0;slept++;}}else {if(mode==72&&slept==250){source_test_call();for(unsigned k=0;k<130;k++){dedup_pass=0;dedup_test_call();}}slept++;}if(slept==(mode>=19?260:45)){session_stopped=1;longjmp(session_exit,1);}}
#define ROOT 0x160190000ULL
#define ROOT2 0x160191000ULL
#define CHILD 0x160192000ULL
#define EXEC 0x160193000ULL
#define GRAND 0x160194000ULL
static uint64_t MS VirtualQuery(const void*p,void*out,uint64_t n){
 uint64_t a=(uintptr_t)p;struct {uint64_t base,allocation;uint32_t allocationProtect;uint16_t partition,pad;uint64_t size;uint32_t state,protect,type,pad2;} m={0};
 if(mode<26||mode==29||mode==30||(a!=ROOT&&a!=ROOT2&&a!=CHILD&&a!=EXEC&&a!=GRAND))return 0;
 assert(n==sizeof m);m.base=a;m.allocation=a;m.size=4096;m.state=0x1000;m.protect=a==EXEC?0x20:4;memcpy(out,&m,sizeof m);return sizeof m;
}
#define QSEQ0 0x1601a0000ULL
#define QDATA0 0x1601a1000ULL
#define QSEQ1 0x1601a2000ULL
#define QDATA1 0x1601a3000ULL
#define PPOOL 0x1601a4000ULL
#define PGEN 0x1601a5000ULL
#define ODESC 0x1601a6000ULL
#define OREC 0x1601a7000ULL
#define ODEF 0x1601a8000ULL
#define BASE 0x140000000ULL
#define DSITE (BASE+0x02791fca)
#define DTARGET (BASE+0x02791bb0)
#define LSITE (BASE+0x02791de4)
#define LTARGET (BASE+0x01834be0)
#define LLIST (ODESC+0x78+0x2d8)
#define LBLOCK 0x1601ac000ULL
static unsigned native_disable,inside_disable;
static unsigned MS GetCurrentThreadId(void){return mode==69&&inside_disable?101:100;}
static void MS mock_disable(uint64_t list,unsigned index){assert(list==LLIST);assert(index<=2);native_disable++;error_value=321;}
static void layer_test_call(void){
 unsigned char*p=(void*)LSITE;int32_t d;memcpy(&d,p+1,4);assert(p[0]==0xe8);
 void(MS*fn)(uint64_t,unsigned)=(void*)(p+5+d);
 inside_disable=1;fn(LLIST,mode==68?2:0);inside_disable=0;
}
static void layer_test_setup(void){
 unsigned char *p=(void*)(LSITE&~15ULL);
 unsigned char b[]={0,0,0x89,0xda,0xe8,0xf7,0x2d,0x0a,0xff,0x48,0x83,0xc4,0x20,0x8b,0x8d,0xec};memcpy(p,b,16);
 unsigned char *page=mmap((void*)(LTARGET&~4095ULL),4096,7,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);assert(page!=MAP_FAILED);
 unsigned char *t=(void*)LTARGET;t[0]=0xff;t[1]=0x25;memset(t+2,0,4);uint64_t fn=(uintptr_t)mock_disable;memcpy(t+6,&fn,8);assert(mprotect(page,4096,5)==0);
}

#define SSITE (BASE+0x027769f9)
#define STARGET (BASE+0x027765c0)
#define BUILDER 0x1601a9000ULL
#define BROWS 0x1601aa000ULL
#define BOPS 0x1601ab000ULL
static unsigned native_j,native_a,source_ret;
static unsigned mock_profile(void){return mode==86?(slept>=25&&slept<45?82:slept>=45?83:65):mode==81?(slept>=25&&slept<45?78:slept>=45?76:65):mode;}
static unsigned mock_jacket(void){unsigned m=mock_profile();return m==77?0x2520B585:m==78?0xCE38AC7F:(m==79||m==82)?0x54763C5C:0x758B2DE7;}
static unsigned mock_armor(void){unsigned m=mock_profile();return m==78||m==79||m==82?0xAA9DECEF:0x63EEBFA8;}
static unsigned mock_root(void){unsigned m=mock_profile();return m==76||m==77?0x3D00FBCE:m==79||m==83||m==84||m==85?0xEF6B60A4:0x2ECA5F61;}
static unsigned mock_variant(void){unsigned m=mock_profile();return m==76?0x2970F125:m==77?0xF8199576:m==78?0x8520D178:m==79?0xCF7AFD91:m==82?0x434154FA:m>=83&&m<=85?0x0700DCBA:0xDAAA77F9;}
static unsigned mock_records(void){unsigned m=mock_profile();return m==76||(m>=83&&m<=85)?78:m==77||m==78?66:m==79?73:m==82?72:77;}
static unsigned mock_shirt(void){unsigned m=mock_profile();return m==77||m==78||m==79||m==82?0:0x467C46A1;}
static unsigned mock_pack(void){return mode==80?0xDEADBEEF:0x44E21C90;}

static unsigned char MS mock_source(uint64_t p,unsigned gender,unsigned item,unsigned pack,unsigned parent,unsigned char flags,uint64_t extra){
 assert(p==BUILDER&&gender==0&&pack==mock_pack()&&parent==mock_root()&&flags==1&&extra==0);
 assert(error_value==321);
 if(item==mock_jacket()){native_j++;error_value=111;return mode==62?0:1;}
 assert(item==mock_armor());native_a++;error_value=654;return 1;
}
static void source_test_setup(void){
 unsigned char *page=mmap((void*)(SSITE&~4095ULL),4096,7,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);assert(page!=MAP_FAILED);
 unsigned char*p=(void*)(SSITE&~7ULL);unsigned char b[]={0x28,0xe8,0xc2,0xfb,0xff,0xff,0x40,0x00};memcpy(p,b,8);
 unsigned char *target=(void*)STARGET;target[0]=0xff;target[1]=0x25;memset(target+2,0,4);uint64_t fn=(uintptr_t)mock_source;memcpy(target+6,&fn,8);
 assert(mprotect(page,4096,5)==0);
}
static void source_test_call(void){
 unsigned char *p=(void*)SSITE;int32_t d;memcpy(&d,p+1,4);
 assert(p[0]==0xe8);unsigned char(MS*fn)(uint64_t,unsigned,unsigned,unsigned,unsigned,unsigned char,uint64_t)=(void*)(p+5+d);
 error_value=321;source_ret=fn(BUILDER,0,mock_armor(),mock_pack(),mock_root(),1,0);assert(error_value==654);
 if(mode==64||mode==71){error_value=321;assert(fn(BUILDER,0,mock_armor(),mock_pack(),mock_root(),1,0)==(mode==64?2:1));}
}

static void*MS VirtualAlloc(void*p,uint64_t n,unsigned flags,unsigned prot){
 assert(flags==0x3000&&prot==4);if(mode==56)return 0;
 void*r=mmap(p,n,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);return r==MAP_FAILED?0:r;
}
static int MS VirtualProtect(void*p,uint64_t n,unsigned prot,unsigned*old){
 uintptr_t a=(uintptr_t)p;*old=0x20;
 return mprotect((void*)(a&~4095ULL),((a&4095)+n+4095)&~4095ULL,prot==0x40?7:prot==0x20?5:3)==0;
}
static int MS FlushInstructionCache(void*p,const void*a,uint64_t n){assert(p==(void*)-1&&a&&n);return 1;}
static unsigned MS GetLastError(void){return error_value;}
static void MS SetLastError(unsigned e){error_value=e;}
static void MS mock_dedup(uint64_t p){assert(p==ODESC+0x78);assert(error_value==321);original_calls++;if(mode>=65)layer_test_call();dedup_pass=1;error_value=654;}
static void dedup_test_call(void){
 if(mode==54||mode==56)return;
 unsigned char *p=(void*)DSITE;int32_t d;memcpy(&d,p+1,4);
 assert(p[0]==0xe8);void(MS*fn)(uint64_t)=(void*)(p+5+d);
 error_value=321;fn(ODESC+0x78);assert(error_value==654);
}
static void dedup_test_setup(void){
 unsigned char *page=mmap((void*)(DSITE&~4095ULL),4096,7,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);assert(page!=MAP_FAILED);
 unsigned char*p=(void*)(DSITE&~7ULL);unsigned char b[]={0xec,0x20,0xe8,0xe1,0xfb,0xff,0xff,0x48};memcpy(p,b,8);
 unsigned char *target=(void*)DTARGET;target[0]=0xff;target[1]=0x25;memset(target+2,0,4);uint64_t fn=(uintptr_t)mock_dedup;memcpy(target+6,&fn,8);
 if(mode>=59)layer_test_setup();
 assert(mprotect(page,4096,5)==0);
}

#define PED 0x160000000ULL
#define MODEL 0x160090000ULL
#define INDICES 0x160010000ULL
#define POOLS 0x160020000ULL
#define STORAGE 0x160030000ULL
#define OBJ (STORAGE+0x400)
#define BR 0x160040000ULL
#define AB 0x160041000ULL
#define BR2 0x160042000ULL
#define DEF_J 0x160050000ULL
#define DEF_A 0x160051000ULL
#define DEF_B 0x160052000ULL
#define REC_J 0x160060000ULL
#define REC_A 0x160061000ULL
#define REC_B 0x160062000ULL
static void rel(unsigned char*b,unsigned off,unsigned dest){uint32_t x=dest-(0x00FE83B0+off+7);memcpy(b+off+3,&x,4);}
static unsigned reads;
static int MS ReadProcessMemory(void*proc,const void*ptr,void*out,uint64_t n,uint64_t*got){reads++;
 assert(proc==(void*)-1);*got=0;uint64_t a=(uintptr_t)ptr,r=a-BASE,v=0;uint32_t w=0;uint16_t h=0;
 if(mode>=33&&r>=0x100000&&r+n<=0x120000){
  static unsigned char code[0x20000];static int initialized;
  if(!initialized){
   memset(code,0x90,sizeof code);
   const unsigned char direct[]={0x48,0x89,0x81,0x38,3,0,0,0xc7,0x81,0x34,3,0,0,0,0,0,0,0xff,0x81,0x30,3,0,0,0x8b,0x81,0x34,3,0,0,0x48,0x89,0x84,0x24,0x38,3,0,0,0xc3};
   const unsigned char alias[]={0x49,0x89,0x84,0x24,0x70,2,0,0,0xc7,0x83,0x6c,2,0,0,0,0,0,0,0xc3};
   if(mode!=34){memcpy(code+0x20,direct,sizeof direct);memcpy(code+0xfffc,alias,sizeof alias);}initialized=1;
  }
  if(mode==35&&r>=0x10fff8&&n>0x8000)return 0;
  memcpy(out,code+(r-0x100000),n);if(mode==37&&r==0x100020&&n==7)((unsigned char*)out)[0]^=1;*got=n;return 1;
 }
 if(mode>=65&&a==OREC&&(n==mock_records()*24||n==(mock_records()-1)*24)){
  memset(out,0,n);unsigned char*q=out;
  unsigned ids[]={mock_jacket(),mock_armor(),mock_shirt()},cats[]={0xB82D0DBA,0xF8BB65BE,mock_shirt()?0xB7174333:0};
  unsigned start=dedup_pass&&native_disable?1:0;
  for(unsigned i=start;i<3;i++){memcpy(q+(i-start)*24,&ids[i],4);memcpy(q+(i-start)*24+12,&cats[i],4);}*got=n;return 1;
 }
 unsigned char bytes[512]={0};assert(n<=sizeof bytes);
 if(a>=BR2&&a<BR2+120)a=BR+a-BR2;
 if(mode==7)return 0;
 int phase=mode==15?(slept<23?1:0):slept<10?0:slept<23?1:0;
 if(mode==8&&slept<12&&r==0x0AB56E38)return 0;
 if(mode==9&&slept>=10&&slept<16&&a==OBJ+0x160)return 0;
 if(r==0&&n==64){bytes[0]='M';bytes[1]='Z';bytes[60]=0x80;}
 else if(r==0x80&&n==88){uint32_t stamp=1794606036,sz=0x10000000;bytes[0]='P';bytes[1]='E';bytes[4]=0x64;bytes[5]=0x86;memcpy(bytes+8,&stamp,4);bytes[24]=0x0b;bytes[25]=2;memcpy(bytes+80,&sz,4);if(mode>=33){bytes[6]=mode==36?2:1;bytes[20]=0xf0;}}
 else if(mode>=33&&r==0x104&&n==36){if(mode==38)return 0;w=4;memcpy(bytes,&w,4);w=0x130000;memcpy(bytes+28,&w,4);w=24;memcpy(bytes+32,&w,4);}
 else if(mode>=33&&(r==0x188||r==0x1b0)&&n==40){w=0x20000;memcpy(bytes+8,&w,4);w=0x100000;memcpy(bytes+12,&w,4);w=0x20000000;memcpy(bytes+36,&w,4);}
 else if(mode>=33&&r>=0x130000&&r+n<=0x130018&&n==12){uint32_t t[2][3]={{0x100000,0x100100,0x140000},{0x10fff0,0x110040,0x140100}};memcpy(bytes,t[(r-0x130000)/12],12);}
 else if(mode>=43&&r==0x0399977a&&n==25){unsigned char s[]={0x48,0x81,0xc1,0x30,0x03,0x00,0x00,0x8b,0x96,0x44,0x03,0x00,0x00,0x8b,0x86,0x34,0x03,0x00,0x00,0x4c,0x8b,0x86,0x48,0x03,0x00};memcpy(bytes,s,sizeof s);}
 else if(mode>=43&&r==0x03999b5d&&n==7){unsigned char s[]={0x49,0x69,0xd4,0x60,0x01,0x00,0x00};memcpy(bytes,s,sizeof s);}
 else if(mode>=43&&r==0x03999d01&&n==22){unsigned char s[]={0x49,0x89,0xf8,0x49,0x8d,0x4d,0x60,0x48,0x8d,0x94,0x24,0xb0,0x00,0x00,0x00,0x49,0xc1,0xe0,0x02,0xc5,0xf8,0x77};memcpy(bytes,s,sizeof s);if(mode==47)bytes[0]^=1;}
 else if(mode>=43&&r==0x02778753&&n==13){unsigned char s[]={0x21,0xd0,0x4c,0x8b,0x1d,0x94,0xd3,0x11,0x05,0x48,0x6b,0xd0,0x38};memcpy(bytes,s,sizeof s);}
 else if(mode>=43&&r==0x04ecce30&&n==28){unsigned char s[]={0x8b,0x0d,0xa6,0x8c,0x9c,0x02,0x48,0x8b,0x05,0xab,0x8c,0x9c,0x02,0x41,0x89,0xca,0x44,0x8d,0x49,0x01,0x45,0x21,0xc2,0x46,0x8b,0x14,0x90,0x45};memcpy(bytes,s,sizeof s);if(mode==48)bytes[0]^=1;}
 else if(mode>=43&&r==0x04ec7876&&n==28){unsigned char s[]={0x8b,0x0d,0x80,0x1e,0x9d,0x02,0x48,0x8b,0x05,0x85,0x1e,0x9d,0x02,0x41,0x89,0xca,0x44,0x8d,0x49,0x01,0x45,0x21,0xc2,0x46,0x8b,0x14,0x90,0x45};memcpy(bytes,s,sizeof s);}
 else if(mode>=59&&r==0x02791dd7&&n==22){unsigned char sig[]={0x48,0x83,0xec,0x20,0x48,0x8b,0x8d,0xc0,0x5f,0x00,0x00,0x89,0xda,0xe8,0xf7,0x2d,0x0a,0xff,0x48,0x83,0xc4,0x20};memcpy(bytes,sig,sizeof sig);if(mode==70&&0==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x01834be0&&n==25){unsigned char sig[]={0x56,0x48,0x83,0xec,0x20,0x89,0xd0,0x41,0x89,0xd1,0x48,0x89,0xce,0xc1,0xe8,0x04,0x41,0x83,0xe1,0x0f,0x4c,0x8b,0x44,0xc1,0x08};memcpy(bytes,sig,sizeof sig);if(mode==70&&1==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x01834c02&&n==10){unsigned char sig[]={0x4f,0x8d,0x04,0xc8,0x0c,0x01,0x41,0x88,0x40,0x02};memcpy(bytes,sig,sizeof sig);if(mode==70&&2==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x02791c65&&n==20){unsigned char sig[]={0x48,0x89,0xd8,0x89,0xd9,0x48,0xc1,0xe8,0x04,0x83,0xe1,0x0f,0x48,0x8b,0x84,0xc6,0xe0,0x02,0x00,0x00};memcpy(bytes,sig,sizeof sig);if(mode==70&&3==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x02791c7b&&n==15){unsigned char sig[]={0x80,0x3c,0xd0,0x04,0x0f,0x85,0xe4,0x01,0x00,0x00,0xf6,0x44,0xc8,0x02,0x01};memcpy(bytes,sig,sizeof sig);if(mode==70&&4==0)bytes[0]^=1;}

 else if(mode>=59&&a==(LSITE&~15ULL)&&n==16){memcpy(bytes,(void*)a,16);}
 else if(mode>=65&&a==LLIST&&n==4){w=3;memcpy(bytes,&w,4);}
 else if(mode>=65&&a==LLIST+4&&n==4){w=16;memcpy(bytes,&w,4);}
 else if(mode>=65&&a==LLIST+8&&n==8){v=LBLOCK;memcpy(bytes,&v,8);}
 else if(mode>=65&&a>=LBLOCK&&a<LBLOCK+24&&n==8){
  bytes[0]=4;unsigned i=(a-LBLOCK)/8;w=i==0?mock_jacket():i==1?mock_armor():0x12345678;memcpy(bytes+4,&w,4);
  if(mode==67&&i==1)bytes[2]=1;
 }
 else if(mode>=65&&a==ODESC+0x178&&n==12){w=mode==66?0xDEADBEEF:mock_root();memcpy(bytes,&w,4);w=mock_variant();memcpy(bytes+4,&w,4);w=0xFF0F0403;memcpy(bytes+8,&w,4);}
 else if(mode>=65&&a==ODESC+0x18c&&n==12){w=mock_records()-(dedup_pass&&native_disable?1:0);memcpy(bytes,&w,4);v=OREC;memcpy(bytes+4,&v,8);}
 else if(mode>=59&&r==0x027769df&&n==34){unsigned char sig[]={0x48,0x89,0xf9,0x89,0xda,0x41,0x89,0xe8,0x44,0x89,0x6c,0x24,0x20,0x48,0xc7,0x44,0x24,0x30,0x00,0x00,0x00,0x00,0x88,0x44,0x24,0x28,0xe8,0xc2,0xfb,0xff,0xff,0x40,0x00,0xc6};memcpy(bytes,sig,sizeof sig);if(mode==63&&0==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x027765c0&&n==17){unsigned char sig[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x56,0x57,0x53,0x48,0x83,0xec,0x48,0x48};memcpy(bytes,sig,sizeof sig);if(mode==63&&1==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x02776702&&n==18){unsigned char sig[]={0x41,0x89,0x7c,0xdd,0x04,0x66,0x41,0xc7,0x44,0xdd,0x00,0x04,0x00,0x45,0x88,0x64,0xdd,0x02};memcpy(bytes,sig,sizeof sig);if(mode==63&&2==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x02776755&&n==15){unsigned char sig[]={0x4c,0x8b,0x75,0xf8,0x8d,0x4e,0x01,0x49,0x8b,0x46,0x08,0x41,0x89,0x4e,0x04};memcpy(bytes,sig,sizeof sig);if(mode==63&&3==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x02776982&&n==9){unsigned char sig[]={0x74,0x07,0x89,0x6f,0x30,0x44,0x89,0x6f,0x34};memcpy(bytes,sig,sizeof sig);if(mode==63&&4==0)bytes[0]^=1;}
 else if(mode>=59&&r==0x02775756&&n==13){unsigned char sig[]={0xb8,0x00,0x01,0x00,0x00,0x41,0x89,0x45,0xe0,0x49,0x89,0x4d,0xf8};memcpy(bytes,sig,sizeof sig);if(mode==63&&5==0)bytes[0]^=1;}

 else if(mode>=59&&a==(SSITE&~7ULL)&&n==8){memcpy(bytes,(void*)a,8);}
 else if(mode>=59&&a==BUILDER&&n==64){w=256;memcpy(bytes,&w,4);memcpy(bytes+0x20,&w,4);w=mode==60?255:mock_records()-2;memcpy(bytes+4,&w,4);memcpy(bytes+0x24,&w,4);v=BROWS;memcpy(bytes+8,&v,8);v=BOPS;memcpy(bytes+0x28,&v,8);w=mode==61?0:mock_variant();memcpy(bytes+0x30,&w,4);w=mock_root();memcpy(bytes+0x34,&w,4);}
 else if(mode==71&&native_j&&a==BROWS+24&&n==24){w=0x758b2de7;memcpy(bytes,&w,4);w=0xb82d0dba;memcpy(bytes+12,&w,4);}
 else if(mode>=59&&a>=BROWS&&a<BROWS+256*24&&n==24){if(a==BROWS+24&&(mock_profile()==83||mock_profile()==85)){w=mock_profile()==85?0x12345678:mock_jacket();memcpy(bytes,&w,4);w=0xB82D0DBA;memcpy(bytes+12,&w,4);}else if(a==BROWS){w=mock_shirt();memcpy(bytes,&w,4);w=mock_shirt()?0xb7174333:0;memcpy(bytes+12,&w,4);}}
 else if(mode>=53&&r==0x02791fc6&&n==19){unsigned char sig[]={0x48,0x83,0xec,0x20,0xe8,0xe1,0xfb,0xff,0xff,0x48,0x83,0xc4,0x20,0x8a,0x9e,0x08,0x01,0x00,0x00};memcpy(bytes,sig,sizeof sig);if(mode==54&&0==0)bytes[0]^=1;}
 else if(mode>=53&&r==0x02791bb0&&n==17){unsigned char sig[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x56,0x57,0x53,0xb8,0x88,0x60,0x00,0x00};memcpy(bytes,sig,sizeof sig);if(mode==54&&1==0)bytes[0]^=1;}
 else if(mode>=53&&r==0x02791cc5&&n==22){unsigned char sig[]={0x8b,0x96,0x14,0x01,0x00,0x00,0x48,0x85,0xd2,0x0f,0x84,0x95,0x01,0x00,0x00,0x48,0x8b,0x86,0x18,0x01,0x00,0x00};memcpy(bytes,sig,sizeof sig);if(mode==54&&2==0)bytes[0]^=1;}
 else if(mode>=53&&r==0x02791f34&&n==14){unsigned char sig[]={0x8b,0x86,0x14,0x01,0x00,0x00,0xff,0xc8,0x89,0x86,0x14,0x01,0x00,0x00};memcpy(bytes,sig,sizeof sig);if(mode==54&&3==0)bytes[0]^=1;}
 else if(mode>=53&&r==0x02795d45&&n==19){unsigned char sig[]={0x48,0x89,0xd9,0x48,0x89,0xfa,0xe8,0xb0,0x06,0xfe,0xff,0x48,0x89,0xd9,0xe8,0x48,0xc2,0xff,0xff};memcpy(bytes,sig,sizeof sig);if(mode==54&&4==0)bytes[0]^=1;}
 else if(mode>=53&&r==0x02776400&&n==19){unsigned char sig[]={0x8b,0x42,0x08,0x89,0x81,0x08,0x01,0x00,0x00,0x48,0x8b,0x02,0x48,0x89,0x81,0x00,0x01,0x00,0x00};memcpy(bytes,sig,sizeof sig);if(mode==54&&5==0)bytes[0]^=1;}

 else if(mode>=53&&a==(DSITE&~7ULL)&&n==8){memcpy(bytes,(void*)a,8);}
 else if(mode>=53&&a==ODESC+0x178&&n==12){w=0x63EEBFA8;memcpy(bytes,&w,4);w=0xDAAA77F9;memcpy(bytes+4,&w,4);w=0xFF0F0403;memcpy(bytes+8,&w,4);}
 else if(mode>=53&&a==ODESC+0x18c&&n==12){w=mode==55?257:((dedup_pass&&mode!=57)||mode==58?1:2);memcpy(bytes,&w,4);v=OREC;memcpy(bytes+4,&v,8);}
 else if(mode>=53&&a==OREC&&(n==48||n==24)){for(unsigned i=0;i<n/24;i++){int j=(dedup_pass&&mode!=57)||mode==58?1:i;w=j?0x63EEBFA8:0x758B2DE7;memcpy(bytes+i*24,&w,4);w=j?0xF8BB65BE:0xB82D0DBA;memcpy(bytes+i*24+12,&w,4);}}
 else if(mode>=49&&r==0x039997c2&&n==7){unsigned char s[]={0x41,0x8b,0x85,0x8c,0x01,0x00,0x00};memcpy(bytes,s,sizeof s);if(mode==52)bytes[0]^=1;}
 else if(mode>=49&&r==0x039997d5&&n==21){unsigned char s[]={0x45,0x8b,0xb5,0x74,0x02,0x00,0x00,0x49,0x8b,0x9d,0x90,0x01,0x00,0x00,0x49,0x8b,0xad,0x78,0x02,0x00,0x00};memcpy(bytes,s,sizeof s);}
 else if(mode>=49&&r==0x02778784&&n==15){unsigned char s[]={0x49,0x89,0x7c,0x13,0x18,0x4d,0x89,0x4c,0x13,0x20,0x49,0x89,0x74,0x13,0x28};memcpy(bytes,s,sizeof s);}
 else if(mode>=49&&r==0x0399981d&&n==12){unsigned char s[]={0x8b,0x03,0x4c,0x89,0xf9,0x49,0x89,0xed,0x41,0x39,0x45,0x50};memcpy(bytes,s,sizeof s);}
 else if(mode>=49&&(a==ODESC+0x18c||a==ODESC+0x274)&&n==12){w=mode==50?257:2;memcpy(bytes,&w,4);v=a==ODESC+0x18c?OREC:ODEF;memcpy(bytes+4,&v,8);}
 else if(mode>=49&&(a==OREC||a==OREC+24)&&n==24){w=a==OREC?0x758B2DE7:0x63EEBFA8;memcpy(bytes,&w,4);w=a==OREC?0xB82D0DBA:0xF8BB65BE;memcpy(bytes+12,&w,4);w=0x63EEBFA8;memcpy(bytes+16,&w,4);if(mode==51&&a==OREC){static unsigned v;bytes[20]=++v%2;}}
 else if(mode>=49&&(a==ODEF||a==ODEF+128)&&n==128){w=a==ODEF?0x758B2DE7:0x63EEBFA8;memcpy(bytes+0x50,&w,4);w=a==ODEF?0xB82D0DBA:0xF8BB65BE;memcpy(bytes+0x54,&w,4);}
 else if(r==0x05172940&&n==32){unsigned char sig[]={0xC5,0xF8,0x57,0xC0,0x48,0x89,0xCA,0xC5,0xF8,0x11,0x01,0x48,0x8B,0x0D,0xE6,0x44,0x9E,0x05,0x48,0x85,0xC9,0x74,0x0B,0x41,0xB8,2,0,0,0,0xE9,0xBE,0x3B,0x13,0xFB};memcpy(bytes,sig,n);if(mode==5)bytes[0]^=1;}
 else if(r==0x05172940){unsigned char sig[]={0xC5,0xF8,0x57,0xC0,0x48,0x89,0xCA,0xC5,0xF8,0x11,0x01,0x48,0x8B,0x0D,0xE6,0x44,0x9E,0x05,0x48,0x85,0xC9,0x74,0x0B,0x41,0xB8,2,0,0,0,0xE9,0xBE,0x3B,0x13,0xFB};memcpy(bytes,sig,sizeof sig);if(mode==5)bytes[0]^=1;}
 else if(r==0x00FE83B0){unsigned char x[]={0x89,0xC8,0x25,0,0,0x3E,0,0x3D,0,0,6,0,0x75,0x3a,0x81,0xe1,0xff,0xff,1,0,0x0f,0xaf,0x0d,0,0,0,0,0x48,0x8b,5,0,0,0,0,0x83,0xc1,0x12,0x0f,0xb7,0x04,0x48,0x48,0x3d,0xff,0xff,0,0,0x74,0x12,0x48,0x8b,0x0d,0,0,0,0,0x48,0x0f,0xaf,0x81,0x28,1,0,0,0x48,0x03,0x81,0x20,1,0,0,0xc3};memcpy(bytes,x,sizeof x);rel(bytes,20,0x0ABBEECC);rel(bytes,27,0x0ABBEED8);rel(bytes,49,0x0ABBEEE8);}
 else if(r==0x0AB56E38){v=PED;memcpy(bytes,&v,8);}
 else if(a==PED+0x30){bytes[0]=3;}
 else if(mode<=2&&(a==PED+0x130||(mode==2&&a==PED+0x230)))bytes[0]=3;
 else if(mode<=2&&(a==PED+0x19c||a==PED+0x29c)){w=0x60002;memcpy(bytes,&w,4);}
 else if(mode<=2&&(a==PED+0x120||a==PED+0x220)){v=MODEL+4096;memcpy(bytes,&v,8);}
 else if(mode<=2&&a>=MODEL&&a<MODEL+8192&&a!=MODEL+0x264){
  int lucia=(a>=MODEL+4096)^(mode==1);unsigned id=lucia?0x257e5bac:0x2fe5af54;
  unsigned vals[]={id,id,id};
  switch((a-MODEL)%4096){
   case 0x110:case 0x218:break;
   case 0x170:vals[0]=lucia?0x2b161c68:0xff31a8c6;vals[1]=lucia?0x072b3ff4:0xd058819f;break;
   case 0x25c:vals[0]=lucia?0x080b4e9b:0x1f1bec15;break;
   case 0x264:vals[0]=0xf6a70676;break;
   default:return 0;
  }
  assert(n<=12);memcpy(bytes,vals,n);
 }
 else if(a==INDICES+2*(154+0x12)){h=2;memcpy(bytes,&h,2);}
 else if(a==OBJ+0x560){w=2;memcpy(bytes,&w,4);}
 else if(a==OBJ+0x568){v=BR;memcpy(bytes,&v,8);}
 else if(a==PED+0x9c){w=(mode==81||mode==86)&&slept>=25&&slept<45?0x460001:0x60001;memcpy(bytes,&w,4);}
 else if(a==PED+0x20){v=MODEL;memcpy(bytes,&v,8);}
 else if(a==PED+0x28){v=0x160150000ULL;memcpy(bytes,&v,8);}
 else if(a==MODEL+0x264){w=(((mode==10||mode==24)&&slept>=12)||(mode==73&&slept>=25&&slept<35)||(mode==75&&slept<25))?0x12345678:0xF6A70676;memcpy(bytes,&w,4);}
 else if(r==0x0ABBEECC){w=77;memcpy(bytes,&w,4);}
 else if(r==0x0ABBEED8){v=INDICES;memcpy(bytes,&v,8);}
 else if(r==0x0ABBEEE8){v=POOLS;memcpy(bytes,&v,8);}
 else if(a==INDICES+2*(77+0x12)){h=1;memcpy(bytes,&h,2);}
 else if(a==POOLS+0x120){v=STORAGE;memcpy(bytes,&v,8);}
 else if(a==POOLS+0x128){v=0x400;memcpy(bytes,&v,8);}
 else if(a==OBJ+0x160&&n==4){primary_reads++;w=mode==4?257:mode==14&&phase?3:2;if(mode==20&&slept==10&&sub==50)w=0;if(mode==25&&slept==10&&sub==50)w=129;memcpy(bytes,&w,4);}
 else if(a==OBJ+0x168&&n==8){v=mode==19&&phase?BR2:BR;if(mode==22&&slept==10&&sub==50){static unsigned t;if(++t%2==0)v=BR2;}memcpy(bytes,&v,8);}
 else if(a==OBJ+0x98&&n==4){if(mode==3)return 0;w=mode==2?257:mode==11?0:2;memcpy(bytes,&w,4);}
 else if(a==OBJ+0xa0&&n==8){v=(mode==12&&((primary_reads/2)&1))?0:AB;memcpy(bytes,&v,8);}
 else if(mode>=43&&(a==OBJ+0x330||a==OBJ+0x340)&&n==16){
  w=mode==44?1:2;memcpy(bytes,&w,4);w=mode==44?2:1;memcpy(bytes+4,&w,4);v=a==OBJ+0x330?ROOT:ROOT2;memcpy(bytes+8,&v,8);
 }
 else if(mode>=43&&(a==ROOT||a==ROOT2)&&n==352){
  w=0x758B2DE7;memcpy(bytes+0x60,&w,4);w=64;memcpy(bytes+0x58,&w,4);w=a==ROOT?0:1;memcpy(bytes+0x5c,&w,4);
 }
 else if(mode>=43&&(r==0x07895ad8||r==0x078996f8)&&n==32){
  w=4;memcpy(bytes,&w,4);w=slept>=10?1:0;memcpy(bytes+8,&w,4);if(r==0x078996f8)memcpy(bytes+4,&w,4);
  v=r==0x07895ad8?QSEQ0:QSEQ1;memcpy(bytes+16,&v,8);v=r==0x07895ad8?QDATA0:QDATA1;memcpy(bytes+24,&v,8);
 }
 else if(mode>=43&&(a==QSEQ0||a==QSEQ1)&&n==4){w=a==QSEQ0?1:4;if(mode==45){static unsigned v;w=++v%2?1:0;}memcpy(bytes,&w,4);}
 else if(mode>=43&&((a==QDATA0&&n==56)||(a==QDATA1&&n==16))){
  w=mode==46?0x12345678:0x00460000;memcpy(bytes,&w,4);w=a==QDATA0?0x63EEBFA8:0x758B2DE7;memcpy(bytes+8,&w,4);
  if(a==QDATA0){v=mode==46?PED+8:PED;memcpy(bytes+0x28,&v,8);if(mode>=49){v=ODESC;memcpy(bytes+0x18,&v,8);}}
 }
 else if(mode>=43&&r==0x0ABBE7d8&&n==8){v=PPOOL;memcpy(bytes,&v,8);}
 else if(mode>=43&&a==PPOOL&&n==8){v=PED;memcpy(bytes,&v,8);}
 else if(mode>=43&&a==PPOOL+8&&n==4){w=0x1000;memcpy(bytes,&w,4);}
 else if(mode>=43&&a==PPOOL+0x28&&n==8){v=PGEN;memcpy(bytes,&v,8);}
 else if(mode>=43&&(a==PPOOL+0x30||a==PGEN)&&n==4){w=0x20000;memcpy(bytes,&w,4);}
 else if(a==OBJ+0x330&&n==16){
  w=mode==23?fast_calls:mode==30?marker_calls:phase;memcpy(bytes,&w,4);
  if(mode>=26&&mode!=30){
   int pending=slept==10&&sub>=10&&sub<=40;w=pending?2:0;if(mode==28&&header_flip){w=0xAABBCCDD;header_flip=0;}memcpy(bytes+4,&w,4);
   v=phase||pending?ROOT2:ROOT;memcpy(bytes+8,&v,8);
  }
 }
 else if(mode>=41&&a==OBJ+0x340&&n==16){w=phase+1;memcpy(bytes,&w,4);v=ROOT2;memcpy(bytes+8,&v,8);}
 else if(mode>=41&&n==128&&((a>=ROOT&&a<ROOT+768)||(a>=ROOT2&&a<ROOT2+768))){
  uint64_t base=a>=ROOT2?ROOT2:ROOT;unsigned off=a-base;
  if(off==0){w=0x80;memcpy(bytes+0x60,&w,4);w=0x44e21c90;memcpy(bytes+0x64,&w,4);}
  if(off==128){w=base==ROOT2?0x63EEBFA8:0x758B2DE7;memcpy(bytes+8,&w,4);w=0x44e21c90;memcpy(bytes+12,&w,4);}
  if(mode==42&&off==256)return 0;
 }
 else if(mode>=26&&n==256&&(a==ROOT||a==ROOT2||a==CHILD||a==GRAND)){
  uint64_t q[]={CHILD,CHILD,a,EXEC,DEF_J,0,0,0};if(a!=CHILD&&a!=GRAND)memcpy(bytes,q,sizeof q);
  if(mode>=39){memset(bytes,0,sizeof bytes);if(a==ROOT||a==ROOT2){v=CHILD;memcpy(bytes+0x68,&v,8);memcpy(bytes+0x78,&v,8);}if(a==CHILD){v=GRAND;memcpy(bytes+0x80,&v,8);}if(a==GRAND){v=ROOT;memcpy(bytes+0x90,&v,8);}}
  w=a==ROOT?0x758B2DE7:0x63EEBFA8;memcpy(bytes+64,&w,4);w=a==ROOT?0xB82D0DBA:0xF8BB65BE;memcpy(bytes+68,&w,4);
  if(mode==40&&a==CHILD&&++ref_reads%3==0)bytes[120]^=1;
  if(mode==27&&a==ROOT)bytes[80]=++ref_reads&1;
  if(mode==32&&a==ROOT&&++ref_reads==3)bytes[80]=1;
  if(mode==28&&a==ROOT2&&slept==10&&sub==10)header_flip=1;
 }
 else if(a==BR&&(n==80||n==120||n==40)){
  if(mode==21&&slept==10&&sub==50)return 0;
  for(unsigned i=0;i<n/40;i++){v=i==0?DEF_B:i==1?(mode==14?DEF_J:phase?DEF_A:DEF_J):DEF_A;memcpy(bytes+i*40,&v,8);v=v==DEF_B?REC_B:v==DEF_A?REC_A:REC_J;memcpy(bytes+i*40+8,&v,8);}
 }
 else if(a==BR||a==AB||a==BR+0x28||a==AB+0x28||a==BR+0x50){
  int basepart=a==BR||a==AB;
  v=basepart?DEF_B:(a==BR||a==BR+0x28||mode==1)&&phase?DEF_A:DEF_J;
  if(mode==14&&a==BR+0x28)v=DEF_J;
  if(mode==14&&a==BR+0x50)v=DEF_A;
  memcpy(bytes,&v,8);
  if(n>=16){v=v==DEF_B?REC_B:v==DEF_A?REC_A:REC_J;memcpy(bytes+8,&v,8);}
 }
 else if(a==BR+8||a==AB+8||a==BR+0x30||a==AB+0x30||a==BR+0x58){v=a==BR+8||a==AB+8?REC_B:(a==BR+0x30||mode==1)&&phase?REC_A:REC_J;if(mode==14&&a==BR+0x30)v=REC_J;if(mode==14&&a==BR+0x58)v=REC_A;memcpy(bytes,&v,8);}
 else if(a==DEF_J+0x50||a==DEF_A+0x50||a==DEF_B+0x50){w=a==DEF_J+0x50?(mode==74&&slept>=25&&slept<35?0x12345678:mock_jacket()):a==DEF_A+0x50?mock_armor():mode>=59?(mock_shirt()?mock_shirt():0x80):0x80;memcpy(bytes,&w,4);w=a==DEF_J+0x50?(mode==14?0x690FFEE0:0xB82D0DBA):a==DEF_A+0x50?0xF8BB65BE:mode>=59&&mock_shirt()?0xB7174333:0x34596CE1;memcpy(bytes+4,&w,4);}
 else if(a==DEF_J||a==DEF_A||a==DEF_B||a==REC_J||a==REC_A||a==REC_B){bytes[0]=0x42;}
 else if(mode>=16&&r==0x01A67930&&n==128){unsigned char sig[]={0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x28,0x44,0x89,0xc0,0x44,0x89,0xc5,0x89,0x11,0x44,0x89,0x49,0x04,0x66,0xc7,0x41,0x09,0x00,0x03,0x48,0x89,0xce,0xc6,0x41,0x0b,0xff,0x44,0x89,0xcf,0x89,0xd3,0xc0,0xe0,0x04,0x40,0x80,0xe5,0x0f,0xfe,0xc0,0x88,0x41,0x08,0x89,0xe9,0xe8,0x57,0x00,0x3e,0x02,0x84,0xc0,0x75,0x2d,0x89,0xe9,0x89,0xda,0xe8,0x0a,0xff,0xff,0xff,0x84,0xc0,0x74,0x20,0x85,0xff,0x75,0x0c,0xbf,0x90,0x1c,0xe2,0x44,0xc7,0x46,0x04,0x90,0x1c,0xe2,0x44,0x89,0xe9,0x89,0xda,0x41,0x89,0xf8,0xe8,0xaa,0xff,0x3d,0x02,0x84,0xc0,0x75,0x08,0x48,0x89,0xf1,0xe8,0x7e,0x0e,0x78,0x03,0x48,0x89,0xf1,0xe8,0xc6,0x94,0xd3,0xfe,0x48,0x89,0xf0,0x48,0x83,0xc4};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x01A679B0&&n==6){unsigned char sig[]={0x28,0x5b,0x5d,0x5f,0x5e,0xc3};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x02F800E0&&n==68){unsigned char sig[]={0x41,0x57,0x41,0x56,0x56,0x57,0x55,0x53,0x48,0x81,0xec,0x58,0x01,0x00,0x00,0x48,0x8b,0x41,0x20,0x48,0x89,0xcf,0x4c,0x89,0xce,0x44,0x89,0xc3,0x89,0xd5,0x44,0x8b,0xb0,0x64,0x02,0x00,0x00,0x44,0x89,0xf1,0xe8,0xd3,0xd8,0xf2,0x01,0x34,0x01,0x4c,0x8d,0x7c,0x24,0x34,0x89,0xea,0x41,0x89,0xd9,0x4c,0x89,0xf9,0x41,0x89,0xc0,0xe8,0x0c,0x78,0xae,0xfe};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x04EAD9E0&&n==33){unsigned char sig[]={0x48,0x83,0xec,0x28,0xe8,0x07,0x00,0x00,0x00,0x34,0x01,0x48,0x83,0xc4,0x28,0xc3,0x85,0xc9,0x0f,0x95,0xc2,0x81,0xf9,0x76,0x06,0xa7,0xf6,0x0f,0x95,0xc0,0x20,0xd0,0xc3};memcpy(bytes,sig,sizeof sig);}
 
 else if(mode>=16&&r==0x00065FB0&&n==22){unsigned char sig[]={0x0f,0xb6,0xc1,0x48,0x8d,0x0c,0x40,0xc1,0xe1,0x04,0x48,0x03,0x0d,0xff,0x06,0xaf,0x0a,0xe9,0x9a,0xe4,0xdb,0x03};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x03E24460&&n==128){unsigned char sig[]={0x56,0x57,0x53,0x80,0x79,0x28,0x01,0x0f,0x85,0xb1,0x00,0x00,0x00,0x8b,0x41,0x18,0x48,0x85,0xc0,0x74,0x70,0x41,0x89,0xd1,0x4c,0x8b,0x41,0x20,0x41,0x89,0xd2,0x44,0x8d,0x58,0xff,0x41,0x80,0xe1,0x7f,0x41,0xc1,0xea,0x07,0xc4,0xc1,0x79,0x6e,0xc1,0xc4,0xe2,0x79,0x78,0xc0,0x45,0x21,0xda,0x49,0x69,0xf2,0xd0,0x00,0x00,0x00,0xc4,0xc1,0x79,0x6f,0x0c,0x30,0xc5,0xf1,0x74,0xd0,0xc5,0x79,0xd7,0xca,0x45,0x85,0xc9,0x74,0x20,0x4c,0x01,0xc6,0x41,0x0f,0xb7,0xf9,0x48,0x83,0xc6,0x10,0xf3,0x44,0x0f,0xbc,0xcf,0x4b,0x8d,0x1c,0x49,0x39,0x14,0x9e,0x74,0x6d,0xc4,0xe2,0x40,0xf3,0xcf,0x75,0xeb,0xc4,0xe2,0x71,0x08,0xc9,0xc5,0x79,0xd7,0xc9,0x45,0x85,0xc9,0x75,0x09};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x03E244E0&&n==128){unsigned char sig[]={0x41,0xff,0xc2,0xeb,0xb0,0x4c,0x8b,0x41,0x20,0x41,0x89,0xc1,0x41,0xc1,0xe1,0x04,0x44,0x89,0xca,0x25,0xff,0xff,0xff,0x0f,0x41,0x83,0xe1,0x0f,0xc1,0xea,0x04,0x48,0x69,0xc0,0xd0,0x00,0x00,0x00,0x41,0xc1,0xe1,0x02,0x48,0x69,0xd2,0xd0,0x00,0x00,0x00,0x47,0x8d,0x0c,0x49,0x4e,0x8d,0x14,0x0a,0x49,0x39,0xc2,0x75,0x04,0x31,0xc0,0xeb,0x12,0x4a,0x8d,0x44,0x0a,0x10,0x41,0x8b,0x44,0x00,0x04,0x48,0x6b,0xc0,0x58,0x48,0x03,0x41,0x10,0x5b,0x5f,0x5e,0xc3,0x41,0xc1,0xe2,0x04,0x45,0x09,0xd1,0x41,0x83,0xf9,0xff,0x74,0xa4,0x89,0xc2,0xc1,0xe2,0x04,0x41,0x39,0xd1,0x74,0xa1,0x45,0x31,0xd2,0x44,0x89,0xce,0x45,0x89,0xcb,0xc1,0xee,0x04,0x41,0x83,0xe3,0x0f,0x48};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x03E47940&&n==86){unsigned char sig[]={0x56,0x53,0x48,0x83,0xec,0x28,0x44,0x89,0xc6,0x89,0xcb,0xe8,0x60,0xe6,0x21,0xfc,0x48,0x85,0xc0,0x74,0x38,0x48,0x63,0x50,0x0c,0x48,0x85,0xd2,0x7e,0x20,0x48,0x8b,0x48,0x10,0x48,0x69,0xd2,0xb8,0x00,0x00,0x00,0x45,0x31,0xc0,0x42,0x39,0x34,0x01,0x74,0x17,0x49,0x81,0xc0,0xb8,0x00,0x00,0x00,0x4c,0x39,0xc2,0x75,0xee,0x8b,0x50,0x04,0x85,0xd2,0x74,0x08,0x89,0xd9,0xeb,0xc2,0xb0,0x01,0xeb,0x02,0x31,0xc0,0x48,0x83,0xc4,0x28,0x5b,0x5e,0xc3};memcpy(bytes,sig,sizeof sig);}
 
 else if(mode>=16&&r==0x03E24560&&n==28){unsigned char sig[]={0x69,0xf6,0xd0,0x00,0x00,0x00,0x4c,0x01,0xc6,0x45,0x3a,0x14,0x33,0x71,0x81,0x41,0xff,0xc1,0x44,0x39,0xca,0x75,0xdb,0x41,0x89,0xd1,0xe9,0x71};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x006D2A80&&n==22){unsigned char sig[]={0x0f,0xb6,0xc1,0x48,0x8d,0x0c,0x40,0xc1,0xe1,0x04,0x48,0x03,0x0d,0x9f,0x3c,0x48,0x0a,0xe9,0x2a,0x05,0x75,0x03};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x03E22FC0&&n==128){unsigned char sig[]={0x56,0x57,0x53,0x80,0x79,0x28,0x01,0x0f,0x85,0xb1,0x00,0x00,0x00,0x8b,0x41,0x18,0x48,0x85,0xc0,0x74,0x70,0x41,0x89,0xd1,0x4c,0x8b,0x41,0x20,0x41,0x89,0xd2,0x44,0x8d,0x58,0xff,0x41,0x80,0xe1,0x7f,0x41,0xc1,0xea,0x07,0xc4,0xc1,0x79,0x6e,0xc1,0xc4,0xe2,0x79,0x78,0xc0,0x45,0x21,0xda,0x49,0x69,0xf2,0xd0,0x00,0x00,0x00,0xc4,0xc1,0x79,0x6f,0x0c,0x30,0xc5,0xf1,0x74,0xd0,0xc5,0x79,0xd7,0xca,0x45,0x85,0xc9,0x74,0x20,0x4c,0x01,0xc6,0x41,0x0f,0xb7,0xf9,0x48,0x83,0xc6,0x10,0xf3,0x44,0x0f,0xbc,0xcf,0x4b,0x8d,0x1c,0x49,0x39,0x14,0x9e,0x74,0x71,0xc4,0xe2,0x40,0xf3,0xcf,0x75,0xeb,0xc4,0xe2,0x71,0x08,0xc9,0xc5,0x79,0xd7,0xc9,0x45,0x85,0xc9,0x75,0x09};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x03E23040&&n==128){unsigned char sig[]={0x41,0xff,0xc2,0xeb,0xb0,0x4c,0x8b,0x41,0x20,0x41,0x89,0xc1,0x41,0xc1,0xe1,0x04,0x44,0x89,0xca,0x25,0xff,0xff,0xff,0x0f,0x41,0x83,0xe1,0x0f,0xc1,0xea,0x04,0x48,0x69,0xc0,0xd0,0x00,0x00,0x00,0x41,0xc1,0xe1,0x02,0x48,0x69,0xd2,0xd0,0x00,0x00,0x00,0x47,0x8d,0x0c,0x49,0x4e,0x8d,0x14,0x0a,0x49,0x39,0xc2,0x75,0x04,0x31,0xc0,0xeb,0x16,0x4a,0x8d,0x44,0x0a,0x10,0x41,0x8b,0x44,0x00,0x04,0x48,0x8d,0x04,0x80,0x48,0xc1,0xe0,0x04,0x48,0x03,0x41,0x10,0x5b,0x5f,0x5e,0xc3,0x41,0xc1,0xe2,0x04,0x45,0x09,0xd1,0x41,0x83,0xf9,0xff,0x74,0xa0,0x89,0xc2,0xc1,0xe2,0x04,0x41,0x39,0xd1,0x74,0x9d,0x45,0x31,0xd2,0x44,0x89,0xce,0x45,0x89,0xcb,0xc1,0xee,0x04,0x41};memcpy(bytes,sig,sizeof sig);}
 else if(mode>=16&&r==0x03E230C0&&n==36){unsigned char sig[]={0x83,0xe3,0x0f,0x48,0x69,0xf6,0xd0,0x00,0x00,0x00,0x4c,0x01,0xc6,0x45,0x3a,0x14,0x33,0x0f,0x81,0x79,0xff,0xff,0xff,0x41,0xff,0xc1,0x44,0x39,0xca,0x75,0xd7,0x41,0x89,0xd1,0xe9,0x69};memcpy(bytes,sig,sizeof sig);}

 else if(mode>=16&&(r==0x0AB566C0||r==0x0AB56730)&&n==8){v=r==0x0AB566C0?0x1600a0000ULL:0x1600e0000ULL;memcpy(bytes,&v,8);}
 else if(mode>=16&&(a==0x1600a0000ULL||a==0x1600e0000ULL)&&n==48){
  int excl=a==0x1600e0000ULL;v=excl?0x160100000ULL:0x1600c0000ULL;memcpy(bytes+16,&v,8);w=1;memcpy(bytes+24,&w,4);v=excl?0x1600f0000ULL:0x1600b0000ULL;memcpy(bytes+32,&v,8);bytes[40]=1;
 }
 else if(mode>=16&&(a==0x1600b0000ULL||a==0x1600f0000ULL)&&n==208){
  memset(bytes,0x80,16);if(a==0x1600b0000ULL){
   uint32_t ids[]={0x758B2DE7,0x63EEBFA8,0x80};
   for(unsigned j=0;j<3;j++){bytes[j]=ids[j]&0x7f;memcpy(bytes+16+j*12,&ids[j],4);memcpy(bytes+20+j*12,&j,4);}
  }
 }
 else if(mode>=16&&a>=0x1600c0000ULL&&a<0x1600c0000ULL+3*88&&n==88){
  uint32_t ids[]={0x758B2DE7,0x63EEBFA8,0x80};unsigned j=(a-0x1600c0000ULL)/88;
  w=mode==17?0xDEADBEEF:ids[j];memcpy(bytes,&w,4);
  static unsigned readcount;if(mode==18)bytes[8]=++readcount&1;
 }
 else if(r==0x019E4EC8&&n==5){unsigned char sig[]={0xe8,0x53,0x36,0xd9,0x00};memcpy(bytes,sig,5);if(mode==13)bytes[1]^=1;}
 else if((a>=OBJ&&a<OBJ+0x400&&n>8)||(r<0x06000000&&n==64)){bytes[0]=0x90;}
 else return 0;
 memcpy(out,bytes,n);*got=n;return 1;
}
static void*resolve(const char*s){
#define FN(f) if(!strcmp(s,#f))return f
 FN(GetModuleFileNameW); FN(CreateFileW); FN(WriteFile); FN(CloseHandle); FN(DisableThreadLibraryCalls); FN(GetModuleHandleW); FN(GetModuleHandleExW); FN(CreateThread); FN(Sleep); FN(VirtualQuery); FN(ReadProcessMemory); FN(VirtualAlloc); FN(VirtualProtect); FN(FlushInstructionCache); FN(GetLastError); FN(SetLastError); FN(GetCurrentThreadId);
 fprintf(stderr,"Unexpected or prohibited import %s\n",s);abort();
}
static uint16_t u16(const unsigned char *p){uint16_t v;memcpy(&v,p,2);return v;}
static uint32_t u32(const unsigned char *p){uint32_t v;memcpy(&v,p,4);return v;}
static uint64_t u64(const unsigned char *p){uint64_t v;memcpy(&v,p,8);return v;}
int main(int argc,char **argv){
 assert(argc==3||argc==4); mode=atoi(argv[2]);if(mode>=53)dedup_test_setup();if(mode>=59)source_test_setup();FILE *f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);unsigned char *b=malloc(n);assert(fread(b,1,n,f)==n);fclose(f);
 unsigned char *p=b+u32(b+0x3c);assert(u32(p)==0x4550 && u16(p+4)==0x8664);
 unsigned char *o=p+24;assert(u16(o)==0x20b);
 unsigned size=u32(o+56);unsigned char *m=mmap(0,size,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);assert(m!=MAP_FAILED);
 memcpy(m,b,u32(o+60));unsigned char *s=o+u16(p+20);
 for(unsigned i=0;i<u16(p+6);i++,s+=40){unsigned rva=u32(s+12),sz=u32(s+16),off=u32(s+20);if(sz)memcpy(m+rva,b+off,sz);}
 unsigned char *r=m+u32(o+112+5*8),*end=r+u32(o+116+5*8);intptr_t delta=(intptr_t)m-u64(o+24);
 while(r<end){unsigned page=u32(r),len=u32(r+4);assert(len>=8);for(unsigned i=8;i<len;i+=2){unsigned e=u16(r+i);if(e>>12==10){uint64_t val=u64(m+page+(e&4095))+delta;memcpy(m+page+(e&4095),&val,8);}else assert(!(e>>12));}r+=len;}
 for(unsigned char *d=m+u32(o+120);u32(d);d+=20){
 assert(!strcmp((char *)m+u32(d+12),"KERNEL32.dll"));unsigned char *lookup=m+u32(d),*iat=m+u32(d+16);
 for(;u64(lookup);lookup+=8,iat+=8){void *fn=resolve((char *)m+u64(lookup)+2);memcpy(iat,&fn,8);}
 }
 int (MS *entry)(void *,unsigned,void *)=(void *)(m+u32(o+16));
 assert(entry(m,1,0)==1); assert(pending&&opened==0&&closed==1);if(!setjmp(session_exit))pending(pending_arg); assert(opened==1&&closed==(session_stopped?1:2));assert(strstr(logfile,"ArmorOverJacket.log"));if(argc==3)assert(strstr(logbuf,"VODKA 0.9.2"));fprintf(stderr,"%s\n",logbuf);

 if(argc==4){
  if(!strcmp(argv[3],"release")){
   assert(strstr(logbuf,"ArmorOverJacket 1.1.1 stable (x64)"));
   assert(!strstr(logbuf,"STYLE_REQUEST")&&!strstr(logbuf,"def_record_state=")&&!strstr(logbuf,"STYLE pack="));
   assert(!marker_calls&&!fast_calls&&!strstr(logbuf,"SNAPSHOT seq=")&&!strstr(logbuf,"DEDUP_EVENT"));
   if(mode==5)assert(strstr(logbuf,"MISMATCH"));
   if(mode==6)assert(strstr(logbuf,"CONFLICT"));
   if(mode==7)assert(strstr(logbuf,"Game image not found"));
   if(mode==0)assert(strstr(logbuf,"DUAL TRACK active=Lucia partner=Jason"));
   if(mode==1)assert(strstr(logbuf,"DUAL TRACK active=Jason partner=Lucia"));
   if(mode==2)assert(strstr(logbuf,"DUAL AMBIGUOUS"));
   if(mode>=59&&mode!=63&&mode!=70)assert(strstr(logbuf,"SOURCE_HOOK_RESTORED"));
  }
  printf("%d %u %u %u %u %u %u %u %u\n",mode,native_j,native_a,source_ret,native_disable,original_calls,reads,(unsigned)used,marker_calls);
  return 0;
 }
 assert(strstr(logbuf,"ArmorOverJacket 1.1.1 stable (x64)"));assert(strstr(logbuf,"Experimental source insertion plus exact jacket duplicate-disable bypass."));
 if(mode==5){assert(!strstr(logbuf,"SNAPSHOT seq="));assert(strstr(logbuf,"MISMATCH"));}
 else if(mode==6){assert(strstr(logbuf,"CONFLICT"));assert(!strstr(logbuf,"ROUTINE_EVIDENCE"));}
 else if(mode==7){assert(strstr(logbuf,"Game image not found"));}
 else if(mode==4||mode==8){if(mode==4)assert(!strstr(logbuf,"SNAPSHOT seq="));else assert(strstr(logbuf,"SNAPSHOT seq="));}
 else{
  assert(strstr(logbuf,"PRIMARY_160 status=OK"));
  assert(strstr(logbuf,"reason=SETTLED_3S"));
  if(mode==0)assert(strstr(logbuf,"DUAL TRACK active=Lucia partner=Jason"));
  if(mode==1)assert(strstr(logbuf,"DUAL TRACK active=Jason partner=Lucia"));
  if(mode==2)assert(strstr(logbuf,"DUAL AMBIGUOUS")&&!strstr(logbuf,"DUAL TRACK"));
  if(mode==0)assert(strstr(logbuf,"REMOVED cat=B82D0DBA item=758B2DE7")&&strstr(logbuf,"ADDED cat=F8BB65BE")&&strstr(logbuf,"PAIR_RESULT baseline_seq="));
  if(mode==14)assert(strstr(logbuf,"RETAINED_UPPER cat=690FFEE0 item=758B2DE7")&&strstr(logbuf,"ADDED cat=F8BB65BE")&&!strstr(logbuf,"REMOVED cat=690FFEE0"));
  if(mode==16)assert(strstr(logbuf,"ITEM_DATABASE item=758B2DE7 result=RECORD_MATCH")&&strstr(logbuf,"GLOBAL_EXCLUSION_NOT_PAIRWISE item=758B2DE7 result=NOT_LISTED"));
  if(mode==17||mode==18)assert(strstr(logbuf,"ITEM_DATABASE_LAYOUT_SIGNATURES: MATCH")&&strstr(logbuf,"ITEM_DATABASE item=758B2DE7 result=UNKNOWN_OR_UNVERIFIED")&&!strstr(logbuf,"ITEM_DATABASE item=758B2DE7 result=RECORD_MATCH"));
  if(mode==15)assert(strstr(logbuf,"PAIR_RESULT: NO_MATCHING_SETTLED_BASELINE")&&!strstr(logbuf,"PAIR_RESULT baseline_seq="));
  if(mode==9)assert(!strstr(logbuf,"PAIR_RESULT baseline_seq="));
  if(mode==10)assert(strstr(logbuf,"PAIR_BASELINE_RESET: IDENTITY_CHANGED")||strstr(logbuf,"PAIR_RESULT: NO_MATCHING_SETTLED_BASELINE"));
  if(mode==0)assert(strstr(logbuf,"VISUAL_HYPOTHESIS: JACKET_ONLY_IN_SECONDARY_LIST"));

  if(mode==1)assert(strstr(logbuf,"LIST_RELATION: SAME_ORDERED_IDENTITIES")&&!strstr(logbuf,"VISUAL_HYPOTHESIS"));
  if(mode==2)assert(strstr(logbuf,"SECONDARY_98 status=BAD_COUNT"));
  if(mode==3)assert(strstr(logbuf,"SECONDARY_98 status=UNREADABLE"));
  if(mode==9)assert(strstr(logbuf,"PLAYER_OUTFIT_UNSTABLE"));
  if(mode==10)assert(strstr(logbuf,"body=12345678"));
  if(mode==11)assert(strstr(logbuf,"SECONDARY_98 status=OK count=0000"));
  if(mode==12)assert(strstr(logbuf,"SECONDARY_98 status=CHANGED"));
  if(mode>=19){
   assert(strstr(logbuf,"FAST_START")&&strstr(logbuf,"FAST_TOPOLOGY")&&strstr(logbuf,"FAST_SUMMARY"));
   if(mode==19)assert(strstr(logbuf,"changed_blocks=0001 changed_definitions=0001"));
   if(mode==20)assert(strstr(logbuf,"count=0000 alt_count="));
   if(mode==21)assert(strstr(logbuf,"reason=4 OWNER_OR_READ")&&strstr(logbuf,"state=RECOVERY"));
   if(mode==22)assert(strstr(logbuf,"reason=5 OWNER_OR_READ")&&strstr(logbuf,"state=RECOVERY"));
   if(mode==23)assert(strstr(logbuf,"FAST_SUMMARY reason=EVENT_LIMIT"));
   if(mode==24)assert(strstr(logbuf,"FAST_SUMMARY reason=IDENTITY_CHANGED"));
   if(mode==25)assert(strstr(logbuf,"reason=3 OWNER_OR_READ")&&strstr(logbuf,"state=RECOVERY"));
   if(mode!=23&&mode!=24&&mode!=30&&mode<73)assert(strstr(logbuf,"FAST_SUMMARY reason=SAMPLE_LIMIT samples=00000960"));
   if(mode>=26&&mode<43)assert(strstr(logbuf,"REBUILD_SUMMARY")&&strstr(logbuf,"REBUILD_MARKER sample10ms="));
   if(mode==26||mode==31){
    assert(strstr(logbuf,"raw334=00000002")&&strstr(logbuf,"kind=BASELINE_JACKET_ITEM")&&strstr(logbuf,"kind=PRIOR_TEST_ARMOR_ITEM"));
    assert(strstr(logbuf,"status=STABLE_BYTES size=0100")&&strstr(logbuf,"REBUILD_REF ordinal=1")&&!strstr(logbuf,"REBUILD_REF ordinal=2"));
   }
   if(mode==27)assert(strstr(logbuf,"status=UNSTABLE_BYTES"));
   if(mode==28)assert(strstr(logbuf,"HEADER_CHANGED_DURING_CAPTURE"));
   if(mode==29)assert(strstr(logbuf,"status=NOT_READABLE_DATA_REGION")&&!strstr(logbuf,"REF_BYTES off="));
   if(mode==30)assert(strstr(logbuf,"REBUILD_MARKER_LIMIT")&&strstr(logbuf,"events=0030"));
   if(mode==32)assert(strstr(logbuf,"ROOT_CHANGED_DURING_CAPTURE"));
   if(mode>=39&&mode<43){
    if(mode==39)assert(strstr(logbuf,"JAL_CYCLE_CAPTURED")&&strstr(logbuf,"ordinal=1 parent=00 depth=1 source_off=0068")&&strstr(logbuf,"ordinal=2 parent=01 depth=2 source_off=0080")&&!strstr(logbuf,"ordinal=3"));
    if(mode==40)assert(strstr(logbuf,"GRAPH_CHANGED_DURING_CAPTURE"));
    if(mode>=41){assert(strstr(logbuf,"LANE_CAPTURE lane=1")&&strstr(logbuf,"LANE_PAIR off=0088 item=63EEBFA8")&&strstr(logbuf,"LANE_PAIR_SUMMARY lane=1"));if(mode==42)assert(strstr(logbuf,"bad_chunks=04"));}
   }
   if(mode>=43){
    assert(strstr(logbuf,"OFFLINE_SCAN_ALREADY_VERIFIED")&&strstr(logbuf,"EXACT_SUMMARY"));
    if(mode<47)assert(strstr(logbuf,"EXACT_ARRAY_QUEUE_LAYOUT MATCH")&&strstr(logbuf,"QUEUE_BASELINE lane=0"));
    if(mode==47)assert(strstr(logbuf,"EXACT_GATES arrays=OFF queue0=ON queue1=ON")&&strstr(logbuf,"QUEUE_REQUEST lane=0")&&!strstr(logbuf,"ACTIVE_ARRAY lane="));
    if(mode==48)assert(strstr(logbuf,"EXACT_GATES arrays=ON queue0=OFF queue1=ON")&&strstr(logbuf,"ACTIVE_ARRAY lane=0")&&!strstr(logbuf,"QUEUE_BASELINE lane=0")&&strstr(logbuf,"QUEUE_REQUEST lane=1"));
    if(mode==43){assert(strstr(logbuf,"ACTIVE_ARRAY lane=0")&&strstr(logbuf,"inline_count=00000000")&&strstr(logbuf,"ACTIVE_HASH_MATCH offset=0060 hash=758B2DE7")&&strstr(logbuf,"QUEUE_REQUEST lane=0")&&strstr(logbuf,"PUBLISHED")&&strstr(logbuf,"QUEUE_REQUEST lane=1")&&strstr(logbuf,"RETIRED_UNREUSED"));}
    if(mode==49)assert(strstr(logbuf,"OUTFIT_GATE ON")&&strstr(logbuf,"OUTFIT_CONTENT key=63EEBFA8 jacket=0001 armor=0001 tshirt=0000 linked_records=0002 matching_record_keys=0002"));
    if(mode==50)assert(strstr(logbuf,"reason=COUNT_BOUND")&&!strstr(logbuf,"OUTFIT_CONTENT"));
    if(mode==51)assert(strstr(logbuf,"reason=CHANGED_RECORD")&&!strstr(logbuf,"OUTFIT_CONTENT"));
    if(mode>=53){
     if(mode==54)assert(strstr(logbuf,"DEDUP_GATE OFF")&&original_calls==0);
     else if(mode==56)assert(strstr(logbuf,"DEDUP_GATE INSTALL_FAILED")&&original_calls==0);
     else {assert(strstr(logbuf,"DEDUP_GATE ON OBSERVATION_ONLY")&&original_calls==(mode==72?131:(mode==81||mode==86)?3:(mode==73||mode==74)?2:1)&&strstr(logbuf,"DEDUP_HOOK_RESTORED"));
      if(mode==53)assert(strstr(logbuf,"BEFORE records=0002 jacket=0001 armor=0001")&&strstr(logbuf,"AFTER records=0001 jacket=0000 armor=0001"));
      if(mode==55)assert(!strstr(logbuf,"DEDUP_EVENT descriptor="));
      if(mode==57)assert(strstr(logbuf,"AFTER records=0002 jacket=0001 armor=0001"));
      if(mode==58)assert(strstr(logbuf,"BEFORE records=0001 jacket=0000 armor=0001")&&strstr(logbuf,"AFTER records=0001 jacket=0000 armor=0001"));
     }
     unsigned char original[]={0xec,0x20,0xe8,0xe1,0xfb,0xff,0xff,0x48};assert(!memcmp((void*)(DSITE&~7ULL),original,8));
    }
    if(mode>=59){
     if(mode==63||mode==70){assert(strstr(logbuf,mode==63?"SOURCE_GATE OFF":"SOURCE_GATE LAYER_UNAVAILABLE")&&native_j==0&&native_a==1&&source_ret==1);}
     else {
      assert(strstr(logbuf,"SOURCE_GATE ON EXACT_OUTFIT_PILOT")&&strstr(logbuf,"SOURCE_HOOK_RESTORED"));
      if(mode==60||mode==61){assert(native_j==0&&native_a==1&&source_ret==1&&strstr(logbuf,"attempts=00000000"));}
      else if(mode==62){assert(native_j==1&&native_a==1&&source_ret==1&&strstr(logbuf,"jacket_native_ok=0 armor_native_ok=1"));}
      else if(mode>=73&&mode<=75){assert(native_j==(mode==75?1:2)&&native_a==(mode==75?2:3)&&source_ret==2&&strstr(logbuf,"OUTFIT_PROFILE OBSERVE_ONLY"));if(mode!=75){assert(native_disable==0&&strstr(logbuf,"scoped_descriptors=00000002 jacket_disable_skipped=00000002"));assert(strstr(logbuf,mode==73?"FUNCTIONAL_GATE OFF IDENTITY_CHANGED":"FUNCTIONAL_GATE OFF OUTFIT_CHANGED"));}else assert(strstr(logbuf,"SOURCE_GATE OBSERVE_ONLY UNKNOWN_BASELINE"));}
      else if(mode==83||mode==84){assert(native_j==0&&native_a==1&&source_ret==1&&native_disable==0&&strstr(logbuf,"native_pair_authorized=00000001"));}
      else if(mode==85){assert(native_j==0&&native_a==1&&source_ret==1&&native_disable==1&&strstr(logbuf,"native_pair_authorized=00000000"));}
      else if(mode==86){assert(native_j==2&&native_a==3&&source_ret==1&&native_disable==0&&strstr(logbuf,"jacket=54763C5C")&&strstr(logbuf,"scoped_descriptors=00000003 jacket_disable_skipped=00000003")&&strstr(logbuf,"native_pair_authorized=00000001"));}
      else if(mode>=76){if(mode==80){assert(native_j==0&&native_a==1&&source_ret==1&&native_disable==1);}else{assert(native_j==(mode==81?3:1)&&native_a==native_j&&source_ret==2&&native_disable==0);if(mode==81)assert(strstr(logbuf,"FUNCTIONAL_GATE OFF IDENTITY_CHANGED")&&strstr(logbuf,"jacket=CE38AC7F")&&strstr(logbuf,"scoped_descriptors=00000003 jacket_disable_skipped=00000003"));}}
      else {assert(native_j==((mode==64||mode==72)?2:1)&&native_a==((mode==64||mode==71||mode==72)?2:1)&&source_ret==2&&strstr(logbuf,"jacket_native_ok=1 armor_native_ok=1"));}
     }
     unsigned char original[]={0x28,0xe8,0xc2,0xfb,0xff,0xff,0x40,0x00};assert(!memcmp((void*)(SSITE&~7ULL),original,8));
    unsigned char lorig[]={0,0,0x89,0xda,0xe8,0xf7,0x2d,0x0a,0xff,0x48,0x83,0xc4,0x20,0x8b,0x8d,0xec};assert(!memcmp((void*)(LSITE&~15ULL),lorig,16));
    if(mode==65){assert(native_disable==0&&strstr(logbuf,"LAYER_STATUS scoped_descriptors=00000001 jacket_disable_skipped=00000001")&&strstr(logbuf,"AFTER records=004D jacket=0001 armor=0001"));}
    if(mode>=66&&mode<=70){assert(native_disable==1&&!strstr(logbuf,"jacket_disable_skipped=00000001"));}
    if(mode==72){assert(native_disable==0&&strstr(logbuf,"FUNCTIONAL_GATE REMAINS_ACTIVE AFTER_DIAGNOSTIC_WINDOW")&&strstr(logbuf,"scoped_descriptors=00000083 jacket_disable_skipped=00000083"));}
    if(mode>=65&&mode!=70)assert(strstr(logbuf,"LAYER_HOOK_RESTORED"));
    }
    if(mode==52)assert(strstr(logbuf,"OUTFIT_GATE OFF")&&!strstr(logbuf,"OUTFIT_DESCRIPTOR")&&strstr(logbuf,"QUEUE_REQUEST lane=0"));
    if(mode==44)assert(strstr(logbuf,"ACTIVE_ARRAY_INVALID_HEADER")&&!strstr(logbuf,"ACTIVE_RECORD index="));
    if(mode==45||mode==46)assert(!strstr(logbuf,"QUEUE_REQUEST lane="));
   }
   if(mode>=33&&mode<43){
    if(mode==36)assert(strstr(logbuf,"REBUILD_SCAN_SKIPPED")&&!strstr(logbuf,"REBUILD_SCAN_COMPLETE"));
    else {
     assert(strstr(logbuf,"REBUILD_SCAN_REPORT_END"));
     if(mode==34)assert(strstr(logbuf,"hits=00000000 groups=0000")&&!strstr(logbuf,"REBUILD_FUNCTION_CANDIDATE"));
     else{
      assert(strstr(logbuf,"REBUILD_FUNCTION_CANDIDATE")&&strstr(logbuf,"disp=0334 WRITE_CANDIDATE"));
      if(mode==33)assert(strstr(logbuf,"entry=00100000 end=00100100 bounds=PE_RUNTIME_FUNCTION")&&strstr(logbuf,"wmask=07")&&strstr(logbuf,"disp=0270 WRITE_CANDIDATE")&&strstr(logbuf,"disp=0338 hits=00000001 writes=00000001"));
      if(mode==35)assert(strstr(logbuf,"unreadable=00010000"));
      if(mode==37)assert(strstr(logbuf,"unstable=00000001"));
      if(mode==38)assert(strstr(logbuf,"bounds=CONTEXT_BUCKET"));
     }
    }
   }

  }
 }
 puts("PASS");return 0;
}
