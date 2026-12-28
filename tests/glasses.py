import re,sys,subprocess
s=open(sys.argv[1]).read()
d={k:re.findall(r'^  \w+ cat=(\w+) item=(\w+)',v.split('SECONDARY_98')[0],re.M) for k,v in re.findall(r'SNAPSHOT seq=(\w+)(.*?)(?=SNAPSHOT seq=|\Z)',s,re.S)}
with open('.build/glasses.c','w') as f:
 print('#include "../src/jal.c"',file=f)
 for k in ('002E','002F'):
  print('static U32 rows'+k+'[][2]={'+','.join('{0x'+c+',0x'+i+'}' for c,i in d[k])+'};',file=f)
 print("""
static int test(U32 off[][2],U32 n,U32 on[][2],U32 count,int kind){
 zero(&owner,sizeof owner);owner.main.n=n;
 for(U32 i=0;i<n;i++){owner.main.part[i].cat=off[i][0];owner.main.part[i].item=off[i][1];}
 active_jacket=snapshot_jacket(&owner);if(!active_jacket)return 0;
 struct Match m;zero(&m,sizeof m);m.base=&owner;m.shirt=active_shirt;m.j=active_jacket;U32 existing=0;
 for(U32 i=0;i<count;i++){
 U32 c=on[i][0],id=on[i][1];
 if(c==0xD49A5421u&&kind==1)id++;
 if(jacket(c)&&kind==2)id++;
 if(jacket(c)&&kind==3)continue;
 if(!prefix_piece(&m,id,c,&existing))return 0;
 if(kind==4&&jacket(c)&&!prefix_piece(&m,id,c,&existing))return 0;
 }
 return match_complete(&m)&&existing==(kind!=3);
}
#define A rows002E,76
#define B rows002F,77
int main(void){return !(test(A,B,0)&&test(B,A,0)&&test(B,B,1)&&!test(A,B,2)&&test(B,A,3)&&!test(A,B,4)&&test(B,B,3));}
""",file=f)
subprocess.run('gcc -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections .build/glasses.c -o .build/glasses'.split(),check=True)
subprocess.run(['.build/glasses'],check=True)
print('7 accessory checks passed')
