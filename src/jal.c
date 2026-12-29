/* ArmorOverJacket 1.2.0; based on AJR 1.1.2 (MIT, kAly-59). */
/* Full instrumentation is restricted to the regression build. */
#ifndef JAL_TRACE
#define JAL_TRACE 0
#endif
typedef unsigned long long U64; typedef unsigned int U32; typedef unsigned short U16; typedef unsigned char U8; typedef void *H; typedef int BOOL; typedef U64 SIZE;
#define MS __attribute__((ms_abi))
extern U32 MS GetModuleFileNameW(H,U16*,U32);
extern H MS CreateFileW(const U16*,U32,U32,H,U32,U32,H);
extern BOOL MS WriteFile(H,const void*,U32,U32*,H);
extern BOOL MS CloseHandle(H);
extern BOOL MS DisableThreadLibraryCalls(H);
extern H MS GetModuleHandleW(const U16*);
extern BOOL MS GetModuleHandleExW(U32,const U16*,H*);
extern H MS CreateThread(H,SIZE,U32 (MS *)(H),H,U32,U32*);
extern void MS Sleep(U32);
extern BOOL MS ReadProcessMemory(H,const void*,void*,SIZE,SIZE*);
struct MBI { U64 base, allocation; U32 allocationProtect; U16 partition; U16 pad; U64 size; U32 state, protect, type, pad2; };
extern SIZE MS VirtualQuery(const void*,struct MBI*,SIZE);
extern BOOL MS VirtualProtect(void*,SIZE,U32,U32*);
extern H MS VirtualAlloc(void*,SIZE,U32,U32);
extern BOOL MS FlushInstructionCache(H,const void*,SIZE);
extern U32 MS GetLastError(void);
extern void MS SetLastError(U32);
extern U32 MS GetCurrentThreadId(void);
static const U16 logname[]={'A','r','m','o','r','O','v','e','r','J','a','c','k','e','t','.','l','o','g',0};
static const U16 conflict_name[]={'A','u','t','o','J','a','c','k','e','t','R','e','s','t','o','r','e','.','d','l','l',0};
static const U16 gameName[]={'g','a','m','e','_','s','c','a','r','l','e','t','t','_','m','a','s','t','e','r','.','e','x','e',0};
static U16 path[2048];
/* Keep an explicit relocation so the DLL can be mapped away from its preferred base. */
static void *volatile relocation_anchor __attribute__((used)) = path;
static const char digits[]="0123456789ABCDEF";
static void logtext(H f,const char*s){U32 n=0,w=0;while(s[n])n++;if(n)WriteFile(f,s,n,&w,0);}
static void hex(H f,U64 x,U32 n){char b[17];for(U32 i=0;i<n;i++)b[n-1-i]=digits[(x>>(4*i))&15];b[n]=0;logtext(f,b);}
static int readmem(U64 addr,void *out,SIZE n){SIZE got=0; if(addr<0x10000 || addr>0x7fffffffffffULL-n)return 0;return ReadProcessMemory((H)-1,(const void*)addr,out,n,&got)&&got==n;}
static int same(const U8*a,const U8*b,U32 n){for(U32 i=0;i<n;i++)if(a[i]!=b[i])return 0;return 1;}
static U32 u32(const U8*p){return (U32)p[0]|((U32)p[1]<<8)|((U32)p[2]<<16)|((U32)p[3]<<24);}
static int image(U64 a){U8 dos[64],pe[88];if(!readmem(a,dos,64)||dos[0]!='M'||dos[1]!='Z')return 0;U32 r=u32(dos+60);if(r<64||r>4096||!readmem(a+r,pe,88))return 0;return u32(pe)==0x4550&&pe[4]==0x64&&pe[5]==0x86&&u32(pe+8)==1794606036u&&pe[24]==0x0b&&pe[25]==2&&u32(pe+80)>0x0ABB6918u;}
static U64 find_image(void){U64 base=(U64)GetModuleHandleW(gameName);if(image(base))return base;if(image(0x140000000ULL))return 0x140000000ULL;struct MBI m;U64 a=0x10000,prev=0;for(U32 i=0;i<20000&&a<0x7fffffffffffULL;i++){if(VirtualQuery((void*)a,&m,sizeof m)!=sizeof m||!m.size||m.base+m.size<=a)break;if(m.allocation&&m.allocation!=prev&&m.state==0x1000){prev=m.allocation;if(image(prev))return prev;}a=m.base+m.size;}return 0;}
/* Reference: https://kerosene.gg/research/peds/metaped/ (game 1.0.2.1).
   The read-only snapshot stage does not invoke game routines. */
static const U8 meta[]={0x89,0xC8,0x25,0,0,0x3E,0,0x3D,0,0,6,0};
static int check(H f,U64 base,U32 rva,const U8 *expected,U32 n,const char* label){U8 b[128];logtext(f,label);logtext(f," RVA=");hex(f,rva,8);logtext(f,": ");if(n>sizeof b||!readmem(base+rva,b,n)){logtext(f,"UNREADABLE\r\n");return 0;}int match=same(b,expected,n);logtext(f,match?"MATCH\r\n":"MISMATCH\r\n");return match;}
static void dump(H f,U64 base,U32 rva,U32 n,const char* label){U8 b[128];logtext(f,label);logtext(f," RVA=");hex(f,rva,8);logtext(f,": ");if(n>sizeof b||!readmem(base+rva,b,n)){logtext(f,"UNREADABLE\r\n");return;}for(U32 i=0;i<n;i++){hex(f,b[i],2);logtext(f," ");}logtext(f,"\r\n");}
static const U8 builder_sig[]={0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x28,0x44,0x89,0xc0,0x44,0x89,0xc5,0x89,0x11,0x44,0x89,0x49,0x04,0x66,0xc7,0x41,0x09,0x00,0x03,0x48,0x89,0xce,0xc6,0x41,0x0b,0xff,0x44,0x89,0xcf,0x89,0xd3,0xc0,0xe0,0x04,0x40,0x80,0xe5,0x0f,0xfe,0xc0,0x88,0x41,0x08,0x89,0xe9,0xe8,0x57,0x00,0x3e,0x02,0x84,0xc0,0x75,0x2d,0x89,0xe9,0x89,0xda,0xe8,0x0a,0xff,0xff,0xff,0x84,0xc0,0x74,0x20,0x85,0xff,0x75,0x0c,0xbf,0x90,0x1c,0xe2,0x44,0xc7,0x46,0x04,0x90,0x1c,0xe2,0x44,0x89,0xe9,0x89,0xda,0x41,0x89,0xf8,0xe8,0xaa,0xff,0x3d,0x02,0x84,0xc0,0x75,0x08,0x48,0x89,0xf1,0xe8,0x7e,0x0e,0x78,0x03,0x48,0x89,0xf1,0xe8,0xc6,0x94,0xd3,0xfe,0x48,0x89,0xf0,0x48,0x83,0xc4};
static const U8 builder_tail[]={0x28,0x5b,0x5d,0x5f,0x5e,0xc3};
static const U8 stream_sig[]={0x41,0x57,0x41,0x56,0x56,0x57,0x55,0x53,0x48,0x81,0xec,0x58,0x01,0x00,0x00,0x48,0x8b,0x41,0x20,0x48,0x89,0xcf,0x4c,0x89,0xce,0x44,0x89,0xc3,0x89,0xd5,0x44,0x8b,0xb0,0x64,0x02,0x00,0x00,0x44,0x89,0xf1,0xe8,0xd3,0xd8,0xf2,0x01,0x34,0x01,0x4c,0x8d,0x7c,0x24,0x34,0x89,0xea,0x41,0x89,0xd9,0x4c,0x89,0xf9,0x41,0x89,0xc0,0xe8,0x0c,0x78,0xae,0xfe};
static const U8 gender_sig[]={0x48,0x83,0xec,0x28,0xe8,0x07,0x00,0x00,0x00,0x34,0x01,0x48,0x83,0xc4,0x28,0xc3,0x85,0xc9,0x0f,0x95,0xc2,0x81,0xf9,0x76,0x06,0xa7,0xf6,0x0f,0x95,0xc0,0x20,0xd0,0xc3};
static int body_layout_ok,lookup_layout_ok,db_layout_ok,exclusion_entry_ok,exclusion_layout_ok; static const U8 exclude_sig0[]={0x56,0x57,0x53,0x80,0x79,0x28,0x01,0x0f,0x85,0xb1,0x00,0x00,0x00,0x8b,0x41,0x18,0x48,0x85,0xc0,0x74,0x70,0x41,0x89,0xd1,0x4c,0x8b,0x41,0x20,0x41,0x89,0xd2,0x44,0x8d,0x58,0xff,0x41,0x80,0xe1,0x7f,0x41,0xc1,0xea,0x07,0xc4,0xc1,0x79,0x6e,0xc1,0xc4,0xe2,0x79,0x78,0xc0,0x45,0x21,0xda,0x49,0x69,0xf2,0xd0,0x00,0x00,0x00,0xc4,0xc1,0x79,0x6f,0x0c,0x30,0xc5,0xf1,0x74,0xd0,0xc5,0x79,0xd7,0xca,0x45,0x85,0xc9,0x74,0x20,0x4c,0x01,0xc6,0x41,0x0f,0xb7,0xf9,0x48,0x83,0xc6,0x10,0xf3,0x44,0x0f,0xbc,0xcf,0x4b,0x8d,0x1c,0x49,0x39,0x14,0x9e,0x74,0x71,0xc4,0xe2,0x40,0xf3,0xcf,0x75,0xeb,0xc4,0xe2,0x71,0x08,0xc9,0xc5,0x79,0xd7,0xc9,0x45,0x85,0xc9,0x75,0x09}; static const U8 exclude_sig1[]={0x41,0xff,0xc2,0xeb,0xb0,0x4c,0x8b,0x41,0x20,0x41,0x89,0xc1,0x41,0xc1,0xe1,0x04,0x44,0x89,0xca,0x25,0xff,0xff,0xff,0x0f,0x41,0x83,0xe1,0x0f,0xc1,0xea,0x04,0x48,0x69,0xc0,0xd0,0x00,0x00,0x00,0x41,0xc1,0xe1,0x02,0x48,0x69,0xd2,0xd0,0x00,0x00,0x00,0x47,0x8d,0x0c,0x49,0x4e,0x8d,0x14,0x0a,0x49,0x39,0xc2,0x75,0x04,0x31,0xc0,0xeb,0x16,0x4a,0x8d,0x44,0x0a,0x10,0x41,0x8b,0x44,0x00,0x04,0x48,0x8d,0x04,0x80,0x48,0xc1,0xe0,0x04,0x48,0x03,0x41,0x10,0x5b,0x5f,0x5e,0xc3,0x41,0xc1,0xe2,0x04,0x45,0x09,0xd1,0x41,0x83,0xf9,0xff,0x74,0xa0,0x89,0xc2,0xc1,0xe2,0x04,0x41,0x39,0xd1,0x74,0x9d,0x45,0x31,0xd2,0x44,0x89,0xce,0x45,0x89,0xcb,0xc1,0xee,0x04,0x41}; static const U8 exclude_sig2[]={0x83,0xe3,0x0f,0x48,0x69,0xf6,0xd0,0x00,0x00,0x00,0x4c,0x01,0xc6,0x45,0x3a,0x14,0x33,0x0f,0x81,0x79,0xff,0xff,0xff,0x41,0xff,0xc1,0x44,0x39,0xca,0x75,0xd7,0x41,0x89,0xd1,0xe9,0x69}; static const U8 db_return_sig[]={0x69,0xf6,0xd0,0x00,0x00,0x00,0x4c,0x01,0xc6,0x45,0x3a,0x14,0x33,0x71,0x81,0x41,0xff,0xc1,0x44,0x39,0xca,0x75,0xdb,0x41,0x89,0xd1,0xe9,0x71}; static const U8 exclusion_sig[]={0x0f,0xb6,0xc1,0x48,0x8d,0x0c,0x40,0xc1,0xe1,0x04,0x48,0x03,0x0d,0x9f,0x3c,0x48,0x0a,0xe9,0x2a,0x05,0x75,0x03}; static const U8 db_sig0[]={0x56,0x57,0x53,0x80,0x79,0x28,0x01,0x0f,0x85,0xb1,0x00,0x00,0x00,0x8b,0x41,0x18,0x48,0x85,0xc0,0x74,0x70,0x41,0x89,0xd1,0x4c,0x8b,0x41,0x20,0x41,0x89,0xd2,0x44,0x8d,0x58,0xff,0x41,0x80,0xe1,0x7f,0x41,0xc1,0xea,0x07,0xc4,0xc1,0x79,0x6e,0xc1,0xc4,0xe2,0x79,0x78,0xc0,0x45,0x21,0xda,0x49,0x69,0xf2,0xd0,0x00,0x00,0x00,0xc4,0xc1,0x79,0x6f,0x0c,0x30,0xc5,0xf1,0x74,0xd0,0xc5,0x79,0xd7,0xca,0x45,0x85,0xc9,0x74,0x20,0x4c,0x01,0xc6,0x41,0x0f,0xb7,0xf9,0x48,0x83,0xc6,0x10,0xf3,0x44,0x0f,0xbc,0xcf,0x4b,0x8d,0x1c,0x49,0x39,0x14,0x9e,0x74,0x6d,0xc4,0xe2,0x40,0xf3,0xcf,0x75,0xeb,0xc4,0xe2,0x71,0x08,0xc9,0xc5,0x79,0xd7,0xc9,0x45,0x85,0xc9,0x75,0x09}; static const U8 db_sig1[]={0x41,0xff,0xc2,0xeb,0xb0,0x4c,0x8b,0x41,0x20,0x41,0x89,0xc1,0x41,0xc1,0xe1,0x04,0x44,0x89,0xca,0x25,0xff,0xff,0xff,0x0f,0x41,0x83,0xe1,0x0f,0xc1,0xea,0x04,0x48,0x69,0xc0,0xd0,0x00,0x00,0x00,0x41,0xc1,0xe1,0x02,0x48,0x69,0xd2,0xd0,0x00,0x00,0x00,0x47,0x8d,0x0c,0x49,0x4e,0x8d,0x14,0x0a,0x49,0x39,0xc2,0x75,0x04,0x31,0xc0,0xeb,0x12,0x4a,0x8d,0x44,0x0a,0x10,0x41,0x8b,0x44,0x00,0x04,0x48,0x6b,0xc0,0x58,0x48,0x03,0x41,0x10,0x5b,0x5f,0x5e,0xc3,0x41,0xc1,0xe2,0x04,0x45,0x09,0xd1,0x41,0x83,0xf9,0xff,0x74,0xa4,0x89,0xc2,0xc1,0xe2,0x04,0x41,0x39,0xd1,0x74,0xa1,0x45,0x31,0xd2,0x44,0x89,0xce,0x45,0x89,0xcb,0xc1,0xee,0x04,0x41,0x83,0xe3,0x0f,0x48}; static const U8 db_pack_sig[]={0x56,0x53,0x48,0x83,0xec,0x28,0x44,0x89,0xc6,0x89,0xcb,0xe8,0x60,0xe6,0x21,0xfc,0x48,0x85,0xc0,0x74,0x38,0x48,0x63,0x50,0x0c,0x48,0x85,0xd2,0x7e,0x20,0x48,0x8b,0x48,0x10,0x48,0x69,0xd2,0xb8,0x00,0x00,0x00,0x45,0x31,0xc0,0x42,0x39,0x34,0x01,0x74,0x17,0x49,0x81,0xc0,0xb8,0x00,0x00,0x00,0x4c,0x39,0xc2,0x75,0xee,0x8b,0x50,0x04,0x85,0xd2,0x74,0x08,0x89,0xd9,0xeb,0xc2,0xb0,0x01,0xeb,0x02,0x31,0xc0,0x48,0x83,0xc4,0x28,0x5b,0x5e,0xc3}; static U64 game_base; static const U8 lookup_sig[]={0x0f,0xb6,0xc1,0x48,0x8d,0x0c,0x40,0xc1,0xe1,0x04,0x48,0x03,0x0d,0xff,0x06,0xaf,0x0a,0xe9,0x9a,0xe4,0xdb,0x03};
static void equip_fingerprints(H f,U64 base){
 int a=check(f,base,0x01A67930,builder_sig,sizeof builder_sig,"BuildItemKey");
 int b=check(f,base,0x01A679B0,builder_tail,sizeof builder_tail,"BuildItemKey tail");
 int c=check(f,base,0x02F800E0,stream_sig,sizeof stream_sig,"StreamAndEquipItem body prefix");
 int d=check(f,base,0x04EAD9E0,gender_sig,sizeof gender_sig,"Gender helper");
 body_layout_ok=a&&b&&c&&d;logtext(f,body_layout_ok?"BODY_LAYOUT_SIGNATURES: MATCH (NO CALLS)\r\n":"BODY_LAYOUT_SIGNATURES: NOT VERIFIED (no derived key)\r\n");
 lookup_layout_ok=check(f,base,0x00065FB0,lookup_sig,sizeof lookup_sig,"ItemLookup entry");
 int x=check(f,base,0x03E24460,db_sig0,sizeof db_sig0,"ItemLookup target +00");
 int y=check(f,base,0x03E244E0,db_sig1,sizeof db_sig1,"ItemLookup target +80");
 int z=check(f,base,0x03E47940,db_pack_sig,sizeof db_pack_sig,"Pack check");
 int w=check(f,base,0x03E24560,db_return_sig,sizeof db_return_sig,"ItemLookup return path");
 db_layout_ok=body_layout_ok&&lookup_layout_ok&&x&&y&&z&&w;
 exclusion_entry_ok=check(f,base,0x006D2A80,exclusion_sig,sizeof exclusion_sig,"Builder exclusion entry");
 logtext(f,db_layout_ok?"ITEM_DATABASE_LAYOUT_SIGNATURES: MATCH (NO CALLS)\r\n":"ITEM_DATABASE_LAYOUT_SIGNATURES: NOT VERIFIED\r\n");
 int e0=check(f,base,0x03E22FC0,exclude_sig0,sizeof exclude_sig0,"Exclusion lookup +00");
 int e1=check(f,base,0x03E23040,exclude_sig1,sizeof exclude_sig1,"Exclusion lookup +80");
 int e2=check(f,base,0x03E230C0,exclude_sig2,sizeof exclude_sig2,"Exclusion lookup +100");
 exclusion_layout_ok=exclusion_entry_ok&&e0&&e1&&e2;
 logtext(f,exclusion_layout_ok?"EXCLUSION_LAYOUT_SIGNATURES: MATCH (NO CALLS)\r\n":"EXCLUSION_LAYOUT_SIGNATURES: NOT VERIFIED\r\n");

}

static const U8 player_sig[]={0xC5,0xF8,0x57,0xC0,0x48,0x89,0xCA,0xC5,0xF8,0x11,0x01,0x48,0x8B,0x0D,0xE6,0x44,0x9E,0x05,0x48,0x85,0xC9,0x74,0x0B,0x41,0xB8,2,0,0,0,0xE9,0xBE,0x3B,0x13,0xFB};
#define PLAYER_GLOBAL 0x0AB56E38u
#define ECS_STRIDE 0x0ABBEECCu
#define ECS_INDICES 0x0ABBEED8u
#define ECS_POOLS 0x0ABBEEE8u
#define MAX_PARTS 256
static void zero(void *p,U32 n){U8*b=p;while(n--)*b++=0;}
static void copy(void *d,const void*s,U32 n){U8*a=d;const U8*b=s;while(n--)*a++=*b++;}
/* Parse a constrained leaf getter rather than invoking it. Confirm all three known globals,
   then require matching base/stride displacements to derive the component ID. */
static int get_slot(U64 base){U8 c[112];if(!readmem(base+0x00FE83B0,c,sizeof c)||!same(c,meta,sizeof meta))return -1;int g1=0,g2=0,g3=0,slot=-1;for(int i=0;i<75;i++){if(c[i]==0x0f&&c[i+1]==0xaf&&(c[i+2]&0xc7)==5){U32 dest=0x00FE83B0u+i+7+u32(c+i+3);if(dest==ECS_STRIDE)g1=1;}if(c[i]==0x48&&c[i+1]==0x8b&&(c[i+2]&0xc7)==5){U32 dest=0x00FE83B0u+i+7+u32(c+i+3);if(dest==ECS_INDICES)g2=1;if(dest==ECS_POOLS)g3=1;}if(c[i]==0x48&&c[i+1]==0x0f&&c[i+2]==0xaf){int mode=c[i+3]>>6,rm=c[i+3]&7,reg=(c[i+3]>>3)&7;int il=mode==1?5:mode==2?8:0;if(!il||rm==4)continue;U32 stride=mode==1?(U32)c[i+4]:u32(c+i+4);int j=i+il;if(c[j]!=0x48||c[j+1]!=0x03||(c[j+2]&0x3f)!=(reg*8+rm))continue;int m=c[j+2]>>6;U32 off=m==1?c[j+3]:m==2?u32(c+j+3):m==0?0:0xffffffffu;if(off<77*16&&off%16==0&&stride==off+8){if(slot>=0&&slot!=(int)(off/16))return -1;slot=(int)(off/16);}}}return g1&&g2&&g3?slot:-1;}
static int jacket(U32 c){return c==0xB82D0DBAu||c==0xAD664D61u||c==0x53D302D9u||c==0xE06D30CEu||c==0xECE2D351u||c==0x9DEBFCC2u||c==0x485EE834u||c==0x52B16A2Eu||c==0x995B4F19u||c==0xAC641C9Au||c==0x69BE105Fu||c==0x58FED40Cu;}
static int armor(U32 c){return c==0xF8BB65BEu||c==0xD61925EEu||c==0x67C09EC8u;}

/* Independent read-only diagnostic: compare the two lists described in the
   MetaPed notes. The second list is a hypothesis for visual-layer investigation,
   not a verified render list. Never write these structures or call game code. */
struct Piece {U32 item,cat; U64 entry,definition; U32 field1c,field20,field_valid;};
struct List {U32 status,n;struct Piece part[MAX_PARTS];};
struct Snapshot {U64 ped,model,obj,proxy;U32 ecs,body;U64 size;struct List main,alt;};
static struct Snapshot a,b,previous;
enum {LIST_UNKNOWN,LIST_OK,LIST_BAD_COUNT,LIST_BAD_ENTRY,LIST_CHANGED};
static int addr(U64 p,U64 delta,U64 *out){if(p<0x10000||p>0x7fffffffffffULL||delta>0x7fffffffffffULL-p)return 0;*out=p+delta;return 1;}
static int read_at(U64 p,U64 delta,void*out,U32 n){U64 q=0;return addr(p,delta,&q)&&readmem(q,out,n);}
static void read_list(U64 obj,U64 size,U32 countoff,U32 blockoff,struct List*l){
 U32 count=0,last=0;
 zero(l,sizeof *l);
 if(!read_at(obj,countoff,&count,4)){l->status=LIST_UNKNOWN;return;}
 if(count>MAX_PARTS||(count&&(U64)blockoff+8*((count+2)/3)>size)){l->status=LIST_BAD_COUNT;return;}
 for(U32 i=0;i<count;i++){
  U64 block=0,entry=0,def=0;U32 ids[2];
  if(!read_at(obj,blockoff+8*(i/3),&block,8)||!addr(block,0x28*(i%3),&entry)||!readmem(entry,&def,8)||!read_at(def,0x50,ids,8)||!ids[1]){
   zero(l,sizeof *l);l->status=LIST_BAD_ENTRY;return;
  }
  l->part[i].item=ids[0];l->part[i].cat=ids[1];l->part[i].entry=entry;l->part[i].definition=def;
 }
 if(!read_at(obj,countoff,&last,4)||last!=count){zero(l,sizeof *l);l->status=LIST_CHANGED;return;}
 l->n=count;l->status=LIST_OK;
}
static int snapshot_for(U64 game,int slot,struct Snapshot*t,U64 target,U64 active){
 U64 indices=0,pools=0,storage=0,verify=0;U32 stride=0,ecs=0;U16 dense=0,again=0;U8 type=0;
 zero(t,sizeof *t);
 t->ped=target;
 if((!target&&!read_at(game,PLAYER_GLOBAL,&t->ped,8))||!t->ped||
    !read_at(t->ped,0x30,&type,1)||type!=3||
    !read_at(t->ped,0x9c,&t->ecs,4)||(t->ecs&0x3e0000)!=0x60000)return 0;
 if(!read_at(game,ECS_STRIDE,&stride,4)||stride<=(U32)slot||stride>512||
    !read_at(game,ECS_INDICES,&indices,8)||!read_at(game,ECS_POOLS,&pools,8)||
    !read_at(indices,2*((U64)(t->ecs&0x1ffff)*stride+slot),&dense,2)||dense==0xffff||
    !read_at(pools,16*(U64)slot,&storage,8)||!read_at(pools,16*(U64)slot+8,&t->size,8)||
    t->size<0x170||t->size>0x10000||!addr(storage,t->size*dense,&t->obj))return 0;
 if(!read_at(t->ped,0x20,&t->model,8)||!read_at(t->model,0x264,&t->body,4))return 0;
 read_at(t->ped,0x28,&t->proxy,8); /* raw pointer evidence only */
 read_list(t->obj,t->size,0x160,0x168,&t->main);
 if(t->main.status!=LIST_OK||!t->main.n)return 0;
 read_list(t->obj,t->size,0x98,0xa0,&t->alt);
 U64 v=0;U32 d=0;
 return read_at(game,PLAYER_GLOBAL,&verify,8)&&verify==(target?active:t->ped)&&
 read_at(t->ped,0x9c,&ecs,4)&&ecs==t->ecs&&read_at(t->ped,0x20,&v,8)&&v==t->model&&read_at(t->model,0x264,&d,4)&&d==t->body&&
 read_at(game,ECS_STRIDE,&d,4)&&d==stride&&read_at(game,ECS_INDICES,&v,8)&&v==indices&&read_at(game,ECS_POOLS,&v,8)&&v==pools&&
 read_at(indices,2*((U64)(t->ecs&0x1ffff)*stride+slot),&again,2)&&again==dense&&
 read_at(pools,16*(U64)slot,&v,8)&&v==storage&&read_at(pools,16*(U64)slot+8,&v,8)&&v==t->size;
}
static int snapshot(U64 g,int s,struct Snapshot*t){return snapshot_for(g,s,t,0,0);}
static int list_eq(const struct List*x,const struct List*y,int pointers){
 if(x->status!=y->status||x->n!=y->n)return 0;
 for(U32 i=0;i<x->n;i++)if(x->part[i].item!=y->part[i].item||x->part[i].cat!=y->part[i].cat||
    (pointers&&(x->part[i].entry!=y->part[i].entry||x->part[i].definition!=y->part[i].definition)))return 0;
 return 1;
}
static int identity_eq(const struct Snapshot*x,const struct Snapshot*y){return x->ped==y->ped&&x->ecs==y->ecs&&x->model==y->model&&x->body==y->body&&x->obj==y->obj&&x->size==y->size;}
static const char*status(U32 s){return s==LIST_OK?"OK":s==LIST_BAD_COUNT?"BAD_COUNT":s==LIST_BAD_ENTRY?"BAD_ENTRY":s==LIST_CHANGED?"CHANGED":"UNREADABLE";}
static U32 kind_count(const struct List*l,int is_armor){U32 n=0;if(l->status==LIST_OK)for(U32 i=0;i<l->n;i++)if(l->part[i].item&&(is_armor?armor(l->part[i].cat):jacket(l->part[i].cat)))n++;return n;}
static void bytes_log(H f,const U8*bytes,U32 n){char b[257];if(n>128)return;for(U32 i=0;i<n;i++){b[2*i]=digits[bytes[i]>>4];b[2*i+1]=digits[bytes[i]&15];}b[n*2]=0;logtext(f,b);}
static void raw_stable(H f,U64 base,U32 delta,U32 n,const char *label){
 U8 x[128],y[128];logtext(f,label);logtext(f,"=");
 if(n>sizeof x||!read_at(base,delta,x,n)||!read_at(base,delta,y,n)){logtext(f,"UNREADABLE\r\n");return;}
 if(!same(x,y,n)){logtext(f,"UNSTABLE\r\n");return;}
 bytes_log(f,x,n);logtext(f,"\r\n");
}
static U64 qword(const U8*p){return (U64)u32(p)|((U64)u32(p+4)<<32);}
static int address_add(U64 base,U64 off,U64*result){if(base<0x10000||base>0x7fffffffffffULL||off>0x7fffffffffffULL-base)return 0;*result=base+off;return 1;}
struct DbResult{U32 status,item,record_id,index,pack_owner,depth,record_words[4];U64 group_addr,record_addr;};
enum{DB_UNKNOWN=0,DB_NOT_FOUND=1,DB_RECORD_MISMATCH=2,DB_PACK_MISSING=3,DB_PACK_MATCH=4,DB_LIMIT=5};
static int db_lookup(const U8*h,U32 item,U32 stride,U64*record,U32*index,U64*group){
 U32 n=u32(h+0x18);U64 map=qword(h+0x20),records=qword(h+0x10);if(h[0x28]!=1||!n||n>0x100000u||(n&(n-1))||!map||!records)return -1;
 U32 initial=(item>>7)&(n-1),tag=item&0x7f;for(U32 probe=0;probe<n&&probe<64;probe++){
  U64 addr;U8 bytes[208];if(!address_add(map,(U64)((initial+probe)&(n-1))*208,&addr)||!readmem(addr,bytes,sizeof bytes))return -1;
  int empty=0;for(U32 j=0;j<16;j++){
   if(bytes[j]==0x80)empty=1;
   if(bytes[j]==tag&&u32(bytes+16+j*12)==item){U32 i=u32(bytes+20+j*12);if(i>=0x100000u||!address_add(records,(U64)i*stride,record))return -1;*index=i;*group=addr;return 1;}
  }if(empty)return 0;
 }return -2;
}

/* Interpret only known item categories; IDs are category hashes, not item names. */
static const char* upper_kind(U32 c){
 switch(c){
 case 0xB82D0DBA:case 0xAD664D61:case 0x53D302D9:return "JACKET";
 case 0xE06D30CE:case 0xECE2D351:case 0x9DEBFCC2:return "COAT";
 case 0x70D4BE6A:case 0x0818A780:case 0x7C3C43E7:return "HOODIE";
 case 0x690FFEE0:case 0x2CAA4535:case 0x332E92D8:return "SWEATSHIRT";
 case 0x1B3E549C:case 0xD0C4E8D3:case 0xC4F25EB5:return "SHIRT";
 case 0x4DA2C7F1:case 0x26987065:case 0x0035EE56:return "TOP";
 case 0xB7174333:case 0x2530336D:case 0x1D36A415:return "TSHIRT";
 case 0x3F50F104:case 0xCDC8E407:case 0xC18815D6:return "TANKTOP";
 case 0x485EE834:case 0x52B16A2E:case 0x995B4F19:return "VEST";
 case 0xAC641C9A:case 0x69BE105F:case 0x58FED40C:return "GILET";
 case 0x34596CE1:case 0xB094E700:case 0x05DCC7A8:return "BASETOP";
 case 0x3817131D:case 0xCFDFF07D:case 0x71D870AD:return "BODYUPPER";
 case 0xF8BB65BE:case 0xD61925EE:case 0x67C09EC8:return "ARMOR_TORSO";
 case 0x23858DCE:case 0xDF42DDF8:case 0x12805080:return "ARMOR_ARM";
 case 0x8E88BCDE:case 0xF31023B4:case 0xD8814344:return "ARMOR_LEG";
 default:return 0;
 }
}
static void item_db_log(H f,U32 body,struct Piece*p,int exclusion){
 U32 item=p->item;
 U64 global=game_base+(exclusion?0x0AB56730u:0x0AB566C0u),root=0,again=0,ha=0,r1=0,r2=0,g1=0,g2=0;
 U32 i1=0,i2=0,n=exclusion?80:88;U8 h[48],h2[48],r[88],r_again[88];
 logtext(f,exclusion?"    GLOBAL_EXCLUSION_NOT_PAIRWISE item=":"    ITEM_DATABASE item=");hex(f,item,8);logtext(f," result=");
 if(!game_base||!body_layout_ok||(exclusion?!exclusion_layout_ok:!db_layout_ok)||!body||
    !readmem(global,&root,8)||!addr(root,48*(U64)(body!=0xF6A70676u),&ha)||!readmem(ha,h,48))goto unknown;
 int a=db_lookup(h,item,n,&r1,&i1,&g1),b=db_lookup(h,item,n,&r2,&i2,&g2);
 if(a!=b||r1!=r2||i1!=i2||g1!=g2||a<0)goto unknown;
 if(a==1&&(!readmem(r1,r,n)||!readmem(r1,r_again,n)||!same(r,r_again,n)||u32(r)!=item))goto unknown;
 if(!readmem(global,&again,8)||again!=root||!readmem(ha,h2,48)||!same(h,h2,48))goto unknown;
 if(a==0){logtext(f,"NOT_LISTED\r\n");return;}
 logtext(f,"RECORD_MATCH raw=");bytes_log(f,r,n);logtext(f,"\r\n");
 if(!exclusion&&u32(r+0x18)==p->cat){
  p->field1c=u32(r+0x1c);p->field20=u32(r+0x20);p->field_valid=1;
  logtext(f,"    FIELD_1C item=");hex(f,item,8);logtext(f," value=");hex(f,p->field1c,8);logtext(f," field20=");hex(f,p->field20,8);logtext(f," SEMANTICS_UNCONFIRMED\r\n");
 }else if(!exclusion)logtext(f,"    FIELD_1C_CATEGORY_MISMATCH\r\n");
 return;
 unknown:logtext(f,"UNKNOWN_OR_UNVERIFIED\r\n");
}
static struct Snapshot baseline;
static U32 baseline_seq,baseline_tick,observed_seq;
static void pair_item(H f,const char*action,const struct Piece*p){
 logtext(f,action);logtext(f," cat=");hex(f,p->cat,8);logtext(f," item=");hex(f,p->item,8);
 const char*k=upper_kind(p->cat);if(k){logtext(f," kind=");logtext(f,k);}logtext(f,"\r\n");
}
/* Exact identities matched as multisets; never dereference removed item pointers. */
static void field_pair(H f,const struct Piece*p,const struct List*y,int retained){
 if(!upper_kind(p->cat)||armor(p->cat)||!p->item)return;
 for(U32 i=0;i<y->n;i++){
  const struct Piece*q=&y->part[i];if(!armor(q->cat)||!q->item)continue;
  logtext(f,"  CATEGORY_PAIR garment_cat=");hex(f,p->cat,8);logtext(f," armor_cat=");hex(f,q->cat,8);
  logtext(f," garment=");hex(f,p->item,8);logtext(f," armor=");hex(f,q->item,8);
  logtext(f,retained?" outcome=RETAINED":" outcome=REMOVED");logtext(f," OBSERVED_NOT_RULE\r\n");
  logtext(f,"  FIELD_PAIR item=");hex(f,p->item,8);logtext(f," armor=");hex(f,q->item,8);
  logtext(f,retained?" outcome=RETAINED":" outcome=REMOVED");
  if(!p->field_valid||!q->field_valid)logtext(f," relation=UNKNOWN");
  else{
   logtext(f," item_1c=");hex(f,p->field1c,8);logtext(f," armor_1c=");hex(f,q->field1c,8);
   logtext(f,p->field1c==q->field1c?(p->field1c?" relation=EQUAL_NONZERO":" relation=BOTH_ZERO"):" relation=DIFFERENT");
   logtext(f," item_20=");hex(f,p->field20,8);logtext(f," armor_20=");hex(f,q->field20,8);
  }
  logtext(f," NOT_CAUSAL_PROOF\r\n");
 }
}
static void pair_log(H f,const struct Snapshot*t,U32 seq,U32 tick,int settled){
 const struct List*x=&baseline.main,*y=&t->main;U8 used[MAX_PARTS];zero(used,sizeof used);
 if(!kind_count(y,1)){
  if(!settled)return;observed_seq=0;
  copy(&baseline,t,sizeof baseline);baseline_seq=seq;baseline_tick=tick;
  logtext(f,"PAIR_BASELINE seq=");hex(f,seq,4);logtext(f," NO_TORSO_ARMOR\r\n");return;
 }
 if(!baseline_seq||!identity_eq(&baseline,t)){if(!settled)return;logtext(f,"PAIR_RESULT: NO_MATCHING_SETTLED_BASELINE\r\n");baseline_seq=0;return;}
 if(!settled&&observed_seq)return;
 if(!settled)observed_seq=seq;
 logtext(f,settled?"PAIR_RESULT baseline_seq=":"PAIR_OBSERVED_TRANSIENT baseline_seq=");hex(f,baseline_seq,4);logtext(f," armor_seq=");hex(f,seq,4);logtext(f," elapsed500ms=");hex(f,tick-baseline_tick,8);logtext(f," PRIMARY_RECORDS_NOT_VISUAL_PROOF\r\n");
 U32 removed=0,retained=0,added=0;
 for(U32 i=0;i<x->n;i++){
  const struct Piece*p=&x->part[i];U32 j=0;
  for(;j<y->n;j++)if(!used[j]&&p->item==y->part[j].item&&p->cat==y->part[j].cat){used[j]=1;break;}
  field_pair(f,p,y,j<y->n);
  if(j==y->n){pair_item(f,"  REMOVED",p);removed++;}
  else if(upper_kind(p->cat)){pair_item(f,"  RETAINED_UPPER",p);retained++;}
 }
 for(U32 j=0;j<y->n;j++)if(!used[j]){pair_item(f,"  ADDED",&y->part[j]);added++;}
 logtext(f,"PAIR_COUNTS removed=");hex(f,removed,4);logtext(f," retained_upper=");hex(f,retained,4);logtext(f," added=");hex(f,added,4);logtext(f,"\r\n");
 if(settled)baseline_seq=0; /* consume settled baseline once */
}
static void list_log(H f,struct List*l,const char*name,int detailed,U32 body){
 logtext(f,name);logtext(f," status=");logtext(f,status(l->status));logtext(f," count=");hex(f,l->n,4);
 logtext(f," jacket=");hex(f,kind_count(l,0),2);logtext(f," armor=");hex(f,kind_count(l,1),2);logtext(f,"\r\n");
 if(l->status!=LIST_OK)return;
 /* All item/category identities, no asset content. */
 for(U32 i=0;i<l->n;i++){
  struct Piece*p=&l->part[i];logtext(f,"  ");hex(f,i,3);logtext(f," cat=");hex(f,p->cat,8);logtext(f," item=");hex(f,p->item,8);
  if(upper_kind(p->cat)){logtext(f," ");logtext(f,upper_kind(p->cat));}
  logtext(f,"\r\n");
  if(detailed&&upper_kind(p->cat)&&p->item){
   U64 rec=0,again=0;U32 ids[2]={0};
   if(!read_at(p->definition,0x50,ids,8)||ids[0]!=p->item||ids[1]!=p->cat){logtext(f,"    DETAIL_STALE\r\n");continue;}
   raw_stable(f,p->entry,0,0x28,"    ENTRY_00_27");
   raw_stable(f,p->definition,0,0x58,"    DEFINITION_00_57");
   if(read_at(p->entry,8,&rec,8)&&read_at(p->entry,8,&again,8)&&rec==again&&rec)raw_stable(f,rec,0,0x14,"    RECORD_00_13");
   else logtext(f,"    RECORD_UNAVAILABLE\r\n");
   item_db_log(f,body,p,0);item_db_log(f,body,p,1);
  }
 }
}
static void sample_log(H f,struct Snapshot*t,U32 sequence,U32 tick,const char*reason){
 logtext(f,"\r\nSNAPSHOT seq=");hex(f,sequence,4);logtext(f," tick500ms=");hex(f,tick,8);logtext(f," reason=");logtext(f,reason);logtext(f,"\r\n");
 logtext(f,"PLAYER ecs=");hex(f,t->ecs,8);logtext(f," body=");hex(f,t->body,8);logtext(f," MetaPed stride=");hex(f,t->size,8);logtext(f," proxy_raw=");hex(f,t->proxy,16);logtext(f,"\r\n");
 list_log(f,&t->main,"PRIMARY_160",1,t->body);
 list_log(f,&t->alt,"SECONDARY_98",1,t->body);
 if(t->alt.status==LIST_OK){
  logtext(f,list_eq(&t->main,&t->alt,0)?"LIST_RELATION: SAME_ORDERED_IDENTITIES\r\n":"LIST_RELATION: DIFFERENT_IDENTITIES_OR_ORDER\r\n");
  if(kind_count(&t->main,1)&&!kind_count(&t->main,0)&&kind_count(&t->alt,0))logtext(f,"VISUAL_HYPOTHESIS: JACKET_ONLY_IN_SECONDARY_LIST (NOT PROOF OF RENDERING)\r\n");
 }else logtext(f,"LIST_RELATION: UNKNOWN\r\n");
 /* No generic traversal of pointers. Bounded header windows only. */
}
static void header_log(H f,const struct Snapshot*t){
 raw_stable(f,t->obj,0,0x70,"METAPED_000_06F");
 raw_stable(f,t->obj,0x70,0x70,"METAPED_070_0DF");
 raw_stable(f,t->obj,0xe0,0x70,"METAPED_0E0_14F");
 if(t->size>=0x1e0)raw_stable(f,t->obj,0x150,0x80,"METAPED_150_1CF");
 if(t->size>=0x380)raw_stable(f,t->obj,0x330,0x50,"METAPED_330_37F");
 if(t->size>=0x3d0)raw_stable(f,t->obj,0x380,0x50,"METAPED_380_3CF");
}
/* Bounded fingerprints from documented MetaPed routine entry points. No calls,
   no inferred ABI. Bytes are only emitted when the base build matches. */
static int category_path_verified;
static void category_path(H f,U64 game){
 static const U8 path[]={0x48,0x8d,0x8e,0xc8,0,0,0,0x4c,0x8d,0x44,0x24,0x20,0xc5,0xf8,0x29,0x02,0xe8,0xb5,0x11,0xe1,0xfe};
 static const U8 loop[]={0x44,0x8b,0xb1,0x98,0,0,0,0x41,0xff,0xce};
 static const U8 compare[]={0x45,0x8b,0x40,0x54,0x46,0x39,0x04,0x0a};
 static const U8 remove[]={0xe8,0x88,0xfd,0xff,0xff,0x48,0x89,0xd9,0x89,0xc2,0xe8,0x6e,0xb0,0x08,0xff};
 int a=check(f,game,0x039988D6,path,sizeof path,"Category wrapper subobject +C8");
 int b=check(f,game,0x027A9AB0,loop,sizeof loop,"Category walker count +98");
 int c=check(f,game,0x027A9B15,compare,sizeof compare,"Category walker definition +54 compare");
 int d=check(f,game,0x027A9B63,remove,sizeof remove,"Category matched item removal path");
 category_path_verified=a&&b&&c&&d;
 if(!category_path_verified){logtext(f,"CATEGORY_PATH_UNVERIFIED\r\n");return;}
 logtext(f,"CATEGORY_PATH_VERIFIED subobject+C8 count+98=primary+160; category definition+54; NO_CALL\r\n");
}
/* Bounded read-only high-rate topology sampling. 50 ms nominal sleep, not
   an atomic capture. Full snapshot/DB scans remain at the slower cadence. */
#define FAST_LIMIT 128u
#define FAST_BLOCKS ((FAST_LIMIT+2)/3)
#define FAST_SAMPLES 2400u
#define FAST_EVENT_CAP 160u
#define FAST_TARGETS 16u
struct FastPoint {U32 count,alt,nb,valid_header;U64 blocks[FAST_BLOCKS],defs[FAST_LIMIT],records[FAST_LIMIT];U8 tail[16];U32 ids[FAST_TARGETS][3],nid;};
static struct FastPoint fp,oldfp;
static struct Snapshot owner;
static U32 fast_on,fast_started,fast_tick,fast_events,fast_good,fast_bad,fast_have,fast_gap,fast_jacket_index,cycle_armor_seen,cycle_reported;
static int owner_matches(U64 game,int slot,const struct Snapshot*o){
 U64 p=0,m=0,indices=0,pools=0,storage=0,size=0,resolved=0;U32 ecs=0,stride=0,body=0;U16 dense=0;
 return read_at(game,PLAYER_GLOBAL,&p,8)&&p==o->ped&&read_at(p,0x9c,&ecs,4)&&ecs==o->ecs&&
 read_at(p,0x20,&m,8)&&m==o->model&&read_at(m,0x264,&body,4)&&body==o->body&&
 read_at(game,ECS_STRIDE,&stride,4)&&stride>(U32)slot&&stride<=512&&read_at(game,ECS_INDICES,&indices,8)&&
 read_at(game,ECS_POOLS,&pools,8)&&read_at(indices,2*((U64)(ecs&0x1ffff)*stride+slot),&dense,2)&&dense!=0xffff&&
 read_at(pools,16*(U64)slot,&storage,8)&&read_at(pools,16*(U64)slot+8,&size,8)&&size==o->size&&
 addr(storage,size*dense,&resolved)&&resolved==o->obj;
}
static U32 fast_read(U64 game,int slot,struct FastPoint*s){
 U32 n=0,again=0;U64 bt[FAST_BLOCKS];zero(s,sizeof *s);
 if(!owner_matches(game,slot,&owner))return 1;
 if(!read_at(owner.obj,0x160,&n,4))return 2;
 s->count=n;s->nb=(n+2)/3;
 if(n>FAST_LIMIT||0x168ull+8ull*s->nb>owner.size)return 3;
 s->alt=0xffffffffu;read_at(owner.obj,0x98,&s->alt,4);
 if(owner.size>=0x340&&read_at(owner.obj,0x330,s->tail,16))s->valid_header=1;
 if(s->nb&&!read_at(owner.obj,0x168,s->blocks,8*s->nb))return 2;
 for(U32 k=0;k<s->nb;k++){
  U8 block[120];U32 len=s->count-3*k;if(len>3)len=3;
  if(!readmem(s->blocks[k],block,40*len))return 4;
  for(U32 i=0;i<len;i++){s->defs[k*3+i]=qword(block+40*i);s->records[k*3+i]=qword(block+40*i+8);}
 }
 // Sample identities around original jacket position and tail; do not assume
 // that the selected slots still correspond to the same articles.
 for(U32 i=0;i<n;i++)if((i+3>=fast_jacket_index&&i<=fast_jacket_index+3)||i+6>=n){
  U32*id=s->ids[s->nid++];id[0]=i;
  if(!read_at(s->defs[i],0x50,id+1,8)){id[1]=0;id[2]=0;}
 }
 if(!read_at(owner.obj,0x160,&again,4)||again!=n||
 (s->nb&&(!read_at(owner.obj,0x168,bt,8*s->nb)||!same((const U8*)bt,(const U8*)s->blocks,8*s->nb)))||
 !owner_matches(game,slot,&owner))return 5;
 return 0;
}
/* Separate nominal 10 ms marker poll. Unknown object layout: bounded raw data
   reads only, at most twelve depth-two, readable non-executable child candidates.
   No interpretation as a future outfit until verified. */
#define MARKER_CAP 48u
#define REF_BYTES 256u
#define CHILD_CAP 12u
#define GRAPH_DEPTH 2u
#define GRAPH_ATTEMPTS 48u
struct RefCapture {U64 addr;U32 n,status;U8 bytes[REF_BYTES];};
static struct RefCapture refs[1+CHILD_CAP];
static U32 ref_parent[1+CHILD_CAP],ref_depth[1+CHILD_CAP],ref_off[1+CHILD_CAP];
static U8 marker_last[16],marker_attempt_header[16];
static U32 marker_attempt_have,marker_attempt_count;
static U32 marker_have,marker_gap,marker_ticks,marker_events,marker_stable,marker_unstable,marker_limited;
static U32 capture_ref(U64 p,struct RefCapture*r){
 struct MBI m;U8 second[REF_BYTES];zero(r,sizeof *r);r->addr=p;
 if(p<0x10000||p>0x7fffffffffffULL||p%8)return r->status=1;
 if(VirtualQuery((void*)p,&m,sizeof m)!=sizeof m||m.state!=0x1000||p<m.base||p-m.base>=m.size||
    (m.protect&0x100)||((m.protect&0xff)!=2&&(m.protect&0xff)!=4&&(m.protect&0xff)!=8))return r->status=2;
 U64 left=m.size-(p-m.base);U32 n=left>REF_BYTES?REF_BYTES:(U32)left;n&=~7u;
 if(n<16||!readmem(p,r->bytes,n)||!readmem(p,second,n))return r->status=3;
 if(!same(r->bytes,second,n))return r->status=4;
 r->n=n;return 0;
}
static const char*ref_status(U32 s){return s==0?"STABLE_BYTES":s==1?"INVALID_OR_UNALIGNED":s==2?"NOT_READABLE_DATA_REGION":s==3?"READ_FAILED_OR_SHORT":"UNSTABLE_BYTES";}
static const char*hash_kind(U32 v){
 if(!v)return 0;
 for(U32 i=0;i<owner.main.n;i++)if(owner.main.part[i].item==v)return jacket(owner.main.part[i].cat)?"BASELINE_JACKET_ITEM":upper_kind(owner.main.part[i].cat)?"BASELINE_UPPER_ITEM":"BASELINE_OTHER_ITEM";
 if(jacket(v))return "KNOWN_JACKET_CATEGORY";
 if(armor(v))return "KNOWN_ARMOR_CATEGORY";
 if(v==0x63EEBFA8u)return "PRIOR_TEST_ARMOR_ITEM";
 return 0;
}
static void ref_log(H f,struct RefCapture*r,U32 ordinal,U32 source_off){
 logtext(f,"REBUILD_REF ordinal=");hex(f,ordinal,1);logtext(f," parent=");hex(f,ref_parent[ordinal],2);logtext(f," depth=");hex(f,ref_depth[ordinal],1);logtext(f," source_off=");hex(f,source_off,4);logtext(f," address=");hex(f,r->addr,16);logtext(f," status=");logtext(f,ref_status(r->status));logtext(f," size=");hex(f,r->n,4);logtext(f,"\r\n");
 if(r->status)return;
 for(U32 x=0;x<r->n;x+=128){U32 n=r->n-x;if(n>128)n=128;logtext(f,"  REF_BYTES off=");hex(f,x,4);logtext(f," data=");bytes_log(f,r->bytes+x,n);logtext(f,"\r\n");}
 U32 hits=0;
 for(U32 x=0;x+4<=r->n&&hits<32;x+=4){
  U32 v=u32(r->bytes+x);const char*k=hash_kind(v);if(!k)continue;
  logtext(f,"  REF_HASH_MATCH off=");hex(f,x,4);logtext(f," hash=");hex(f,v,8);logtext(f," kind=");logtext(f,k);logtext(f," RAW_MATCH_NOT_SEMANTICS\r\n");hits++;
 }
 for(U32 x=0;x+8<=r->n&&hits<32;x+=8){
  U64 v=qword(r->bytes+x);if(!v)continue;
  U32 d=0,rec=0,base_def=0;for(U32 i=0;i<oldfp.count;i++){d|=oldfp.defs[i]==v;rec|=oldfp.records[i]==v;}for(U32 i=0;i<owner.main.n;i++)base_def|=owner.main.part[i].definition==v;
  if(!d&&!rec&&!base_def)continue;
  logtext(f,"  REF_POINTER_MATCH off=");hex(f,x,4);logtext(f," value=");hex(f,v,16);logtext(f,base_def?" baseline_definition":d?" prior_definition":" prior_record");logtext(f," RAW_MATCH_NOT_OWNERSHIP\r\n");hits++;
 }
}
/* Alpha.14 exposed a contiguous run of baseline IDs at +60, stride 8,
   and a second adjacent header at +340. Read a bounded region, independently
   validate each chunk, and match the first word of each hypothesized pair.
   No assumption about array length, allocation ownership, or pack semantics. */
#define LANE_BYTES 768u
#define LANE_CHUNK 128u
#define LANE_CAP 32u
struct Lane {U8 last[16];U32 have,age,events;};
static struct Lane lanes[2];
static U32 item_matches(const struct List*l,U32 id,U32*j,U32*a){
 U32 n=0;if(!id||l->status!=LIST_OK)return 0;
 for(U32 i=0;i<l->n;i++)if(l->part[i].item==id){n++;*j|=jacket(l->part[i].cat);*a|=armor(l->part[i].cat);}
 return n;
}
static void lane_capture(H f,U64 game,int slot,U32 k,U32 off,const U8*h){
 U64 p=qword(h+8);struct MBI m;U8 buf[LANE_BYTES],r[LANE_CHUNK],again[16];U32 good=0,bad=0,n=0;
 if(p>=0x10000&&p<=0x7fffffffffffULL&&p%8==0&&VirtualQuery((void*)p,&m,sizeof m)==sizeof m&&m.state==0x1000&&
    p>=m.base&&p-m.base<m.size&&!(m.protect&0x100)&&((m.protect&0xff)==2||(m.protect&0xff)==4||(m.protect&0xff)==8)){
  U64 left=m.size-(p-m.base);n=left>LANE_BYTES?LANE_BYTES:(U32)left;n&=~7u;
  for(U32 x=0;x<n;x+=LANE_CHUNK){U32 len=n-x;if(len>LANE_CHUNK)len=LANE_CHUNK;U32 bit=1u<<(x/LANE_CHUNK);
    if(read_at(p,x,buf+x,len)&&read_at(p,x,r,len)&&same(buf+x,r,len))good|=bit;else bad|=bit;
  }
 }
 int stable=owner_matches(game,slot,&owner)&&read_at(owner.obj,off,again,16)&&same(h,again,16);
 logtext(f,"LANE_CAPTURE lane=");hex(f,k,1);logtext(f," tick=");hex(f,marker_ticks,8);logtext(f," age=");hex(f,lanes[k].age,4);
 logtext(f," generation=");hex(f,u32(h),8);logtext(f," pending=");hex(f,u32(h+4),8);
 logtext(f," ptr=");hex(f,p,16);logtext(f," good_chunks=");hex(f,good,2);logtext(f," bad_chunks=");hex(f,bad,2);
 logtext(f,stable?" HEADER_STABLE":" HEADER_CHANGED");logtext(f," REGION_BOUNDED_NOT_ALLOCATION_PROOF\r\n");
 if(!stable)return;
 U32 base_hits=0,current_hits=0,jackets=0,armors=0,run=0,best=0,known=0;U8 matched[FAST_LIMIT];zero(matched,sizeof matched);
 for(U32 x=0x60;x+8<=n;x+=8){
  if(!(good&(1u<<(x/LANE_CHUNK)))){run=0;continue;}
  U32 id=u32(buf+x),word=u32(buf+x+4),bj=0,ba=0,cj=0,ca=0;
  U32 b=item_matches(&owner.main,id,&bj,&ba),c=item_matches(&previous.main,id,&cj,&ca);
  if(b){for(U32 q=0;q<owner.main.n;q++)if(owner.main.part[q].item==id)matched[q]=1;}
  U32 a=ba||ca||id==0x63EEBFA8u,j=bj||cj;
  base_hits+=b!=0;current_hits+=c!=0;jackets+=j;armors+=a;
  if(b||c||a){known++;run++;if(run>best)best=run;
   // Compact dump of known pairs only, each individually labelled a match.
   logtext(f,"  LANE_PAIR off=");hex(f,x,4);logtext(f," item=");hex(f,id,8);logtext(f," companion=");hex(f,word,8);
   logtext(f," baseline=");hex(f,b!=0,1);logtext(f," last_snapshot=");hex(f,c!=0,1);logtext(f," jacket=");hex(f,j,1);logtext(f," armor=");hex(f,a,1);logtext(f," RAW_PAIR_MATCH\r\n");
  }else run=0;
 }
 U32 unique=0;for(U32 q=0;q<owner.main.n;q++)unique+=matched[q]!=0;
 logtext(f,"LANE_PAIR_SUMMARY lane=");hex(f,k,1);logtext(f," known_pairs=");hex(f,known,4);logtext(f," baseline_pairs=");hex(f,base_hits,4);logtext(f," baseline_slots_matched=");hex(f,unique,4);
 logtext(f," last_snapshot_pairs=");hex(f,current_hits,4);logtext(f," jacket_pairs=");hex(f,jackets,4);logtext(f," armor_pairs=");hex(f,armors,4);logtext(f," longest_run=");hex(f,best,4);logtext(f," NO_ARRAY_SEMANTICS_PROVEN\r\n");
 if(good&1){logtext(f,"  LANE_PREFIX bytes=");bytes_log(f,buf,n<128?n:128);logtext(f,"\r\n");}
}
static void lane_sample(H f,U64 game,int slot){
 for(U32 k=0;k<2;k++){
  struct Lane*l=&lanes[k];U32 off=0x330+16*k;U8 h[16];
  if(l->events>=LANE_CAP||owner.size<off+16||!read_at(owner.obj,off,h,16))continue;
  if(!l->have||!same(l->last,h,16)){copy(l->last,h,16);l->have=1;l->age=0;}
  else if(l->age<21)l->age++;
  // Revisit same header three times, even when its pointed data changes in place.
  if(l->age!=0&&l->age!=1&&l->age!=5&&l->age!=20)continue;
  if(!qword(h+8)||!owner_matches(game,slot,&owner))continue;
  l->events++;lane_capture(f,game,slot,k,off,h);
 }
}
static const U8 exact_sig0[]={0x48,0x81,0xc1,0x30,0x03,0x00,0x00,0x8b,0x96,0x44,0x03,0x00,0x00,0x8b,0x86,0x34,0x03,0x00,0x00,0x4c,0x8b,0x86,0x48,0x03,0x00};
static const U8 exact_sig1[]={0x49,0x69,0xd4,0x60,0x01,0x00,0x00};
static const U8 exact_sig2[]={0x49,0x89,0xf8,0x49,0x8d,0x4d,0x60,0x48,0x8d,0x94,0x24,0xb0,0x00,0x00,0x00,0x49,0xc1,0xe0,0x02,0xc5,0xf8,0x77};
static const U8 exact_sig3[]={0x21,0xd0,0x4c,0x8b,0x1d,0x94,0xd3,0x11,0x05,0x48,0x6b,0xd0,0x38};
static const U8 exact_sig4[]={0x8b,0x0d,0xa6,0x8c,0x9c,0x02,0x48,0x8b,0x05,0xab,0x8c,0x9c,0x02,0x41,0x89,0xca,0x44,0x8d,0x49,0x01,0x45,0x21,0xc2,0x46,0x8b,0x14,0x90,0x45};
static const U8 exact_sig5[]={0x8b,0x0d,0x80,0x1e,0x9d,0x02,0x48,0x8b,0x05,0x85,0x1e,0x9d,0x02,0x41,0x89,0xca,0x44,0x8d,0x49,0x01,0x45,0x21,0xc2,0x46,0x8b,0x14,0x90,0x45};
/* Independent gates: one fingerprint failure must not disable unrelated
   confirmed observations. Keep exact gates separate from legacy diagnostics. */
static const U8 exact_sig6[]={0x41,0x8b,0x85,0x8c,0x01,0x00,0x00};
static const U8 exact_sig7[]={0x45,0x8b,0xb5,0x74,0x02,0x00,0x00,0x49,0x8b,0x9d,0x90,0x01,0x00,0x00,0x49,0x8b,0xad,0x78,0x02,0x00,0x00};
static const U8 exact_sig8[]={0x49,0x89,0x7c,0x13,0x18,0x4d,0x89,0x4c,0x13,0x20,0x49,0x89,0x74,0x13,0x28};
static const U8 exact_sig9[]={0x8b,0x03,0x4c,0x89,0xf9,0x49,0x89,0xed,0x41,0x39,0x45,0x50};
static int verified_layout,verified_arrays,verified_q0,verified_q1,verified_outfit;
static const U8 dedup_sig0[]={0x48,0x83,0xec,0x20,0xe8,0xe1,0xfb,0xff,0xff,0x48,0x83,0xc4,0x20,0x8a,0x9e,0x08,0x01,0x00,0x00};
static const U8 dedup_sig1[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x56,0x57,0x53,0xb8,0x88,0x60,0x00,0x00};
static const U8 dedup_sig2[]={0x8b,0x96,0x14,0x01,0x00,0x00,0x48,0x85,0xd2,0x0f,0x84,0x95,0x01,0x00,0x00,0x48,0x8b,0x86,0x18,0x01,0x00,0x00};
static const U8 dedup_sig3[]={0x8b,0x86,0x14,0x01,0x00,0x00,0xff,0xc8,0x89,0x86,0x14,0x01,0x00,0x00};
static const U8 dedup_sig4[]={0x48,0x89,0xd9,0x48,0x89,0xfa,0xe8,0xb0,0x06,0xfe,0xff,0x48,0x89,0xd9,0xe8,0x48,0xc2,0xff,0xff};
static const U8 dedup_sig5[]={0x8b,0x42,0x08,0x89,0x81,0x08,0x01,0x00,0x00,0x48,0x8b,0x02,0x48,0x89,0x81,0x00,0x01,0x00,0x00};
#define DEDUP_SITE 0x02791fcau
#define DEDUP_TARGET 0x02791bb0u
#define DEDUP_LIMIT 128u
struct DedupState {U8 key[12]; U32 count,j,b,t; U32 ji,bi,ti; U32 valid;};
struct DedupEvent {U64 descriptor;struct DedupState pre,post;};
static struct DedupEvent dedup_events[DEDUP_LIMIT];
static U8 dedup_rows[256*24];
static U32 dedup_lock,dedup_enabled,dedup_count,dedup_printed,dedup_calls,dedup_dropped;
static U64 dedup_aligned,dedup_old,dedup_new;
static int dedup_installed;
/* Alpha.23/24 live descriptor pairs. Only the active stable jacket is eligible.
   AA9DECEF is experimental: native call must satisfy the same proven ABI/pack gates. */
struct OutfitRecipe {U32 j,b,root,variant,count,shirt,native_only;};
static const struct OutfitRecipe recipes[]={
 {0x758B2DE7u,0x63EEBFA8u,0x2ECA5F61u,0xDAAA77F9u,77,0x467C46A1u,0},
 {0x758B2DE7u,0x63EEBFA8u,0xE356C763u,0xDAAA77F9u,77,0x467C46A1u,0},
 {0x758B2DE7u,0x63EEBFA8u,0x3D00FBCEu,0x2970F125u,78,0x467C46A1u,0},
 {0x2520B585u,0x63EEBFA8u,0x3D00FBCEu,0xF8199576u,66,0,0},
 {0xCE38AC7Fu,0xAA9DECEFu,0x2ECA5F61u,0x8520D178u,66,0,0},
 {0x54763C5Cu,0xAA9DECEFu,0xEF6B60A4u,0xCF7AFD91u,73,0,0},
 /* Alpha.24 live source candidate 05: Lucia, 70 rows before armor. */
 {0x54763C5Cu,0xAA9DECEFu,0x2ECA5F61u,0x434154FAu,72,0,0},
 /* Candidate 02 already contained both items at the native filter.
    Forward the armor call once; authorize only the subsequently observed exact pair. */
 {0x758B2DE7u,0x63EEBFA8u,0xEF6B60A4u,0x0700DCBAu,78,0x467C46A1u,1}
};
#define RECIPE_N (sizeof recipes/sizeof recipes[0])
static U32 active_jacket,active_shirt,source_recipe_mask;
static U32 layer_jacket,layer_armor;
static int recipe_index(U32 j,U32 b,U32 root,U32 variant){
 for(U32 i=0;i<RECIPE_N;i++)if(recipes[i].j==j&&recipes[i].b==b&&recipes[i].root==root&&recipes[i].variant==variant)return (int)i;
 return -1;
}
static U64 dynamic_key[2];
static U32 dynamic_hits;
/* Known torso armor only. Unknown items pass through unchanged. */
static int armor_slot(U32 id){
 switch(id){
 case 0xCF6B169Fu:
 case 0x3CB0712Cu:
 case 0xEBE5BBEEu:
 case 0xE11D3A03u:
 /* VISE 1.2.0 Body Armor variants */
 case 0x2A434C52u:
 case 0xA51741F8u:
 case 0x92501C6Au:
 case 0x03FC7FC1u:
 case 0x63EEBFA8u:
 case 0x8B1E35E0u:
 case 0xAB4AAD24u:
 case 0x376EB31Cu:
 case 0x5599FB5Bu:
 case 0x22887958u:
 case 0xA49208A6u:
 case 0x95C86B13u:
 case 0x0A366B46u:
 case 0xB6190F0Cu:
 case 0xF15DF5EAu:
 case 0x20BD8EB6u:
 case 0x3754F40Bu:
 case 0xC361C738u:
 case 0x5EEAFD66u:
 case 0xE6DBB01Bu:
 case 0xE4E69D15u:
 case 0x49ABD2E8u:
 case 0x63E05668u:
  return 0;
 /* VISE 1.2.0 Body Armor variants */
 case 0x4F08B5C2u:
 case 0x5C535057u:
 case 0x39FC8BAAu:
 case 0xAA9DECEFu:
 case 0xB0BA1D17u:
 case 0x4336720Cu:
 case 0x087FAA9Fu:
 case 0xCBA8F54Au:
 case 0x24FA27F3u:
 case 0x05A365A9u:
  return 1;
 default:return -1;
 }
}
static int profile_armor(U32 j,U32 b){return j&&armor_slot(b)>=0;}
static U64 recipe_key(U32 root,U32 variant){return ((U64)root<<32)|variant;}
/* Compare unordered item/category pairs, counting duplicates once per row.
   Permit a single extra accessory while the player switches outfits. */
static U32 accessory_bit(U32 c){
 switch(c){
 case 0xD49A5421u:return 1;
 case 0x9925C067u:return 2;
 case 0xAA762282u:return 4;
 case 0xBF718B3Au:return 8;
 default:return 0;
 }
}
struct Match {const struct Snapshot*base;U32 shirt,j;U8 used[MAX_PARTS];U32 hits,extras,shirts,accessories;};
static int match_piece(struct Match*m,U32 id,U32 cat){
 if(!id||!cat||jacket(cat)||armor(cat))return 0;
 U32 bit=accessory_bit(cat);if(bit){if(m->accessories&bit)return 0;m->accessories|=bit;return 1;}
 if(cat==0xB7174333u&&(id!=m->shirt||++m->shirts>1))return 0;
 for(U32 i=0;i<m->base->main.n;i++){
  const struct Piece*x=&m->base->main.part[i];
  if(!m->used[i]&&x->item==id&&x->cat==cat){m->used[i]=1;m->hits++;return 1;}
 }
 return !upper_kind(cat)&&++m->extras<=1;
}
static int match_complete(struct Match*m){
 U32 seen=0,count=0;
 for(U32 i=0;i<m->base->main.n;i++){
  U32 bit=accessory_bit(m->base->main.part[i].cat);
  if(!bit)continue;
  if(seen&bit)return 0;
  seen|=bit;count++;
 }
 return m->base->main.n>=16&&m->hits+1+count==m->base->main.n&&m->shirts==(m->shirt!=0);
}
static int prefix_piece(struct Match*m,U32 id,U32 cat,U32*existing){
 if(jacket(cat))return cat==0xB82D0DBAu&&id==m->j&&++*existing==1;
 return match_piece(m,id,cat);
}
static int descriptor_matches(U32 n,const struct Snapshot*base,U32 shirt){
 struct Match m;zero(&m,sizeof m);m.base=base;m.shirt=shirt;
 for(U32 i=0;i<n;i++){U8*r=dedup_rows+i*24;U32 c=u32(r+12);
  if(!jacket(c)&&!armor(c)&&!match_piece(&m,u32(r),c))return 0;}
 return match_complete(&m);
}
static U32 snapshot_jacket(const struct Snapshot*t){
 U32 j=0;for(U32 i=0;i<t->main.n;i++)if(jacket(t->main.part[i].cat)){if(j||t->main.part[i].cat!=0xB82D0DBAu)return 0;j=t->main.part[i].item;}
 return j;
}
static U64 source_owner,source_model;
static U32 source_ecs,source_body;
static int source_identity(U64 ped,U64 model){U32 ecs=0,body=0;return ped==source_owner&&model==source_model&&read_at(ped,0x9c,&ecs,4)&&ecs==source_ecs&&read_at(model,0x264,&body,4)&&body==source_body;}
static U32 source_armed,source_added,source_original_ok,source_successes;
static U32 layer_enabled,layer_skips,layer_contexts,layer_thread;
static U64 layer_context;
static int layer_installed;
static void layer_stop(H f);
static int layer_install(H f,U64 game);
static void layer_report(H f);
static void (MS *dedup_original)(U64);
static int dedup_read(U64 p,struct DedupState *s){
 U8 h[12],h2[12],key[12];zero(s,sizeof *s);
 if(!read_at(p,0x100,s->key,12)||(s->key[8]&15)!=3||!read_at(p,0x114,h,12))return 0;
 U32 n=u32(h);if(n>256)return 0;U64 ptr=qword(h+4);
 if(n&&!readmem(ptr,dedup_rows,n*24))return 0;
 if(!read_at(p,0x114,h2,12)||!same(h,h2,12)||!read_at(p,0x100,key,12)||!same(key,s->key,12))return 0;
 s->count=n;
 for(U32 i=0;i<n;i++){U8*r=dedup_rows+i*24;U32 item=u32(r),cat=u32(r+12);
  if(jacket(cat)){s->j++;s->ji=item;}if(armor(cat)){s->b++;s->bi=item;}if(cat==0xB7174333u){s->t++;s->ti=item;}
 }
 s->valid=1;return 1;
}
/* Existing single-argument void native call, forwarded exactly once. No game
   data mutation, no new game calls. No logging or blocking on game thread. */
/* Only forward a variant observed on this jacket. Check both record
   fields, definition and item identity across two reads. */
static U32 solo_pack;
static U32 jacket_pack(const struct Snapshot*t,U32 j){
 if(!j||kind_count(&t->main,1))return 0;
 for(U32 i=0;i<t->main.n;i++){
  const struct Piece*x=t->main.part+i;
  if(x->item!=j||x->cat!=0xB82D0DBAu)continue;
  U64 links[2],again[2];U32 def[22],check[22],rec[4],r[4];
  if(!readmem(x->entry,links,16)||links[0]!=x->definition||
     !readmem(links[0],def,88)||!readmem(links[1],rec,16)||
     !readmem(links[1],r,16)||!readmem(links[0],check,88)||!readmem(x->entry,again,16)||
     !same((U8*)links,(U8*)again,16)||!same((U8*)rec,(U8*)r,16)||
     def[1]!=check[1]||def[15]!=check[15]||def[20]!=check[20]||def[21]!=check[21]||
     def[20]!=j||def[21]!=x->cat||rec[0]!=j||rec[3]!=x->cat||
     rec[1]!=rec[2]||rec[1]!=def[15])return 0;
  if(rec[1]&&rec[1]!=0xffffffffu)return rec[1];
 }
 return 0;
}
struct Wardrobe {struct Snapshot base; U32 j,shirt,hits,pack; U64 key;};
static struct Wardrobe wardrobe[2];
static U32 paired;
static U32 model_role(U64 model);
static int live_pair(void){
 U64 p=0,m=0;U32 e=0,b=0;U8 type=0;
 if(!readmem(game_base+PLAYER_GLOBAL,&p,8)||(p!=wardrobe[0].base.ped&&p!=wardrobe[1].base.ped))return 0;
 for(int k=0;k<2;k++){
  const struct Snapshot*t=&wardrobe[k].base;
  if(!read_at(t->ped,0x30,&type,1)||type!=3||!read_at(t->ped,0x20,&m,8)||m!=t->model||
     !read_at(t->ped,0x9c,&e,4)||e!=t->ecs||!read_at(m,0x264,&b,4)||b!=t->body||model_role(m)!=2u-(U32)k)return 0;
 }
 return 1;
}
static void MS dedup_hook(U64 p){
 if(!__atomic_load_n(&dedup_enabled,__ATOMIC_ACQUIRE)){dedup_original(p);return;}
 __atomic_add_fetch(&dedup_calls,1,__ATOMIC_RELAXED);
 if(__atomic_exchange_n(&dedup_lock,1,__ATOMIC_ACQUIRE)){__atomic_add_fetch(&dedup_dropped,1,__ATOMIC_RELAXED);dedup_original(p);return;}
 U32 err=GetLastError(),i=__atomic_load_n(&dedup_count,__ATOMIC_RELAXED);
 struct DedupEvent *e=JAL_TRACE&&i<DEDUP_LIMIT?&dedup_events[i]:0;
 struct DedupState pre;
 int dual=__atomic_load_n(&paired,__ATOMIC_ACQUIRE);
 int read_ok=(dual||e||__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE))&&dedup_read(p,&pre);
 int capture=e&&read_ok&&(pre.j||pre.b||pre.ti==0x467C46A1u);
 if(capture)copy(&e->pre,&pre,sizeof pre);
 /* Arm only within the observed exact descriptor build, on this thread. */
 struct Wardrobe*w=dual&&read_ok?&wardrobe[armor_slot(pre.bi)==1]:0;
 U32 coat=w?w->j:active_jacket;
 int ri=!dual&&read_ok?recipe_index(active_jacket,pre.bi,u32(pre.key),u32(pre.key+4)):-1;
 int scoped=ri>=0&&__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE)&&__atomic_load_n(&layer_enabled,__ATOMIC_ACQUIRE)&&
   (__atomic_load_n(&source_recipe_mask,__ATOMIC_ACQUIRE)&(1u<<ri))&&pre.count==recipes[ri].count&&pre.j==1&&pre.b==1&&
   pre.ji==active_jacket&&pre.bi==recipes[ri].b&&pre.t==(recipes[ri].shirt?1u:0u)&&pre.ti==recipes[ri].shirt&&u32(pre.key+8)==0xFF0F0403u;
 if(!scoped&&read_ok&&(dual||__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE))&&__atomic_load_n(&layer_enabled,__ATOMIC_ACQUIRE)&&
    pre.j==1&&pre.b==1&&pre.ji==coat&&profile_armor(coat,pre.bi)&&
    u32(pre.key)&&u32(pre.key+4)&&u32(pre.key+8)==0xFF0F0403u&&
    __atomic_load_n(w?&w->key:&dynamic_key[armor_slot(pre.bi)==1],__ATOMIC_ACQUIRE)==recipe_key(u32(pre.key),u32(pre.key+4))&&descriptor_matches(pre.count,w?&w->base:&owner,w?w->shirt:active_shirt))scoped=1;
 U64 ped=0,model=0;
 if(scoped&&dual&&!live_pair())scoped=0;
 if(scoped&&!dual&&(!readmem(game_base+PLAYER_GLOBAL,&ped,8)||ped!=source_owner||!read_at(ped,0x20,&model,8)||!source_identity(ped,model)))scoped=0;
 if(scoped){layer_jacket=pre.ji;layer_armor=pre.bi;__atomic_store_n(&layer_thread,GetCurrentThreadId(),__ATOMIC_RELAXED);__atomic_store_n(&layer_context,p,__ATOMIC_RELEASE);__atomic_add_fetch(&layer_contexts,1,__ATOMIC_RELAXED);}
 SetLastError(err);dedup_original(p);err=GetLastError();
 if(scoped)__atomic_store_n(&layer_context,0,__ATOMIC_RELEASE);
 if(capture){e->descriptor=p-0x78;dedup_read(p,&e->post);__atomic_store_n(&dedup_count,i+1,__ATOMIC_RELEASE);}
 __atomic_store_n(&dedup_lock,0,__ATOMIC_RELEASE);SetLastError(err);
}
static void dedup_state_log(H f,struct DedupState*s){
 if(!s->valid){logtext(f," UNAVAILABLE");return;}
 logtext(f," records=");hex(f,s->count,4);logtext(f," jacket=");hex(f,s->j,4);logtext(f," armor=");hex(f,s->b,4);logtext(f," tshirt=");hex(f,s->t,4);
 logtext(f," jacket_item=");hex(f,s->ji,8);logtext(f," armor_item=");hex(f,s->bi,8);logtext(f," tshirt_item=");hex(f,s->ti,8);
}
static void dedup_flush(H f){
 U32 n=__atomic_load_n(&dedup_count,__ATOMIC_ACQUIRE);
 while(dedup_printed<n){struct DedupEvent*e=&dedup_events[dedup_printed++];
  logtext(f,"DEDUP_EVENT descriptor=");hex(f,e->descriptor,16);logtext(f," key=");bytes_log(f,e->pre.key,12);
  logtext(f," BEFORE");dedup_state_log(f,&e->pre);logtext(f," AFTER");dedup_state_log(f,&e->post);
  logtext(f,e->post.valid&&same(e->pre.key,e->post.key,12)?" KEY_MATCH":" POST_UNVERIFIED");
  logtext(f," OWNER_NOT_YET_PROVEN\r\n");
 }
}
static int dedup_rel(U64 site,U64 target,U32*out){
 if(target>=site+5){U64 d=target-site-5;if(d>0x7fffffffu)return 0;*out=(U32)d;}
 else{U64 d=site+5-target;if(d>0x80000000u)return 0;*out=0u-(U32)d;}return 1;
}

/* Exactly one native duplicate-disable CALL, not a global category bypass.
   Aligned 16-byte compare/exchange is required because the rel32 straddles
   a qword boundary. No partial instruction rewrite is permitted. */
#define LAYER_SITE 0x02791de4u
#define LAYER_TARGET 0x01834be0u
static const U8 layer_sig0[]={0x48,0x83,0xec,0x20,0x48,0x8b,0x8d,0xc0,0x5f,0x00,0x00,0x89,0xda,0xe8,0xf7,0x2d,0x0a,0xff,0x48,0x83,0xc4,0x20};
static const U8 layer_sig1[]={0x56,0x48,0x83,0xec,0x20,0x89,0xd0,0x41,0x89,0xd1,0x48,0x89,0xce,0xc1,0xe8,0x04,0x41,0x83,0xe1,0x0f,0x4c,0x8b,0x44,0xc1,0x08};
static const U8 layer_sig2[]={0x4f,0x8d,0x04,0xc8,0x0c,0x01,0x41,0x88,0x40,0x02};
static const U8 layer_sig3[]={0x48,0x89,0xd8,0x89,0xd9,0x48,0xc1,0xe8,0x04,0x83,0xe1,0x0f,0x48,0x8b,0x84,0xc6,0xe0,0x02,0x00,0x00};
static const U8 layer_sig4[]={0x80,0x3c,0xd0,0x04,0x0f,0x85,0xe4,0x01,0x00,0x00,0xf6,0x44,0xc8,0x02,0x01};
struct LayerWord {U64 lo,hi;};
static struct LayerWord layer_old,layer_new;
static U64 layer_addr;
static void (MS *layer_original)(U64,U32);
static int layer_readop(U64 list,U32 i,U8*out){
 U64 block=0;return i<256&&read_at(list,8+8*(i/16),&block,8)&&read_at(block,8*(i%16),out,8);
}
static void MS layer_hook(U64 list,U32 index){
 U64 ctx=__atomic_load_n(&layer_context,__ATOMIC_ACQUIRE);
 if(!ctx||!__atomic_load_n(&layer_enabled,__ATOMIC_ACQUIRE)||list!=ctx+0x2d8){layer_original(list,index);return;}
 U32 err=GetLastError();U8 op[8];U32 n=0,cap=0,armor_pos=0,armor_count=0,jacket_count=0;int eligible=0;
 if(GetCurrentThreadId()==__atomic_load_n(&layer_thread,__ATOMIC_RELAXED)&&
    read_at(list,0,&n,4)&&read_at(list,4,&cap,4)&&n<=256&&n<=cap&&cap<=256&&index<n&&
    layer_readop(list,index,op)&&op[0]==4&&!(op[2]&3)&&op[1]==0&&u32(op+4)==layer_jacket){
  eligible=1;
  for(U32 i=0;i<n;i++){
   if(!layer_readop(list,i,op)){eligible=0;break;}
   if(op[0]==4&&u32(op+4)==layer_jacket)jacket_count++;
   if(op[0]==4&&u32(op+4)==layer_armor&&!(op[2]&3)){armor_count++;armor_pos=i;}
  }
  eligible=eligible&&armor_count==1&&jacket_count==1&&armor_pos>index;
 }
 SetLastError(err);
 if(eligible){__atomic_add_fetch(&layer_skips,1,__ATOMIC_RELAXED);return;}
 layer_original(list,index);
}
static int layer_cpu(void){
 U32 a=1,b=0,c=0,d=0;
 __asm__ volatile("cpuid":"+a"(a),"=b"(b),"=c"(c),"=d"(d));
 return (c&(1u<<13))!=0;
}
static int layer_cas(U64 addr,struct LayerWord old,struct LayerWord repl){
 U8 success;
 __asm__ volatile("lock cmpxchg16b %1; sete %0":"=q"(success),"+m"(*(volatile struct LayerWord*)addr),"+a"(old.lo),"+d"(old.hi):"b"(repl.lo),"c"(repl.hi):"cc","memory");
 return success;
}
static int layer_patch(H f,int install){
 U32 old=0,dummy=0;
 if(!VirtualProtect((void*)layer_addr,16,0x40,&old))return 0;
 int changed=layer_cas(layer_addr,install?layer_old:layer_new,install?layer_new:layer_old);
 if(changed)layer_installed=install;
 int flushed=!changed||FlushInstructionCache((H)-1,(void*)layer_addr,16);
 int restored=VirtualProtect((void*)layer_addr,16,old,&dummy);
 if(!restored)restored=VirtualProtect((void*)layer_addr,16,old,&dummy);
 if(!changed||!flushed||!restored)logtext(f,"LAYER_PATCH_CONFLICT_OR_PROTECTION_FAILURE\r\n");
 return changed&&flushed&&restored;
}
static void layer_report(H f){
 static U32 prevc,prevs;
 U32 c=__atomic_load_n(&layer_contexts,__ATOMIC_RELAXED),s=__atomic_load_n(&layer_skips,__ATOMIC_RELAXED);
 if(c==prevc&&s==prevs)return;prevc=c;prevs=s;
 logtext(f,"LAYER_STATUS scoped_descriptors=");hex(f,c,8);logtext(f," jacket_disable_skipped=");hex(f,s,8);logtext(f," NOT_RENDER_PROOF\r\n");
}
static void layer_stop(H f){
 __atomic_store_n(&layer_enabled,0,__ATOMIC_RELEASE);
 if(layer_installed)logtext(f,layer_patch(f,0)?"LAYER_HOOK_RESTORED\r\n":"LAYER_HOOK_PINNED_PASS_THROUGH\r\n");
 layer_report(f);
}
static int layer_install(H f,U64 game){
 int ok=dedup_installed&&layer_cpu();
 ok &= check(f,game,0x02791dd7,layer_sig0,sizeof layer_sig0,"LAYER_DISABLE_CALL");
 ok &= check(f,game,0x01834be0,layer_sig1,sizeof layer_sig1,"LAYER_DISABLE_ENTRY");
 ok &= check(f,game,0x01834c02,layer_sig2,sizeof layer_sig2,"LAYER_DISABLE_FLAG");
 ok &= check(f,game,0x02791c65,layer_sig3,sizeof layer_sig3,"LAYER_BLOCK_LAYOUT");
 ok &= check(f,game,0x02791c7b,layer_sig4,sizeof layer_sig4,"LAYER_TYPE4");
 if(!ok){logtext(f,"LAYER_GATE OFF\r\n");return 0;}
 U64 site=game+LAYER_SITE;layer_addr=site&~15ULL;U32 off=site-layer_addr,d=0;U8 b[16],b2[16];
 if(off+5>16||!readmem(layer_addr,b,16)||!readmem(layer_addr,b2,16)||!same(b,b2,16)||b[off]!=0xe8||!dedup_rel(site,game+LAYER_TARGET,&d)||u32(b+off+1)!=d){logtext(f,"LAYER_GATE PATCH_LAYOUT_REJECT\r\n");return 0;}
 layer_old.lo=qword(b);layer_old.hi=qword(b+8);layer_original=(void(MS*)(U64,U32))(game+LAYER_TARGET);
 U64 origin=(game+0x14000000u)&~0xffffULL;
 for(U32 i=0;i<20;i++){
  U64 h=origin+(U64)i*0x04000000u;if(!dedup_rel(site,h,&d))continue;
  H p=VirtualAlloc((void*)h,4096,0x3000,4);if(!p)continue;
  if(!dedup_rel(site,(U64)p,&d))break;
  U8*x=p;x[0]=0xff;x[1]=0x25;for(U32 k=2;k<6;k++)x[k]=0;
  U64 target=(U64)layer_hook;for(U32 k=0;k<8;k++)x[6+k]=(U8)(target>>(8*k));
  U32 old=0;if(!VirtualProtect(p,4096,0x20,&old)||!FlushInstructionCache((H)-1,p,4096))break;
  for(U32 k=0;k<4;k++)b[off+1+k]=(U8)(d>>(8*k));layer_new.lo=qword(b);layer_new.hi=qword(b+8);
  if(!layer_patch(f,1)){if(layer_installed)layer_stop(f);break;}
  __atomic_store_n(&layer_enabled,1,__ATOMIC_RELEASE);logtext(f,"LAYER_GATE ON EXACT_JACKET_DISABLE_ONLY\r\n");return 1;
 }
 logtext(f,"LAYER_GATE INSTALL_FAILED\r\n");return 0;
}

static int dedup_patch(H f,int install){
 U64 wanted=install?dedup_old:dedup_new,repl=install?dedup_new:dedup_old;U32 old=0,dummy=0;
 if(!VirtualProtect((void*)dedup_aligned,8,0x40,&old))return 0;
 int changed=__atomic_compare_exchange_n((U64*)dedup_aligned,&wanted,repl,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);
 if(changed)dedup_installed=install;
 int flushed=!changed||FlushInstructionCache((H)-1,(void*)dedup_aligned,8);
 int restored=VirtualProtect((void*)dedup_aligned,8,old,&dummy);
 if(!restored)restored=VirtualProtect((void*)dedup_aligned,8,old,&dummy);
 if(!changed||!flushed||!restored)logtext(f,"DEDUP_PATCH_CONFLICT_OR_PROTECTION_FAILURE\r\n");
 return changed&&flushed&&restored;
}
static void dedup_stop(H f){
 __atomic_store_n(&dedup_enabled,0,__ATOMIC_RELEASE);
 if(dedup_installed)logtext(f,dedup_patch(f,0)?"DEDUP_HOOK_RESTORED\r\n":"DEDUP_HOOK_PINNED_PASS_THROUGH\r\n");
 if(JAL_TRACE)dedup_flush(f);logtext(f,"DEDUP_SUMMARY calls=");hex(f,__atomic_load_n(&dedup_calls,__ATOMIC_RELAXED),8);
 logtext(f," captured=");hex(f,dedup_printed,4);logtext(f," busy_dropped=");hex(f,__atomic_load_n(&dedup_dropped,__ATOMIC_RELAXED),8);logtext(f,"\r\n");
}
static void dedup_install(H f,U64 game){
 int ok=1;
 ok &= check(f,game,0x02791fc6,dedup_sig0,sizeof dedup_sig0,"DEDUP_CALL");
 ok &= check(f,game,0x02791bb0,dedup_sig1,sizeof dedup_sig1,"DEDUP_ENTRY");
 ok &= check(f,game,0x02791cc5,dedup_sig2,sizeof dedup_sig2,"DEDUP_RECORDS");
 ok &= check(f,game,0x02791f34,dedup_sig3,sizeof dedup_sig3,"DEDUP_REMOVE");
 ok &= check(f,game,0x02795d45,dedup_sig4,sizeof dedup_sig4,"DEDUP_BUILD");
 ok &= check(f,game,0x02776400,dedup_sig5,sizeof dedup_sig5,"DEDUP_KEY");

 if(!ok){logtext(f,"DEDUP_GATE OFF\r\n");return;}
 U64 site=game+DEDUP_SITE;dedup_aligned=site&~7ULL;U32 off=site-dedup_aligned,d=0;U8 b[8],b2[8];
 if(off+5>8||!readmem(dedup_aligned,b,8)||!readmem(dedup_aligned,b2,8)||!same(b,b2,8)||b[off]!=0xe8||!dedup_rel(site,game+DEDUP_TARGET,&d)||u32(b+off+1)!=d){logtext(f,"DEDUP_GATE PATCH_LAYOUT_REJECT\r\n");return;}
 dedup_old=qword(b);dedup_original=(void(MS*)(U64))(game+DEDUP_TARGET);
 U64 origin=(game+0x10000000u)&~0xffffULL;
 for(U32 i=0;i<28;i++){
  U64 h=origin+(U64)i*0x04000000u;if(!dedup_rel(site,h,&d))continue;
  H p=VirtualAlloc((void*)h,4096,0x3000,4);if(!p)continue;
  if(!dedup_rel(site,(U64)p,&d))break;
  U8*x=p;x[0]=0xff;x[1]=0x25;for(U32 k=2;k<6;k++)x[k]=0;
  U64 target=(U64)dedup_hook;for(U32 k=0;k<8;k++)x[6+k]=(U8)(target>>(8*k));
  U32 old=0;if(!VirtualProtect(p,4096,0x20,&old)||!FlushInstructionCache((H)-1,p,4096))break;
  for(U32 k=0;k<4;k++)b[off+1+k]=(U8)(d>>(8*k));dedup_new=qword(b);
  if(!dedup_patch(f,1)){if(dedup_installed)dedup_stop(f);break;}
  __atomic_store_n(&dedup_enabled,1,__ATOMIC_RELEASE);logtext(f,JAL_TRACE?"DEDUP_GATE ON OBSERVATION_ONLY\r\n":"DEDUP_GATE READY\r\n");return;
 }
 logtext(f,"DEDUP_GATE INSTALL_FAILED\r\n");
}

static const U8 source_sig0[]={0x48,0x89,0xf9,0x89,0xda,0x41,0x89,0xe8,0x44,0x89,0x6c,0x24,0x20,0x48,0xc7,0x44,0x24,0x30,0x00,0x00,0x00,0x00,0x88,0x44,0x24,0x28,0xe8,0xc2,0xfb,0xff,0xff,0x40,0x00,0xc6};
static const U8 source_sig1[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x56,0x57,0x53,0x48,0x83,0xec,0x48,0x48};
static const U8 source_sig2[]={0x41,0x89,0x7c,0xdd,0x04,0x66,0x41,0xc7,0x44,0xdd,0x00,0x04,0x00,0x45,0x88,0x64,0xdd,0x02};
static const U8 source_sig3[]={0x4c,0x8b,0x75,0xf8,0x8d,0x4e,0x01,0x49,0x8b,0x46,0x08,0x41,0x89,0x4e,0x04};
static const U8 source_sig4[]={0x74,0x07,0x89,0x6f,0x30,0x44,0x89,0x6f,0x34};
static const U8 source_sig5[]={0xb8,0x00,0x01,0x00,0x00,0x41,0x89,0x45,0xe0,0x49,0x89,0x4d,0xf8};
#define SOURCE_SITE 0x027769f9u
#define SOURCE_TARGET 0x027765c0u
static U64 source_addr,source_old,source_new;
static U32 source_calls,source_attempts,source_rejects,source_busy,source_native_pairs;
static int source_installed;
struct SourceCandidate {U32 ready,gender,item,pack,parent,flags,root,variant,rcap,rn,ocap,on;U64 extra;};
static struct SourceCandidate source_candidates[32];
typedef U8 (MS *SourceFn)(U64,U32,U32,U32,U32,U8,U64);
static SourceFn source_original;
static U8 MS source_hook(U64 p,U32 gender,U32 item,U32 pack,U32 parent,U8 flags,U64 extra){
 if(armor_slot(item)<0)return source_original(p,gender,item,pack,parent,flags,extra);
 U32 ordinal=__atomic_fetch_add(&source_calls,1,__ATOMIC_RELAXED);
 if(__atomic_exchange_n(&source_busy,1,__ATOMIC_ACQUIRE)){__atomic_add_fetch(&source_rejects,1,__ATOMIC_RELAXED);return source_original(p,gender,item,pack,parent,flags,extra);}
 U32 err=GetLastError();U8 h[64],r[24];U64 ped=0,model=0;int eligible=0;
 U32 existing=0;int header=readmem(p,h,64);
 if(JAL_TRACE&&ordinal<32){struct SourceCandidate*c=&source_candidates[ordinal];
  c->gender=gender;c->item=item;c->pack=pack;c->parent=parent;c->flags=flags;c->extra=extra;
  if(header){c->root=u32(h+0x34);c->variant=u32(h+0x30);c->rcap=u32(h);c->rn=u32(h+4);c->ocap=u32(h+0x20);c->on=u32(h+0x24);}
  __atomic_store_n(&c->ready,header?1:2,__ATOMIC_RELEASE);
 }
 /* Strict experimental allowlist. The source builder is shared; do not
    claim that the key alone proves player ownership. One insertion per eligible recipe prefix. */
 int dual=__atomic_load_n(&paired,__ATOMIC_ACQUIRE);
 struct Wardrobe*w=dual?&wardrobe[armor_slot(item)==1]:0;
 const struct Snapshot*base=w?&w->base:&owner;
 U32 coat=w?w->j:active_jacket;
 int ri=!dual&&header?recipe_index(coat,item,parent,u32(h+0x30)):-1;
 if(header&&parent&&u32(h+0x30)&&coat&&(dual||__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE))&&gender==0&&pack==0x44E21C90u&&flags==1&&extra==0&&
    (dual?live_pair(): (readmem(game_base+PLAYER_GLOBAL,&ped,8)&&ped==source_owner&&
    read_at(ped,0x20,&model,8)&&source_identity(ped,model)))&&
    header&&u32(h+0x34)==parent){
  U32 n=u32(h+4),cap=u32(h),op=u32(h+0x24),oc=u32(h+0x20);
  U64 rows=qword(h+8),ops=qword(h+0x28);
  if(ri>=0&&n!=recipes[ri].count-2)ri=-1;
  if((ri>=0||(base->main.n>=16&&n+5>=base->main.n&&n<=base->main.n+5))&&n<=254&&cap==256&&n+2<=cap&&op<=254&&oc==256&&op+2<=oc&&rows&&ops){
   eligible=1;struct Match m;zero(&m,sizeof m);m.base=base;m.shirt=w?w->shirt:active_shirt;m.j=coat;
   for(U32 i=0;i<n;i++){
    if(!read_at(rows,(U64)i*24,r,24)||armor(u32(r+12))){eligible=0;break;}
    if(ri<0){if(!prefix_piece(&m,u32(r),u32(r+12),&existing)){eligible=0;break;}continue;}
    if(jacket(u32(r+12))&&(!recipes[ri].native_only||u32(r)!=coat||++existing>1)){eligible=0;break;}
   }
   if(ri<0&&!match_complete(&m))eligible=0;
  }
 }
 if(!eligible||!(dual?__atomic_load_n(&paired,__ATOMIC_ACQUIRE):__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE))){
  __atomic_add_fetch(&source_rejects,1,__ATOMIC_RELAXED);__atomic_store_n(&source_busy,0,__ATOMIC_RELEASE);SetLastError(err);return source_original(p,gender,item,pack,parent,flags,extra);
 }
 if((ri>=0&&recipes[ri].native_only)||(ri<0&&existing)){
  SetLastError(err);U8 a=source_original(p,gender,item,pack,parent,flags,extra);
  if(a){if(ri<0)__atomic_store_n(w?&w->key:&dynamic_key[armor_slot(item)==1],recipe_key(parent,u32(h+0x30)),__ATOMIC_RELEASE);else __atomic_fetch_or(&source_recipe_mask,1u<<ri,__ATOMIC_RELEASE);__atomic_add_fetch(&source_native_pairs,1,__ATOMIC_RELAXED);}
  __atomic_store_n(&source_busy,0,__ATOMIC_RELEASE);return a;
 }
 __atomic_add_fetch(&source_attempts,1,__ATOMIC_RELAXED);
 /* Native builder creates its own record AND type-4 operation. Add jacket
    before armor, retaining native armor's later priority. Caller accumulates
    AL as a child count (add sil,al), so return both successful additions. */
 SetLastError(err);
 U32 saved=w?w->pack:__atomic_load_n(&solo_pack,__ATOMIC_ACQUIRE);
 U32 selected=saved?saved:pack;
 U8 j=source_original(p,gender,coat,selected,parent,flags,extra);
 SetLastError(err);U8 a=source_original(p,gender,item,pack,parent,flags,extra);
 __atomic_store_n(&source_added,j!=0,__ATOMIC_RELEASE);__atomic_store_n(&source_original_ok,a!=0,__ATOMIC_RELEASE);
 if(j&&a&&ri<0){if(w)__atomic_add_fetch(&w->hits,1,__ATOMIC_RELAXED);__atomic_store_n(w?&w->key:&dynamic_key[armor_slot(item)==1],recipe_key(parent,u32(h+0x30)),__ATOMIC_RELEASE);__atomic_add_fetch(&dynamic_hits,1,__ATOMIC_RELAXED);}
 else if(j&&a){__atomic_add_fetch(&source_successes,1,__ATOMIC_RELEASE);__atomic_fetch_or(&source_recipe_mask,1u<<ri,__ATOMIC_RELEASE);}
 __atomic_store_n(&source_busy,0,__ATOMIC_RELEASE);
 return (U8)((j!=0)+(a!=0));
}
static int source_patch(H f,int install){
 U64 wanted=install?source_old:source_new,repl=install?source_new:source_old;U32 old=0,dummy=0;
 if(!VirtualProtect((void*)source_addr,8,0x40,&old))return 0;
 int changed=__atomic_compare_exchange_n((U64*)source_addr,&wanted,repl,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);
 if(changed)source_installed=install;
 int flushed=!changed||FlushInstructionCache((H)-1,(void*)source_addr,8);
 int restored=VirtualProtect((void*)source_addr,8,old,&dummy);
 if(!restored)restored=VirtualProtect((void*)source_addr,8,old,&dummy);
 if(!changed||!flushed||!restored)logtext(f,"SOURCE_PATCH_CONFLICT_OR_PROTECTION_FAILURE\r\n");
 return changed&&flushed&&restored;
}
static void source_status(H f){
 static U32 printed;
 while(JAL_TRACE&&printed<32){struct SourceCandidate*c=&source_candidates[printed];U32 ready=__atomic_load_n(&c->ready,__ATOMIC_ACQUIRE);if(!ready)break;printed++;
  logtext(f,"SOURCE_CANDIDATE index=");hex(f,printed,2);logtext(f," gender=");hex(f,c->gender,2);logtext(f," armor_item=");hex(f,c->item,8);logtext(f," pack=");hex(f,c->pack,8);logtext(f," parent=");hex(f,c->parent,8);logtext(f," flags=");hex(f,c->flags,2);
  logtext(f," extra=");hex(f,c->extra,16);logtext(f," header=");hex(f,ready,1);logtext(f," root=");hex(f,c->root,8);logtext(f," variant=");hex(f,c->variant,8);
  logtext(f," records=");hex(f,c->rn,4);logtext(f," rcap=");hex(f,c->rcap,4);logtext(f," ops=");hex(f,c->on,4);logtext(f," ocap=");hex(f,c->ocap,4);logtext(f," OWNER_NOT_YET_PROVEN\r\n");
 }
 static U32 prev_calls,prev_attempts,prev_add,prev_armor,prev_reject,prev_native;
 U32 calls=__atomic_load_n(&source_calls,__ATOMIC_RELAXED),attempt=__atomic_load_n(&source_attempts,__ATOMIC_RELAXED),
 added=__atomic_load_n(&source_added,__ATOMIC_ACQUIRE),ar=__atomic_load_n(&source_original_ok,__ATOMIC_ACQUIRE),reject=__atomic_load_n(&source_rejects,__ATOMIC_RELAXED);
 U32 native=__atomic_load_n(&source_native_pairs,__ATOMIC_RELAXED);
 if(calls==prev_calls&&attempt==prev_attempts&&added==prev_add&&ar==prev_armor&&reject==prev_reject&&native==prev_native)return;
 prev_native=native;
 prev_calls=calls;prev_attempts=attempt;prev_add=added;prev_armor=ar;prev_reject=reject;
 logtext(f,"SOURCE_STATUS armor_calls=");hex(f,calls,8);logtext(f," attempts=");hex(f,attempt,8);logtext(f," jacket_native_ok=");hex(f,added,1);logtext(f," armor_native_ok=");hex(f,ar,1);logtext(f," rejected=");hex(f,reject,8);logtext(f," native_pair_authorized=");hex(f,native,8);logtext(f," dynamic_ok=");hex(f,__atomic_load_n(&dynamic_hits,__ATOMIC_RELAXED),8);logtext(f," NOT_RENDER_PROOF\r\n");
}
static void source_stop(H f){
 __atomic_store_n(&source_armed,0,__ATOMIC_RELEASE);__atomic_store_n(&paired,0,__ATOMIC_RELEASE);if(source_installed)logtext(f,source_patch(f,0)?"SOURCE_HOOK_RESTORED\r\n":"SOURCE_HOOK_PINNED_PASS_THROUGH\r\n");
 source_status(f);logtext(f,"SOURCE_FINAL armor_calls=");hex(f,__atomic_load_n(&source_calls,__ATOMIC_RELAXED),8);logtext(f," attempts=");hex(f,__atomic_load_n(&source_attempts,__ATOMIC_RELAXED),8);logtext(f,"\r\n");
}
static int source_known(const struct Snapshot*t){
 U32 j=snapshot_jacket(t),shirt=0,shirts=0;
 if(!j||kind_count(&t->main,1)||t->body!=0xF6A70676u||!verified_outfit)return 0;
 for(U32 i=0;i<t->main.n;i++)if(t->main.part[i].cat==0xB7174333u){shirt=t->main.part[i].item;shirts++;}
 for(U32 i=0;i<RECIPE_N;i++)if(recipes[i].j==j&&recipes[i].shirt==shirt&&shirts==(shirt?1u:0u))return 1;
 return t->main.n>=16&&t->main.n<=254&&shirts==(shirt?1u:0u);
}
static void source_disarm(H f,const char*reason){
 if(__atomic_exchange_n(&source_armed,0,__ATOMIC_ACQ_REL)){
  logtext(f,"FUNCTIONAL_GATE OFF ");logtext(f,reason);logtext(f,"; WAIT_STABLE_BASELINE\r\n");
 }
}
static void source_arm(H f,const struct Snapshot*t){
 if(!source_installed||!layer_installed||!dedup_installed||!source_known(t)||__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE))return;
 if(__atomic_exchange_n(&source_busy,1,__ATOMIC_ACQUIRE))return;
 if(__atomic_exchange_n(&dedup_lock,1,__ATOMIC_ACQUIRE)){__atomic_store_n(&source_busy,0,__ATOMIC_RELEASE);return;}
 source_owner=t->ped;source_model=t->model;source_ecs=t->ecs;source_body=t->body;active_jacket=snapshot_jacket(t);active_shirt=0;
 __atomic_store_n(&solo_pack,jacket_pack(t,active_jacket),__ATOMIC_RELEASE);
 for(U32 i=0;i<t->main.n;i++)if(t->main.part[i].cat==0xB7174333u)active_shirt=t->main.part[i].item;
 for(int k=0;k<2;k++)__atomic_store_n(&dynamic_key[k],0,__ATOMIC_RELEASE);
 copy(&owner,t,sizeof owner);__atomic_store_n(&source_recipe_mask,0,__ATOMIC_RELEASE);
 __atomic_store_n(&source_successes,0,__ATOMIC_RELEASE);
 __atomic_store_n(&source_armed,1,__ATOMIC_RELEASE);
 __atomic_store_n(&dedup_lock,0,__ATOMIC_RELEASE);__atomic_store_n(&source_busy,0,__ATOMIC_RELEASE);
 logtext(f,"SOURCE_GATE ON EXACT_OUTFIT_PILOT REPEAT_PER_RECIPE REARMABLE jacket=");hex(f,active_jacket,8);logtext(f,"\r\n");
}
static int source_tried;
static void source_install(H f,U64 game,const struct Snapshot*t){
 if(source_installed){source_arm(f,t);return;}
 if(source_tried)return;source_tried=1;
 if(!verified_outfit){logtext(f,"SOURCE_GATE BASELINE_REJECT\r\n");return;}
 int ok=1;
 ok &= check(f,game,0x027769df,source_sig0,sizeof source_sig0,"SOURCE_CALL");
 ok &= check(f,game,0x027765c0,source_sig1,sizeof source_sig1,"SOURCE_ENTRY");
 ok &= check(f,game,0x02776702,source_sig2,sizeof source_sig2,"SOURCE_OP");
 ok &= check(f,game,0x02776755,source_sig3,sizeof source_sig3,"SOURCE_ROW");
 ok &= check(f,game,0x02776982,source_sig4,sizeof source_sig4,"SOURCE_ROOT");
 ok &= check(f,game,0x02775756,source_sig5,sizeof source_sig5,"SOURCE_CAPACITY");

 if(!ok){logtext(f,"SOURCE_GATE OFF\r\n");return;}
 if(!layer_install(f,game)){logtext(f,"SOURCE_GATE LAYER_UNAVAILABLE\r\n");return;}
 U64 site=game+SOURCE_SITE;source_addr=site&~7ULL;U32 off=site-source_addr,d=0;U8 b[8],b2[8];
 if(off+5>8||!readmem(source_addr,b,8)||!readmem(source_addr,b2,8)||!same(b,b2,8)||b[off]!=0xe8||!dedup_rel(site,game+SOURCE_TARGET,&d)||u32(b+off+1)!=d){logtext(f,"SOURCE_GATE PATCH_LAYOUT_REJECT\r\n");return;}
 source_old=qword(b);source_original=(SourceFn)(game+SOURCE_TARGET);
 U64 origin=(game+0x12000000u)&~0xffffULL;
 for(U32 i=0;i<20;i++){
  U64 h=origin+(U64)i*0x04000000u;if(!dedup_rel(site,h,&d))continue;
  H p=VirtualAlloc((void*)h,4096,0x3000,4);if(!p)continue;
  if(!dedup_rel(site,(U64)p,&d))break;
  U8*x=p;x[0]=0xff;x[1]=0x25;for(U32 k=2;k<6;k++)x[k]=0;
  U64 target=(U64)source_hook;for(U32 k=0;k<8;k++)x[6+k]=(U8)(target>>(8*k));
  U32 old=0;if(!VirtualProtect(p,4096,0x20,&old)||!FlushInstructionCache((H)-1,p,4096))break;
  for(U32 k=0;k<4;k++)b[off+1+k]=(U8)(d>>(8*k));source_new=qword(b);
  if(!source_patch(f,1)){if(source_installed)source_stop(f);break;}
  source_arm(f,t);if(!source_known(t))logtext(f,"SOURCE_GATE OBSERVE_ONLY UNKNOWN_BASELINE\r\n");return;
 }
 logtext(f,"SOURCE_GATE INSTALL_FAILED\r\n");layer_stop(f);
}

static void exact_layout(H f,U64 game){
 int a=1,q0=1,q1=1;
 a &= check(f,game,0x0399977a,exact_sig0,sizeof exact_sig0,"ARRAY_HEADER_STRIDE");
 a &= check(f,game,0x03999b5d,exact_sig1,sizeof exact_sig1,"ARRAY_ALLOC_STRIDE");
 a &= check(f,game,0x03999d01,exact_sig2,sizeof exact_sig2,"INLINE_WORDS");
 q0 &= check(f,game,0x02778753,exact_sig3,sizeof exact_sig3,"REQUEST_PRODUCER");
 q0 &= check(f,game,0x04ecce30,exact_sig4,sizeof exact_sig4,"REQUEST_CONSUMER");
 q1 &= check(f,game,0x04ec7876,exact_sig5,sizeof exact_sig5,"SECONDARY_CONSUMER");
 int o=1;
 o &= check(f,game,0x039997c2,exact_sig6,sizeof exact_sig6,"OUTFIT_RECORD_COUNT");
 o &= check(f,game,0x039997d5,exact_sig7,sizeof exact_sig7,"OUTFIT_TABLES");
 o &= check(f,game,0x02778784,exact_sig8,sizeof exact_sig8,"OUTFIT_QUEUE_POINTER");
 o &= check(f,game,0x0399981d,exact_sig9,sizeof exact_sig9,"OUTFIT_RECORD_DEF_LINK");
 verified_outfit=o&&q0;logtext(f,verified_outfit?"OUTFIT_GATE ON\r\n":"OUTFIT_GATE OFF\r\n");
 verified_arrays=a;verified_q0=q0;verified_q1=q1;verified_layout=a||q0||q1;
 logtext(f,"EXACT_GATES arrays=");logtext(f,a?"ON":"OFF");logtext(f," queue0=");logtext(f,q0?"ON":"OFF");logtext(f," queue1=");logtext(f,q1?"ON":"OFF");logtext(f,"\r\n");
 logtext(f,a&&q0&&q1?"EXACT_ARRAY_QUEUE_LAYOUT MATCH\r\n":verified_layout?"EXACT_ARRAY_QUEUE_LAYOUT PARTIAL (verified subsets only)\r\n":"EXACT_ARRAY_QUEUE_LAYOUT MISMATCH legacy observation only\r\n");
}
/* Image-verified vectors: capacity, size, data; 0x160-byte record;
   inline DWORD array at +60, capacity +58, count +5c. No external
   spill layout inferred, no reading beyond declared live entries. */
#define RECORD_CAP 32u
#define ARR_RECORD 0x160u
#define EXACT_EVENTS 48u
struct ExactLane {U8 last[16];U32 have,age,events;};
static struct ExactLane exact_lanes[2];
static U8 exact_buf[RECORD_CAP][ARR_RECORD],exact_again[ARR_RECORD];
static U32 exact_accept[RECORD_CAP],exact_good,exact_bad;
static void exact_array(H f,U64 game,int slot,U32 k,U32 off,const U8*h){
 U32 cap=u32(h),n=u32(h+4),bounded=n;U64 ptr=qword(h+8);U8 again[16];
 U32 good=0,bad=0;
 if(n>cap||cap>4096||(n&&(!ptr||ptr%16))){logtext(f,"ACTIVE_ARRAY_INVALID_HEADER\r\n");exact_bad++;return;}
 if(bounded>RECORD_CAP)bounded=RECORD_CAP;
 for(U32 i=0;i<bounded;i++){
  U64 a=0;exact_accept[i]=0;
  if(!addr(ptr,(U64)i*ARR_RECORD,&a)||!readmem(a,exact_buf[i],ARR_RECORD)||
     !readmem(a,exact_again,ARR_RECORD)||!same(exact_buf[i],exact_again,ARR_RECORD)){bad++;continue;}
  exact_accept[i]=1;good++;
 }
 if(!owner_matches(game,slot,&owner)||!read_at(owner.obj,off,again,16)||!same(h,again,16)){exact_bad++;logtext(f,"ACTIVE_ARRAY_CHANGED_DURING_CAPTURE\r\n");return;}
 exact_good++;marker_stable++;
 logtext(f,"ACTIVE_ARRAY lane=");hex(f,k,1);logtext(f," tick=");hex(f,marker_ticks,8);logtext(f," capacity=");hex(f,cap,4);logtext(f," count=");hex(f,n,4);logtext(f," stable_records=");hex(f,good,4);logtext(f," rejected=");hex(f,bad,4);logtext(f," truncated=");hex(f,n>bounded,1);logtext(f," ptr=");hex(f,ptr,16);logtext(f,"\r\n");
 for(U32 i=0;i<bounded;i++)if(exact_accept[i]){
  U8 *b=exact_buf[i];U32 ic=u32(b+0x58),in=u32(b+0x5c);
  logtext(f,"  ACTIVE_RECORD index=");hex(f,i,4);logtext(f," inline_capacity=");hex(f,ic,8);logtext(f," inline_count=");hex(f,in,8);
  logtext(f," prefix=");bytes_log(f,b,0x60);logtext(f,"\r\n");
  if(ic>64||in>ic){logtext(f,"  INLINE_UNVERIFIED_OR_SPILLED_SKIP\r\n");continue;}
  if(in){logtext(f,"  ACTIVE_INLINE_WORDS data=");for(U32 j=0;j<in;j++){hex(f,u32(b+0x60+4*j),8);logtext(f," ");}logtext(f,"\r\n");}
  // Only prefix and declared inline words. Never interpret unused capacity.
  for(U32 j=0;j<0x60+4*in;j+=4){
   if(j==0x58||j==0x5c)continue;U32 v=u32(b+j);const char*kind=hash_kind(v);if(!kind)continue;
   logtext(f,"  ACTIVE_HASH_MATCH offset=");hex(f,j,4);logtext(f," hash=");hex(f,v,8);logtext(f," kind=");logtext(f,kind);logtext(f," RAW_MATCH_NOT_SEMANTICS\r\n");
  }
 }
}
static void exact_arrays(H f,U64 game,int slot){
 for(U32 k=0;k<2;k++){
  struct ExactLane*l=&exact_lanes[k];U32 off=0x330+16*k;U8 h[16];
  if(l->events>=EXACT_EVENTS||owner.size<off+16||!read_at(owner.obj,off,h,16))continue;
  if(!l->have||!same(l->last,h,16)){copy(l->last,h,16);l->have=1;l->age=0;}
  else if(l->age<21)l->age++;
  if(l->age!=0&&l->age!=1&&l->age!=5&&l->age!=20)continue;
  if(!owner_matches(game,slot,&owner))continue;
  l->events++;exact_array(f,game,slot,k,off,h);
 }
}
struct QueueWatch{U32 have,cursor,cap,logged,gaps,other,head_seen,progress,blocked;U64 seq,data;};
static struct QueueWatch qw[2];
static int owner_handle(U64 game,U32*out){
 U8 type=0;U64 pool=0,base=0,gen=0;U32 stride=0,flags=0,value=0;
 if(!read_at(owner.ped,0x30,&type,1)||type!=3||
    !read_at(game,0x0ABBE7C0ULL+type*8,&pool,8)||!read_at(pool,0,&base,8)||
    !read_at(pool,8,&stride,4)||!stride||owner.ped<base||
    (owner.ped-base)%stride||(owner.ped-base)/stride>=0x1ffff||
    !read_at(pool,0x28,&gen,8)||!read_at(pool,0x30,&flags,4))return 0;
 U32 index=(U32)((owner.ped-base)/stride);
 if(!read_at(gen,(U64)index*4,&value,4)||(value&flags)!=flags)return 0;
 *out=index|((U32)type<<17)|((value<<5)&0xffc00000u);return 1;
}
/* Actual descriptor from the verified producer, not a speculative heap scan.
   Both declared arrays are bounded and reread before any rows are emitted.
   Request slot and player are revalidated after the reads; no pointer retained. */
#define OUTFIT_MAX 256u
static U8 outfit_records[OUTFIT_MAX][24],outfit_defs[OUTFIT_MAX][128];
static U32 outfit_captures;
static void outfit_sample(H f,U64 game,int slot,const U8*row,U32 pos,U32 cap,U64 seq,U64 data,U32 sequence){
 if(!verified_outfit||outfit_captures>=16)return;
 outfit_captures++;
 U64 p=qword(row+0x18);U8 rh[12],dh[12],a[128],ring[32],r2[56];U32 checkseq=0;
 U32 n=0,m=0;U64 rp=0,dp=0;const char*why="UNREADABLE_HEADER";
 if(!read_at(p,0x18c,rh,12)||!read_at(p,0x274,dh,12))goto reject;
 n=u32(rh);m=u32(dh);rp=qword(rh+4);dp=qword(dh+4);
 why="COUNT_BOUND";if(n>OUTFIT_MAX||m>OUTFIT_MAX)goto reject;
 why="UNREADABLE_RECORD";for(U32 i=0;i<n;i++)if(!read_at(rp,(U64)i*24,outfit_records[i],24))goto reject;
 why="UNREADABLE_DEFINITION";for(U32 i=0;i<m;i++)if(!read_at(dp,(U64)i*128,outfit_defs[i],128))goto reject;
 why="CHANGED_RECORD";for(U32 i=0;i<n;i++)if(!read_at(rp,(U64)i*24,a,24)||!same(a,outfit_records[i],24))goto reject;
 why="CHANGED_DEFINITION";for(U32 i=0;i<m;i++)if(!read_at(dp,(U64)i*128,a,128)||!same(a,outfit_defs[i],128))goto reject;
 why="CHANGED_HEADER";if(!read_at(p,0x18c,a,12)||!same(rh,a,12)||!read_at(p,0x274,a,12)||!same(dh,a,12))goto reject;
 why="REQUEST_OR_OWNER_CHANGED";
 if(!read_at(game,0x07895ad8,ring,32)||u32(ring)!=cap||qword(ring+16)!=seq||qword(ring+24)!=data||
    !(u32(ring+8)-pos>0&&u32(ring+8)-pos<=cap)||!read_at(seq,(pos&(cap-1))*4,&checkseq,4)||
    (checkseq!=sequence&&!(sequence==pos+1&&checkseq==pos+cap))||
    !read_at(data,(U64)(pos&(cap-1))*56,r2,56)||!same(row,r2,56)||!owner_matches(game,slot,&owner))goto reject;
 U32 j=0,b=0,t=0,linked=0,key=0;
 logtext(f,"OUTFIT_DESCRIPTOR key=");hex(f,u32(row+8),8);logtext(f," key1=");hex(f,u32(row+12),8);logtext(f," pos=");hex(f,pos,8);
 logtext(f," records=");hex(f,n,4);logtext(f," definitions=");hex(f,m,4);logtext(f," ptr=");hex(f,p,16);logtext(f," STABLE_READ_ONLY\r\n");
 for(U32 i=0;i<n;i++){
  U8* r=outfit_records[i];U32 item=u32(r),cat=u32(r+12),matches=0;
  for(U32 k=0;k<m;k++)if(u32(outfit_defs[k]+0x50)==item)matches++;
  if(matches)linked++;if(u32(r+16)==u32(row+8))key++;
  if(cat==0xB82D0DBA)j++;if(cat==0xF8BB65BE)b++;if(cat==0xB7174333)t++;
  logtext(f,"  OUTFIT_RECORD index=");hex(f,i,4);logtext(f," item=");hex(f,item,8);logtext(f," category=");hex(f,cat,8);logtext(f," record_key=");hex(f,u32(r+16),8);logtext(f," def_matches=");hex(f,matches,4);logtext(f," raw=");bytes_log(f,r,24);logtext(f,"\r\n");
 }
 for(U32 i=0;i<m;i++){
  U8*d=outfit_defs[i];U32 item=u32(d+0x50),cat=u32(d+0x54);
  logtext(f,"  OUTFIT_DEFINITION index=");hex(f,i,4);logtext(f," item=");hex(f,item,8);logtext(f," category=");hex(f,cat,8);logtext(f," raw=");bytes_log(f,d,128);logtext(f,"\r\n");
 }
 logtext(f,"OUTFIT_CONTENT key=");hex(f,u32(row+8),8);logtext(f," jacket=");hex(f,j,4);logtext(f," armor=");hex(f,b,4);logtext(f," tshirt=");hex(f,t,4);logtext(f," linked_records=");hex(f,linked,4);logtext(f," matching_record_keys=");hex(f,key,4);logtext(f,"\r\n");return;
reject:
 logtext(f,"OUTFIT_DESCRIPTOR_REJECT key=");hex(f,u32(row+8),8);logtext(f," reason=");logtext(f,why);logtext(f,"\r\n");
}
static void queue_sample(H f,U64 game,int slot,U32 k){
 static const U32 offsets[2]={0x07895ad8,0x078996f8};
 U32 len=k?16:56;struct QueueWatch*w=&qw[k];U8 h[32],again[32],row[56],r2[56];U32 handle=0;
 if(!owner_matches(game,slot,&owner)||!read_at(game,offsets[k],h,32))return;
 U32 cap=u32(h),tail=u32(h+4),head=u32(h+8);U64 seq=qword(h+16),data=qword(h+24);
 if(!cap||cap>4096||(cap&(cap-1))||(head-tail)>cap||!seq||!data)return;
 if(!w->have||w->cap!=cap||w->seq!=seq||w->data!=data){
  w->have=1;w->cursor=head;w->head_seen=head;w->cap=cap;w->seq=seq;w->data=data;
  logtext(f,"QUEUE_BASELINE lane=");hex(f,k,1);logtext(f," capacity=");hex(f,cap,4);logtext(f," head=");hex(f,head,8);logtext(f,"\r\n");return;
 }
 if(head!=w->head_seen){w->head_seen=head;if(w->progress<128){w->progress++;logtext(f,"QUEUE_PROGRESS lane=");hex(f,k,1);logtext(f," head=");hex(f,head,8);logtext(f," cursor=");hex(f,w->cursor,8);logtext(f,"\r\n");}}
 U32 delta=head-w->cursor;
 if(delta>cap){w->cursor=head-cap;w->gaps++;logtext(f,"QUEUE_GAP overwritten_or_reset\r\n");delta=cap;}
 if(delta>32){w->cursor=head-32;w->gaps++;logtext(f,"QUEUE_GAP per_poll_bound\r\n");delta=32;}
 int havehandle=owner_handle(game,&handle);
 for(U32 q=0;q<delta;q++){
  U32 pos=w->cursor,idx=pos&(cap-1),s1=0,s2=0;
  if(!read_at(seq,idx*4,&s1,4)||(s1!=pos+1&&s1!=pos+cap)){w->blocked++;break;}
  if(!read_at(data,(U64)idx*len,row,len)||!read_at(data,(U64)idx*len,r2,len)||
     !same(row,r2,len)||!read_at(seq,idx*4,&s2,4)||s2!=s1||
     !read_at(game,offsets[k],again,32)||u32(again)!=cap||qword(again+16)!=seq||qword(again+24)!=data||
     !((u32(again+8)-pos)>0&&(u32(again+8)-pos)<=cap)||!owner_matches(game,slot,&owner)){w->blocked++;break;}
  w->cursor++;
  // For equip rows both the embedded ped pointer and handle (when available)
  // must agree. Secondary rows contain no pointer, require exact handle.
  if((!k&&(qword(row+0x28)!=owner.ped||(havehandle&&u32(row)!=handle)))||(k&&(!havehandle||u32(row)!=handle))){w->other++;continue;}
  if(w->logged>=128)continue;w->logged++;
  logtext(f,"QUEUE_REQUEST lane=");hex(f,k,1);logtext(f," tick=");hex(f,marker_ticks,8);logtext(f," pos=");hex(f,pos,8);
  logtext(f,s1==pos+1?" PUBLISHED":" RETIRED_UNREUSED");
  logtext(f," handle=");hex(f,u32(row),8);logtext(f," item_or_command=");hex(f,u32(row+8),8);
  if(!k){logtext(f," key_word1=");hex(f,u32(row+12),8);logtext(f," key_word2=");hex(f,u32(row+16),8);logtext(f," flags=");hex(f,row[0x30],2);}
  logtext(f," raw=");bytes_log(f,row,len);logtext(f," REQUEST_NOT_PROOF_OF_EXECUTION\r\n");
  if(!k)outfit_sample(f,game,slot,row,pos,cap,seq,data,s1);
 }
}
static void marker_sample(H f,U64 game,int slot){
 if(!fast_on)return;marker_ticks++;if(verified_layout){if(verified_q0)queue_sample(f,game,slot,0);if(verified_q1)queue_sample(f,game,slot,1);if(verified_arrays)exact_arrays(f,game,slot);return;}lane_sample(f,game,slot);
 if(marker_events>=MARKER_CAP){if(!marker_limited){logtext(f,"REBUILD_MARKER_LIMIT\r\n");marker_limited=1;}return;}
 U8 h[16],again[16];U32 nr=1;
 if(owner.size<0x340||!read_at(owner.obj,0x330,h,16)){
  if(!marker_gap){logtext(f,"REBUILD_MARKER_GAP header unreadable\r\n");marker_events++;}marker_gap=1;return;
 }
 if(marker_have&&!marker_gap&&same(h,marker_last,16))return;
 if(!owner_matches(game,slot,&owner)||!read_at(owner.obj,0x330,again,16)||!same(h,again,16)){
  if(!marker_gap){logtext(f,"REBUILD_MARKER_GAP owner or initial header unstable\r\n");marker_events++;}marker_gap=1;return;
 }
 if(!marker_attempt_have||!same(marker_attempt_header,h,16)){copy(marker_attempt_header,h,16);marker_attempt_have=1;marker_attempt_count=0;}
 if(marker_attempt_count>=3)return;marker_attempt_count++;
 U64 p=qword(h+8);capture_ref(p,&refs[0]);ref_parent[0]=0xff;ref_depth[0]=0;ref_off[0]=0;
 U32 attempts=0,limited=0;
 // Breadth-first, bounded. The prior live log contained candidate child
 // pointers after +0x68: inspect the entire captured node, not only +0..3F.
 for(U32 parent=0;parent<nr&&attempts<GRAPH_ATTEMPTS;parent++){
  struct RefCapture *r=&refs[parent];if(r->status||ref_depth[parent]>=GRAPH_DEPTH)continue;
  for(U32 step=0;step<r->n/8&&attempts<GRAPH_ATTEMPTS;step++){
   U32 x=(step*8+0x68)%r->n;
   // r->n is aligned to eight; modulo covers every aligned slot.
   U64 child=qword(r->bytes+x);
   if(child<0x10000||child>0x7fffffffffffULL||child%8||child==owner.ped||child==owner.model||child==owner.proxy||
      (child>=owner.obj&&child-owner.obj<owner.size))continue;
   U32 dup=0;for(U32 j=0;j<nr;j++)dup|=child==refs[j].addr||(child>=refs[j].addr&&child-refs[j].addr<refs[j].n);
   if(dup)continue;
   if(nr>CHILD_CAP){limited=1;break;}
   attempts++;U32 status=capture_ref(child,&refs[nr]);if(status==1||status==2)continue;
   ref_off[nr]=x;ref_parent[nr]=parent;ref_depth[nr]=ref_depth[parent]+1;nr++;
  }
 }
 if(attempts>=GRAPH_ATTEMPTS)limited=1;
 U8 again_bytes[REF_BYTES];int root_consistent=1,graph_consistent=1;
 for(U32 j=0;j<nr;j++)if(!refs[j].status&&
    (!readmem(refs[j].addr,again_bytes,refs[j].n)||!same(again_bytes,refs[j].bytes,refs[j].n))){
     graph_consistent=0;if(!j)root_consistent=0;refs[j].status=4;refs[j].n=0;
 }
 int consistent=owner_matches(game,slot,&owner)&&read_at(owner.obj,0x330,again,16)&&same(h,again,16);
 logtext(f,"REBUILD_MARKER sample10ms=");hex(f,marker_ticks,8);logtext(f," raw330=");hex(f,u32(h),8);logtext(f," raw334=");hex(f,u32(h+4),8);logtext(f," raw338=");hex(f,p,16);
 logtext(f,consistent?" HEADER_STABLE":" HEADER_CHANGED_DURING_CAPTURE");if(!root_consistent)logtext(f," ROOT_CHANGED_DURING_CAPTURE");if(!graph_consistent)logtext(f," GRAPH_CHANGED_DURING_CAPTURE");logtext(f," SEMANTICS_UNCONFIRMED\r\n");
 if(consistent&&root_consistent){marker_stable++;logtext(f,"REBUILD_GRAPH nodes=");hex(f,nr,2);logtext(f," attempts=");hex(f,attempts,2);logtext(f," limited=");hex(f,limited,1);logtext(f,graph_consistent?" MAX_DEPTH_2_NOT_OBJECT_OWNERSHIP\r\n":" PARTIAL_STABLE_PATHS_ONLY\r\n");for(U32 i=0;i<nr;i++){if(i&&refs[ref_parent[i]].status){refs[i].status=4;refs[i].n=0;}ref_log(f,&refs[i],i,ref_off[i]);}copy(marker_last,h,16);marker_have=1;marker_gap=0;}
 else {marker_unstable++;marker_gap=1;} // next poll retries; never publish stale pointed data as associated
 marker_events++;
}
static void marker_summary(H f){
 if(verified_layout){logtext(f,"EXACT_SUMMARY stable_arrays=");hex(f,exact_good,8);logtext(f," rejected_arrays=");hex(f,exact_bad,8);for(U32 k=0;k<2;k++){logtext(f," queue_requests=");hex(f,qw[k].logged,4);logtext(f," queue_gaps=");hex(f,qw[k].gaps,4);logtext(f," queue_other=");hex(f,qw[k].other,8);logtext(f," queue_blocked=");hex(f,qw[k].blocked,8);}logtext(f,"\r\n");}
 logtext(f,"REBUILD_SUMMARY polls=");hex(f,marker_ticks,8);logtext(f," events=");hex(f,marker_events,4);logtext(f," stable=");hex(f,marker_stable,4);logtext(f," changed_during_capture=");hex(f,marker_unstable,4);logtext(f," limited=");hex(f,marker_limited,1);logtext(f,"\r\n");
}
static void fast_finish(H f,const char*reason){
 if(!JAL_TRACE||!fast_on)return;fast_on=0;
 if(!source_installed){source_stop(f);layer_stop(f);dedup_stop(f);}
 else if(__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE))logtext(f,"FUNCTIONAL_GATE REMAINS_ACTIVE AFTER_DIAGNOSTIC_WINDOW\r\n");
 else logtext(f,"FUNCTIONAL_GATE OBSERVE_ONLY WAIT_STABLE_BASELINE\r\n");
 marker_summary(f);
 logtext(f,"FAST_SUMMARY reason=");logtext(f,reason);logtext(f," samples=");hex(f,fast_tick,8);logtext(f," valid=");hex(f,fast_good,8);logtext(f," rejected=");hex(f,fast_bad,8);logtext(f," events=");hex(f,fast_events,4);logtext(f,"\r\n");
}
static void fast_start(H f,const struct Snapshot*t,U32 tick){
 if(fast_started)return;fast_started=1;
 for(U32 i=0;i<t->main.n;i++)if(jacket(t->main.part[i].cat)){fast_jacket_index=i;break;}
 if(t->main.n>FAST_LIMIT){logtext(f,"FAST_SKIPPED baseline exceeds 128 entries\r\n");return;}
 copy(&owner,t,sizeof owner);fast_on=JAL_TRACE;source_install(f,game_base,t);
 if(!JAL_TRACE)return;
 logtext(f,"FAST_START nominal_sleep_ms=50 marker_sleep_ms=10 max_samples=2400 jacket_index=");hex(f,fast_jacket_index,4);logtext(f," base_tick500ms=");hex(f,tick,8);logtext(f," EXACT_PAIR_PILOT\r\n");
}
static void fast_sample(H f,U64 game,int slot){
 if(!fast_on)return;
 fast_tick++;
 U32 err=fast_read(game,slot,&fp);
 if(err){
  fast_bad++;if(!fast_gap){logtext(f,"FAST_GAP sample=");hex(f,fast_tick,8);logtext(f," reason=");hex(f,err,1);logtext(f," OWNER_OR_READ_OR_COUNT_OR_BLOCK_OR_UNSTABLE\r\n");fast_events++;}
  fast_gap=1;
 }else{
  fast_good++;
  if(!fast_have||fast_gap||!same((const U8*)&fp,(const U8*)&oldfp,sizeof fp)){
   U32 bc=0,dc=0,rc=0,reused_def=0,reused_rec=0,overlap=fp.count<oldfp.count?fp.count:oldfp.count;
   for(U32 i=0;i<fp.nb&&i<oldfp.nb;i++)bc+=fp.blocks[i]!=oldfp.blocks[i];
   for(U32 i=0;i<overlap;i++){dc+=fp.defs[i]!=oldfp.defs[i];rc+=fp.records[i]!=oldfp.records[i];}
   for(U32 i=0;i<fp.count;i++){U32 d=0,r=0;for(U32 j=0;j<oldfp.count;j++){d|=fp.defs[i]&&fp.defs[i]==oldfp.defs[j];r|=fp.records[i]&&fp.records[i]==oldfp.records[j];}reused_def+=d;reused_rec+=r;}
   logtext(f,"FAST_TOPOLOGY sample=");hex(f,fast_tick,8);logtext(f,fast_gap?" state=RECOVERY":fast_have?" state=CHANGE":" state=BASELINE");
   logtext(f," previous_count=");hex(f,oldfp.count,4);logtext(f," count=");hex(f,fp.count,4);logtext(f," alt_count=");hex(f,fp.alt,8);
   logtext(f," overlap=");hex(f,overlap,4);logtext(f," changed_blocks=");hex(f,bc,4);logtext(f," changed_definitions=");hex(f,dc,4);logtext(f," changed_records=");hex(f,rc,4);
   logtext(f," definitions_reused_any_slot=");hex(f,reused_def,4);logtext(f," records_reused_any_slot=");hex(f,reused_rec,4);
   logtext(f," raw330=");if(fp.valid_header)bytes_log(f,fp.tail,16);else logtext(f,"UNAVAILABLE");
   logtext(f," NONATOMIC_READ_ONLY\r\n");
   for(U32 i=0;i<fp.nid;i++){U32*id=fp.ids[i];logtext(f,"  FAST_SLOT index=");hex(f,id[0],4);logtext(f," item=");hex(f,id[1],8);logtext(f," cat=");hex(f,id[2],8);logtext(f," def=");hex(f,fp.defs[id[0]],16);logtext(f," rec=");hex(f,fp.records[id[0]],16);logtext(f,id[2]?"\r\n":" ID_UNAVAILABLE\r\n");}
   copy(&oldfp,&fp,sizeof fp);fast_have=1;fast_events++;
  }
  fast_gap=0;
 }
 if(fast_tick>=FAST_SAMPLES||fast_events>=FAST_EVENT_CAP)fast_finish(f,fast_tick>=FAST_SAMPLES?"SAMPLE_LIMIT":"EVENT_LIMIT");
}
/* Targeted static scan for selected disp32 memory operands. A match is a
   syntactic candidate, not an instruction boundary or a MetaPed ownership proof.
   Rank co-occurring accesses in one PE runtime-function range before dumping. */
#define SCAN_CHUNK 65536u
#define SCAN_BUDGET 0x08000000u
#define GROUP_CAP 4096u
#define TOP_CAP 24u
struct ScanRange{U32 begin,end;};
static struct ScanRange scan_ranges[32];
static U32 scan_count,scan_index,scan_pos,scan_bytes,scan_unreadable,scan_done,img_size,exception_rva,exception_n,scan_hits,group_overflow,unstable_hits;
static U8 scanbuf[SCAN_CHUNK+16];
struct Site {U32 rva,disp,kind,base,wide,len,zero;};
struct Group {U32 begin,end,known,wmask,rmask,hits,zeros,wide,base_mask[16];struct Site sites[6][2];};
static struct Group groups[GROUP_CAP];
static U32 group_n,field_hits[6],field_writes[6];
static U16 u16(const U8*p){return (U16)(p[0]|((U16)p[1]<<8));}
static int exec_range(U32 rva,U32 length,U32 *begin,U32 *end){
 for(U32 i=0;i<scan_count;i++)if(rva>=scan_ranges[i].begin&&rva<scan_ranges[i].end&&length<=scan_ranges[i].end-rva){if(begin)*begin=scan_ranges[i].begin;if(end)*end=scan_ranges[i].end;return 1;}return 0;
}
static int function_bounds(U64 game,U32 anchor,U32*begin,U32*end){
 U32 lo=0,hi=exception_n;
 while(lo<hi){U32 mid=lo+(hi-lo)/2;U8 r[12],again[12];if(!readmem(game+exception_rva+12*(U64)mid,r,12))return 0;
 U32 a=u32(r),b=u32(r+4),u=u32(r+8);if(a>=b||b>img_size||!u||u>=img_size)return 0;
 if(anchor<a)hi=mid;else if(anchor>=b)lo=mid+1;else{
  if(!exec_range(a,b-a,0,0)||!readmem(game+exception_rva+12*(U64)mid,again,12)||!same(r,again,12))return 0;*begin=a;*end=b;return 1;
 }}return 0;
}
static int field_index(U32 disp){switch(disp){case 0x330:return 0;case 0x334:return 1;case 0x338:return 2;case 0x268:return 3;case 0x26c:return 4;case 0x270:return 5;default:return -1;}}
static U32 field_offset(U32 i){static const U32 d[]={0x330,0x334,0x338,0x268,0x26c,0x270};return d[i];}
/* Decode a narrow set of common x64 register-base disp32 operand patterns
   backwards from a displacement. RSP stack references and SIB with explicit
   index are omitted, because they provide weak evidence of a fixed field.
   No general x64 decoder: unsupported opcodes and instruction-boundary
   ambiguity are explicitly limitations. */
static int decode_site(const U8*b,U32 n,U32 d,struct Site*s){
 if(d<3||d+4>n)return 0;
 U32 mi=d-1,mod=b[mi],base=mod&7,sib=0;
 if((mod>>6)!=2||base==4){
  if(d<4)return 0;mi=d-2;mod=b[mi];if((mod>>6)!=2||(mod&7)!=4)return 0;sib=1;base=b[d-1]&7;if(((b[d-1]>>3)&7)!=4)return 0;
 }
 U32 opi=mi-1,op=b[opi],ext=(mod>>3)&7,kind=0,extra=0,wide=0,rex=0,zeroimm=0;
 if(op==0x89||op==0x87||op==0x31||op==0x09||op==0x21)kind=1;
 else if(op==0x8b||op==0x39||op==0x3b||op==0x85)kind=2;
 else if(op==0xc7&&ext==0){kind=1;extra=4;}
 else if(op==0x83||op==0x81){kind=ext==7?2:1;extra=op==0x83?1:4;}
 else if(op==0xff&&(ext==0||ext==1))kind=1;
 else if((op==0x11||op==0x29||op==0x7f)&&opi&&b[opi-1]==0x0f){kind=1;opi--;wide=1;}
 else if((op==0x11||op==0x29||op==0x7f)&&opi>=2&&b[opi-2]==0xc5){kind=1;opi-=2;wide=1;}
 else return 0;
 if(opi&&b[opi-1]>=0x40&&b[opi-1]<=0x4f){rex=b[--opi];if(rex&8)wide=1;}
 if(sib&&(rex&2))return 0;
 base|=(rex&1)?8:0;if(base==4)return 0;
 if(d+4+extra>n)return 0;
 if(op==0xc7&&extra==4&&u32(b+d+4)==0)zeroimm=1;
 s->rva=opi;s->disp=u32(b+d);s->kind=kind;s->base=base;s->wide=wide;s->len=d+4+extra-opi;s->zero=zeroimm;return 1;
}
static U32 popcnt(U32 x){U32 n=0;while(x){n+=x&1;x>>=1;}return n;}
static U32 score(const struct Group*g){
 U32 w=g->wmask,r=g->rmask,best=0;
 for(U32 k=0;k<16;k++){U32 m=g->base_mask[k],v=popcnt(m&7)+popcnt((m>>3)&7);if(v>best)best=v;}
 return 10*popcnt(w&7)+6*popcnt((w>>3)&7)+3*popcnt(r&7)+popcnt((r>>3)&7)+12*best+8*(g->zeros!=0)+5*(g->wide!=0)+2*g->known;
}
static void add_site(U64 game,struct Site*s,int fi){
 U32 a=0,b=0;int known=function_bounds(game,s->rva,&a,&b);
 if(!known){U32 lo=0,hi=0;exec_range(s->rva,1,&lo,&hi);a=s->rva&~255u;if(a<lo)a=lo;b=a+256;if(b>hi)b=hi;}
 U32 i=0;while(i<group_n&&(groups[i].begin!=a||groups[i].known!=(U32)known))i++;
 if(i==group_n){if(group_n>=GROUP_CAP){group_overflow++;return;}group_n++;groups[i].begin=a;groups[i].end=b;groups[i].known=known;}
 struct Group*g=&groups[i];g->hits++;
 if(s->kind==1){g->wmask|=1u<<fi;g->base_mask[s->base]|=1u<<fi;g->zeros+=s->zero;g->wide+=s->wide;}else g->rmask|=1u<<fi;
 struct Site*old=&g->sites[fi][s->kind-1];if(!old->len||(s->zero&&!old->zero)||(s->wide&&!old->wide))*old=*s;
}
static void scan_init(H f,U64 game){
 U8 dos[64],pe[88],sec[40],dd[36];U32 total=0;
 if(!readmem(game,dos,64))goto rejected;U32 off=u32(dos+60);
 if(off<64||off>4096||!readmem(game+off,pe,88)||u32(pe)!=0x4550)goto rejected;
 U32 count=u16(pe+6),opts=u16(pe+20);img_size=u32(pe+80);
 if(!count||count>96||opts<112||opts>512||img_size<0x0ABB6918u||img_size>0x40000000u)goto rejected;
 for(U32 i=0;i<count;i++){
  if(!readmem(game+off+24+opts+40*i,sec,40))goto rejected;
  if(!(u32(sec+36)&0x20000000u))continue;
  U32 rva=u32(sec+12),n=u32(sec+8);if(!n)n=u32(sec+16);
  if(!rva||!n||rva>=img_size||n>img_size-rva||scan_count>=32||n>SCAN_BUDGET-total)goto rejected;
  for(U32 j=0;j<scan_count;j++)if(rva<scan_ranges[j].end&&rva+n>scan_ranges[j].begin)goto rejected;
  scan_ranges[scan_count].begin=rva;scan_ranges[scan_count++].end=rva+n;total+=n;
 }
 if(!scan_count)goto rejected;
 if(opts>=144&&readmem(game+off+24+108,dd,sizeof dd)&&u32(dd)>=4){U32 r=u32(dd+28),n=u32(dd+32);if(r&&r<img_size&&n&&n<=img_size-r&&n%12==0&&n/12<=0x200000u){exception_rva=r;exception_n=n/12;}}
 scan_pos=scan_ranges[0].begin;
 logtext(f,"REBUILD_SCAN_START bytes=");hex(f,total,8);logtext(f," runtime_functions=");hex(f,exception_n,8);logtext(f," DISP32_CANDIDATES_ONLY\r\n");return;
 rejected:scan_count=0;scan_done=1;logtext(f,"REBUILD_SCAN_SKIPPED invalid PE ranges\r\n");
}
static void scan_report(H f,U64 game){
 logtext(f,"REBUILD_SCAN_COMPLETE bytes=");hex(f,scan_bytes,8);logtext(f," unreadable=");hex(f,scan_unreadable,8);logtext(f," hits=");hex(f,scan_hits,8);logtext(f," groups=");hex(f,group_n,4);logtext(f," group_overflow=");hex(f,group_overflow,8);logtext(f," unstable=");hex(f,unstable_hits,8);logtext(f,"\r\n");
 for(U32 i=0;i<6;i++){logtext(f,"REBUILD_FIELD disp=");hex(f,field_offset(i),4);logtext(f," hits=");hex(f,field_hits[i],8);logtext(f," writes=");hex(f,field_writes[i],8);logtext(f,"\r\n");}
 for(U32 k=0;k<TOP_CAP;k++){
  U32 best=0xffffffffu,points=0;
  for(U32 i=0;i<group_n;i++)if(groups[i].wmask){U32 v=score(&groups[i]);if(v>points){best=i;points=v;}}
  if(best==0xffffffffu)break;struct Group*g=&groups[best];
  logtext(f,"REBUILD_FUNCTION_CANDIDATE rank=");hex(f,k+1,2);logtext(f," score=");hex(f,points,4);logtext(f," entry=");hex(f,g->begin,8);logtext(f," end=");hex(f,g->end,8);logtext(f,g->known?" bounds=PE_RUNTIME_FUNCTION":" bounds=CONTEXT_BUCKET");logtext(f," wmask=");hex(f,g->wmask,2);logtext(f," rmask=");hex(f,g->rmask,2);logtext(f," hits=");hex(f,g->hits,4);logtext(f," NOT_PROVEN_OWNER_OR_BOUNDARY\r\n");
  for(U32 i=0;i<6;i++)for(U32 q=0;q<2;q++){
   struct Site*s=&g->sites[i][q];if(!s->len)continue;
   U32 lo=0,hi=0;if(!exec_range(s->rva,s->len,&lo,&hi))continue;U32 start=s->rva-lo>40?s->rva-40:lo,len=hi-start>128?128:hi-start;U8 a[128],b[128];
   if(!readmem(game+start,a,len)||!readmem(game+start,b,len)||!same(a,b,len)){logtext(f,"  REBUILD_SITE_CONTEXT_UNSTABLE\r\n");continue;}
   logtext(f,"  REBUILD_SITE rva=");hex(f,s->rva,8);logtext(f," disp=");hex(f,s->disp,4);logtext(f,q?" READ_CANDIDATE":" WRITE_CANDIDATE");logtext(f," base_reg=");hex(f,s->base,2);logtext(f," zero_immediate=");hex(f,s->zero,1);logtext(f," wide=");hex(f,s->wide,1);logtext(f," window_rva=");hex(f,start,8);logtext(f," bytes=");bytes_log(f,a,len);logtext(f,"\r\n");
  }
  // Dump complete small functions, otherwise bounded first 384 bytes.
  U32 end=g->end-g->begin>384?g->begin+384:g->end;
  for(U32 p=g->begin;p<end;){U32 n=end-p>64?64:end-p;logtext(f,"  REBUILD_CODE rva=");hex(f,p,8);logtext(f," ");raw_stable(f,game,p,n,"BYTES");p+=n;}
  g->wmask=0;
 }
 logtext(f,"REBUILD_SCAN_REPORT_END EXACT_PAIR_PILOT\r\n");
}
static void scan_step(H f,U64 game){
 if(scan_done)return;
 for(U32 step=0;step<32&&scan_index<scan_count;step++){
  U32 lo=scan_ranges[scan_index].begin,hi=scan_ranges[scan_index].end,remain=hi-scan_pos,n=remain<SCAN_CHUNK?remain:SCAN_CHUNK;
  U32 pre=scan_pos-lo>8?8:scan_pos-lo,post=remain-n>8?8:remain-n,base=scan_pos-pre,total=pre+n+post;
  if(!readmem(game+base,scanbuf,total))scan_unreadable+=n;
  else {scan_bytes+=n;
   for(U32 j=pre;j<pre+n&&j+4<=total;j++){
    if(scanbuf[j+2]||scanbuf[j+3]||(scanbuf[j+1]!=2&&scanbuf[j+1]!=3))continue;
    int fi=field_index(u32(scanbuf+j));if(fi<0)continue;struct Site s;zero(&s,sizeof s);
    if(!decode_site(scanbuf,total,j,&s))continue;U8 again[16];
    if(s.len>sizeof again||!readmem(game+base+s.rva,again,s.len)||!same(again,scanbuf+s.rva,s.len)){unstable_hits++;continue;}
    s.rva+=base;scan_hits++;field_hits[fi]++;if(s.kind==1)field_writes[fi]++;add_site(game,&s,fi);
   }
  }
  scan_pos+=n;if(scan_pos==hi){scan_index++;if(scan_index<scan_count)scan_pos=scan_ranges[scan_index].begin;}
 }
 if(scan_index==scan_count){scan_done=1;scan_report(f,game);}
}
static U32 model_role(U64 model){
 U32 h[3],pair[2],id=0,detail=0;
 if(!model||!readmem(model+0x110,h,sizeof h)||!readmem(model+0x170,pair,sizeof pair)||
    !readmem(model+0x218,&id,4)||!readmem(model+0x25c,&detail,4)||
    h[0]!=h[1]||h[0]!=h[2]||h[0]!=id)return 0;
 if(id==0x2fe5af54u&&pair[0]==0xff31a8c6u&&pair[1]==0xd058819fu&&detail==0x1f1bec15u)return 1;
 if(id==0x257e5bacu&&pair[0]==0x2b161c68u&&pair[1]==0x072b3ff4u&&detail==0x080b4e9bu)return 2;
 return 0;
}
static struct Snapshot peer1,peer2,last_peer;
static U64 last_active;
static U32 dual_state;
/* Both callback locks protect baseline replacement. Armor selects a candidate,
   the complete stable clothing match is still mandatory. */
static void remember(struct Wardrobe*w,const struct Snapshot*t,U32 pb){
 U32 j=snapshot_jacket(t),n=kind_count(&t->main,1);
 if(!identity_eq(&w->base,t)||!n||n>1||(j&&w->j!=j)){
  if(w->j&&identity_eq(&w->base,t)&&!n&&list_eq(&w->base.main,&t->main,0)){
   U32 pack=jacket_pack(t,j);w->pack=pack;return;
  }
  w->j=w->shirt=0;w->key=0;copy(&w->base,t,sizeof *t);
  if(!source_known(t)||t->main.n<16)return;
  w->j=j;w->pack=jacket_pack(t,j);
  for(U32 i=0;i<t->main.n;i++)if(t->main.part[i].cat==0xB7174333u)w->shirt=t->main.part[i].item;
 }
 for(U32 i=0;i<t->main.n;i++)if(armor(t->main.part[i].cat)&&armor_slot(t->main.part[i].item)!=armor_slot(pb))w->j=0;
}
static void publish_pair(H f,const struct Snapshot*a,const struct Snapshot*b,U32 role){
 if(!source_installed||!layer_installed||!dedup_installed)return;
 if(__atomic_exchange_n(&source_busy,1,__ATOMIC_ACQUIRE))return;
 if(__atomic_exchange_n(&dedup_lock,1,__ATOMIC_ACQUIRE)){__atomic_store_n(&source_busy,0,__ATOMIC_RELEASE);return;}
 U32 old0=wardrobe[0].j,old1=wardrobe[1].j;
 remember(wardrobe,role==1?b:a,0x63EEBFA8u);
 remember(wardrobe+1,role==1?a:b,0xAA9DECEFu);
 __atomic_store_n(&paired,1,__ATOMIC_RELEASE);
 __atomic_store_n(&dedup_lock,0,__ATOMIC_RELEASE);__atomic_store_n(&source_busy,0,__ATOMIC_RELEASE);
 if(old0!=wardrobe[0].j||old1!=wardrobe[1].j){
  logtext(f,"DUAL BASE Jason=");hex(f,wardrobe[0].j,8);logtext(f," Lucia=");hex(f,wardrobe[1].j,8);logtext(f,"\r\n");
 }
}
static void dual_status(H f,U32 s,const char *label){
 __atomic_store_n(&paired,0,__ATOMIC_RELEASE);
 if(dual_state!=s){logtext(f,label);logtext(f,"\r\n");dual_state=s;}
}
static void dual_probe(H f,U64 game,int slot,const struct Snapshot*a){
 U32 role=model_role(a->model);U64 found=0;
 if(!role){dual_status(f,1,"DUAL UNKNOWN_MODEL");return;}
 for(int k=-8;k<=8;k++){
  if(!k)continue;
  U64 p=a->ped+256LL*k,m=0;U8 type=0;U32 ecs=0;
  if(p<0x10000||p>0x7ffffffff000ULL||!read_at(p,0x30,&type,1)||type!=3||
     !read_at(p,0x9c,&ecs,4)||(ecs&0x3e0000)!=0x60000||!((ecs^a->ecs)&0x1ffff)||
     !read_at(p,0x20,&m,8)||!m||m==a->model||model_role(m)!=3-role)continue;
  if(found){dual_status(f,2,"DUAL AMBIGUOUS");return;}
  found=p;
 }
 if(!found){dual_status(f,3,"DUAL NO_PARTNER");return;}
 if(!snapshot_for(game,slot,&peer1,found,a->ped)||!snapshot_for(game,slot,&peer2,found,a->ped)||
    peer2.obj==a->obj||!((peer2.ecs^a->ecs)&0x1ffff)||!identity_eq(&peer1,&peer2)||
    !list_eq(&peer1.main,&peer2.main,1)||model_role(peer2.model)!=3-role){
  dual_status(f,4,"DUAL UNSTABLE");return;
 }
 publish_pair(f,a,&peer2,role);
 if(dual_state==5&&last_active==a->ped&&identity_eq(&last_peer,&peer2)&&list_eq(&last_peer.main,&peer2.main,0))return;
 dual_state=5;last_active=a->ped;copy(&last_peer,&peer2,sizeof peer2);
 logtext(f,role==1?"DUAL TRACK active=Lucia partner=Jason":"DUAL TRACK active=Jason partner=Lucia");
 logtext(f," addedJason=");hex(f,__atomic_load_n(&wardrobe[0].hits,__ATOMIC_RELAXED),4);logtext(f," addedLucia=");hex(f,__atomic_load_n(&wardrobe[1].hits,__ATOMIC_RELAXED),4);
 logtext(f," ecs=");hex(f,peer2.ecs,8);logtext(f," jacket=");hex(f,snapshot_jacket(&peer2),8);
 for(U32 i=0;i<peer2.main.n;i++)if(armor(peer2.main.part[i].cat)){logtext(f," armor=");hex(f,peer2.main.part[i].item,8);}
 logtext(f,"\r\n");
}
static U32 MS worker(H self){
 H pinned=0;if(!GetModuleHandleExW(5,(const U16*)(U64)worker,&pinned))return 0;
 U32 n=GetModuleFileNameW(self,path,2048),start=0;if(!n||n>=2048)return 0;
 for(U32 i=0;i<n;i++)if(path[i]=='\\'||path[i]=='/')start=i+1;
 if(start+sizeof(logname)/2>2048)return 0;
 for(U32 i=0;i<sizeof(logname)/2;i++)path[start+i]=logname[i];
 H f=CreateFileW(path,0x40000000,1,0,2,0x80,0);if(f==(H)-1)return 0;
 if(!JAL_TRACE)logtext(f,"ArmorOverJacket 1.2.0 (x64)\r\nSolo + dual outfit matching. Wear jackets without armor for 5 seconds.\r\n");
 else logtext(f,"ArmorOverJacket 1.2.0 (x64)\r\nOffline-verified outfit descriptor tracing. Experimental source insertion plus exact jacket duplicate-disable bypass.\r\nVODKA 0.9.2 / VODKA Continued / Darner / LMB: inherited image profile.\r\n");
 U64 game=0;for(U32 i=0;i<30;i++){if(GetModuleHandleW(conflict_name)){logtext(f,"CONFLICT: AJR loaded, disabled\r\n");goto end;}game=find_image();if(game)break;Sleep(2000);}
 if(!game){logtext(f,"Game image not found.\r\n");goto end;}
 if(!check(f,game,0x05172940,player_sig,sizeof player_sig,"Player worker")||!check(f,game,0x00FE83B0,meta,sizeof meta,"MetaPed resolver"))goto end;
 int slot=get_slot(game);if(slot<0){logtext(f,"MetaPed layout could not be decoded.\r\n");goto end;}
 logtext(f,"MetaPed component slot: ");hex(f,slot,2);logtext(f,"\r\n");
 game_base=game;if(JAL_TRACE){equip_fingerprints(f,game);category_path(f,game);}exact_layout(f,game);if(verified_outfit)dedup_install(f,game);if(!JAL_TRACE)scan_done=1;else if(verified_layout){scan_done=1;logtext(f,"OFFLINE_SCAN_ALREADY_VERIFIED\r\n");}else scan_init(f,game);
 if(JAL_TRACE)logtext(f,"Wear jacket without armor; wait 8 seconds. One bounded fast observation window, 2400 nominal 50ms samples; 10ms marker polls.\r\n");
 U32 tick=0,seq=0,invalid=0,last_change=0,settled=0,have=0,stable_alt=0;
 for(;;){
  if(GetModuleHandleW(conflict_name)){logtext(f,"CONFLICT: AJR loaded, disabled\r\n");goto end;}
  if(snapshot(game,slot,&a)&&snapshot(game,slot,&b)&&identity_eq(&a,&b)&&list_eq(&a.main,&b.main,1)){
   invalid=0;dual_probe(f,game,slot,&b);
   if(__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE)&&identity_eq(&owner,&b)&&snapshot_jacket(&b)==active_jacket){
    U32 pack=jacket_pack(&b,active_jacket);
    if(!kind_count(&b.main,1))__atomic_store_n(&solo_pack,pack,__ATOMIC_RELEASE);
   }
   if((fast_on||source_installed)&&!identity_eq(&owner,&b)){
    if(source_installed)source_disarm(f,"IDENTITY_CHANGED");
    fast_finish(f,"IDENTITY_CHANGED");
   }
   if(baseline_seq&&!identity_eq(&baseline,&b)){baseline_seq=0;logtext(f,"PAIR_BASELINE_RESET: IDENTITY_CHANGED\r\n");}int altok=list_eq(&a.alt,&b.alt,1);
   if(!altok){zero(&b.alt,sizeof b.alt);b.alt.status=LIST_CHANGED;}
   if(JAL_TRACE&&fast_on&&!cycle_reported&&identity_eq(&owner,&b)){
    if(kind_count(&b.main,1))cycle_armor_seen=1;
    else if(cycle_armor_seen&&(marker_stable>=2||(verified_layout&&(qw[0].have||qw[1].have)))){
     cycle_reported=1;logtext(f,"JAL_CYCLE_CAPTURED armor_on_off_observed stable_markers=");hex(f,marker_stable,4);
     logtext(f," GRAPH_DIAGNOSTIC_NOT_FIX\r\n");
    }
   }
   if(baseline_seq&&!kind_count(&b.main,1)&&!list_eq(&baseline.main,&b.main,0)){
    baseline_seq=0;logtext(f,"PAIR_BASELINE_RESET: UNARMORED_OUTFIT_CHANGED\r\n");
   }
   int changed=!have||!identity_eq(&previous,&b)||!list_eq(&previous.main,&b.main,0)||stable_alt!=(U32)altok||(altok&&!list_eq(&previous.alt,&b.alt,0));
   if(changed||(!settled&&tick-last_change>=6)){
    if(changed){settled=0;last_change=tick;}else settled=1;
    if(!JAL_TRACE){
     if(changed){
      logtext(f,"OUTFIT ecs=");hex(f,b.ecs,8);logtext(f," jacket=");hex(f,snapshot_jacket(&b),8);
      logtext(f,kind_count(&b.main,1)?" armor=ON\r\n":" armor=OFF\r\n");
     }
    }else if(seq<120){sample_log(f,&b,++seq,tick,changed?"CHANGE":"SETTLED_3S");header_log(f,&b);
     pair_log(f,&b,seq,tick,settled);if(seq==120)logtext(f,"CAPTURE_LIMIT: 120 snapshots complete\r\n");}
    if(source_installed&&__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE)){int other=0,shirt=active_shirt==0,j=0;
     for(U32 i=0;i<b.main.n;i++){const struct Piece*x=&b.main.part[i];if(jacket(x->cat)){if(x->item!=active_jacket)other=1;else j=1;}if(armor(x->cat)&&!profile_armor(active_jacket,x->item))other=1;if(x->cat==0xB7174333u){if(x->item==active_shirt)shirt=1;else other=1;}}
     if(other||!shirt||(!kind_count(&b.main,1)&&!j)){source_disarm(f,"OUTFIT_CHANGED");fast_finish(f,"OUTFIT_CHANGED");}
    }
    if(!fast_started&&settled&&kind_count(&b.main,0)&&!kind_count(&b.main,1))fast_start(f,&b,tick);
    if(settled&&kind_count(&b.main,0)&&!kind_count(&b.main,1)){
     if(source_installed&&!source_known(&b)){logtext(f,"OUTFIT_PROFILE OBSERVE_ONLY body=");hex(f,b.body,8);for(U32 i=0;i<b.main.n;i++)if(jacket(b.main.part[i].cat)){logtext(f," jacket=");hex(f,b.main.part[i].item,8);logtext(f," cat=");hex(f,b.main.part[i].cat,8);}logtext(f,"\r\n");}
    }
    copy(&previous,&b,sizeof b);have=1;stable_alt=(U32)altok;
    if(seq>=120&&!source_installed)goto end;
   }
   if(settled&&source_installed&&!__atomic_load_n(&source_armed,__ATOMIC_ACQUIRE))source_arm(f,&b);
  }else {__atomic_store_n(&paired,0,__ATOMIC_RELEASE);if(++invalid==4){
   if(have)logtext(f,"PLAYER_OUTFIT_UNSTABLE: waiting for next stable sample\r\n");source_disarm(f,"UNSTABLE_PLAYER");have=0;settled=0;baseline_seq=0;
  }}
  if(JAL_TRACE){source_status(f);layer_report(f);}if(JAL_TRACE){dedup_flush(f);scan_step(f,game);}
  if(JAL_TRACE&&fast_on){for(U32 q=0;q<10;q++){for(U32 z=0;z<5;z++){Sleep(10);marker_sample(f,game,slot);}fast_sample(f,game,slot);}}
  else Sleep(500);
  tick++;
 }
end:if(source_installed)source_stop(f);if(layer_installed)layer_stop(f);if(dedup_installed)dedup_stop(f);if(!scan_done)logtext(f,"REBUILD_SCAN_INCOMPLETE worker ended before report\r\n");fast_finish(f,"WORKER_END");logtext(f,"Probe ended.\r\n");CloseHandle(f);return 0;
}
BOOL MS DllMain(H self,U32 reason,H reserved){(void)reserved;if(reason==1){DisableThreadLibraryCalls(self);H t=CreateThread(0,0,worker,self,0,0);if(t)CloseHandle(t);}return 1;}
