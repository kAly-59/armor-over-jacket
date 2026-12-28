import re,sys,subprocess
s=open(sys.argv[1]).read()
d={k:re.findall(r'^  \w+ cat=(\w+) item=(\w+)',v.split('SECONDARY_98')[0],re.M) for k,v in re.findall(r'SNAPSHOT seq=(\w+)(.*?)(?=SNAPSHOT seq=|\Z)',s,re.S)}
with open('.build/replay.c','w') as f:
 print('#include "../src/jal.c"',file=f)
 for k in ('0011','0013','001B','001D'):
  assert len(d[k])==77
  print('static U32 rows'+k+'[][2]={'+','.join('{0x'+c+',0x'+i+'}' for c,i in d[k])+'};',file=f)
 print("""
static int replay(U32 off[][2],U32 on[][2]){
 zero(&owner,sizeof owner);owner.body=0xF6A70676;owner.main.status=LIST_OK;owner.main.n=77;verified_outfit=1;active_shirt=0;
 for(int i=0;i<77;i++){owner.main.part[i].cat=off[i][0];owner.main.part[i].item=off[i][1];if(off[i][0]==0xB7174333)active_shirt=off[i][1];}
 if(!source_known(&owner))return 0;
 active_jacket=snapshot_jacket(&owner);struct Match m;zero(&m,sizeof m);m.base=&owner;m.shirt=active_shirt;m.j=active_jacket;
 for(int i=76;i>=0;i--)if(!armor(on[i][0])&&!match_piece(&m,on[i][1],on[i][0]))return 0;
 return match_complete(&m);
}
int main(void){
 if(!replay(rows0011,rows0013)||!replay(rows001B,rows001D))return 1;
 if(replay(rows0011,rows001D)||replay(rows001B,rows0013))return 2;
 rows0013[1][1]^=1;if(replay(rows0011,rows0013))return 3;
 return 0;
}
""",file=f)
subprocess.run('gcc -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections .build/replay.c -o .build/replay'.split(),check=True)
subprocess.run(['.build/replay'],check=True)
print('5 replay checks passed')
