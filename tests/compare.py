import subprocess as sp,sys
def run(path,flag):
 out=[]
 for i in range(87):
  p=sp.run(['.build/mock_loader',path,str(i),flag],capture_output=True,timeout=10)
  assert not p.returncode,(i,p.stderr[-150:])
  out.append(list(map(int,p.stdout.split())))
 return out
old=run(sys.argv[1],'old')
new=run(sys.argv[2],'release')
for a,b in zip(old,new):
 assert a[:6]==b[:6],(a,b)
for k in [6,7]:
 print(k,sum(x[k] for x in old),sum(x[k] for x in new))
