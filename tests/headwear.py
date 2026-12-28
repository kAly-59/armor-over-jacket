import re,sys,subprocess
s=open(sys.argv[1]).read()
d={k:re.findall(r'^  \w+ cat=(\w+) item=(\w+)',v.split('SECONDARY_98')[0],re.M) for k,v in re.findall(r'SNAPSHOT seq=(\w+)(.*?)(?=SNAPSHOT seq=|\Z)',s,re.S)}
from pathlib import Path
src=Path('tests/glasses.py').read_text()
cases=['001C','0020','0021','0023','0025','0026','0028','002A','002C','002E','0037','0039']
with open('.build/head.c','w') as f:
 print('#include "../src/jal.c"',file=f)
 for k in ['0018']+cases:
  rows=[(c,i) for c,i in d[k] if c!='F8BB65BE']
  if k in ['0021','0025']:
   rows += [(c,i) for c,i in d['0018'] if c=='B82D0DBA']
  assert len(rows)>=65
  print('static U32 rows'+k+'[][2]={'+','.join('{0x'+c+',0x'+i+'}' for c,i in rows)+'};',file=f)
 print('static int test('+src.split('static int test(')[1].split('#define A')[0],file=f)
 print('int main(void){int errors=0;',file=f)
 for k in cases:
  print('errors+=!test(rows0018,65,rows'+k+',sizeof rows'+k+'/8,0);',file=f)
 print('errors+=test(rows0018,65,rows0021,67,2);errors+=test(rows0018,65,rows0021,67,4);return errors;}',file=f)
subprocess.run('gcc -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections .build/head.c -o .build/head'.split(),check=True)
subprocess.run(['.build/head'],check=True)
print('14 headwear checks passed')
