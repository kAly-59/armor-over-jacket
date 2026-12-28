"""Optional offline check against a user-supplied matching PE; not a runtime dependency."""
import pathlib, re, struct, sys
d=pathlib.Path(sys.argv[1]).read_bytes()
assert d[:2]==b'MZ'
pe=struct.unpack_from('<I',d,0x3c)[0]
assert d[pe:pe+4]==b'PE\0\0'
assert struct.unpack_from('<I',d,pe+8)[0]==1794606036
n=struct.unpack_from('<H',d,pe+6)[0]
opt=struct.unpack_from('<H',d,pe+20)[0]
sections=[]
for i in range(n):
 off=pe+24+opt+40*i
 vs,va,rs,fo=struct.unpack_from('<IIII',d,off+8)
 sections.append((va,min(vs,rs),fo))
def mapped(a,n):
 for va,size,fo in sections:
  if va<=a and a+n<=va+size:return d[fo+a-va:fo+a-va+n]
 raise ValueError(f'not file-backed: {a:#x}')
src=pathlib.Path(__file__).resolve().parents[1].joinpath('src/jal.c').read_text()
sigs={int(i):bytes(int(x,16) for x in re.findall(r'0x[0-9a-f]+',v)) for i,v in re.findall(r'exact_sig(\d+)\[\]=\{([^}]+)\}',src)}
refs={int(i):(int(a,16),name) for a,i,name in re.findall(r'check\(f,game,(0x[0-9a-f]+),exact_sig(\d+),sizeof exact_sig\d+,"([^"]+)"\)',src)}
assert len(refs)==len(sigs)==10
# Independent semantic anchor checks at confirmed function instruction boundaries.
assert refs[1][0]==0x03999B5D and mapped(refs[1][0],7)==bytes.fromhex('4969d460010000')
assert refs[2][0]==0x03999D01 and mapped(refs[2][0],7)==bytes.fromhex('4989f8498d4d60')
for i,(a,name) in sorted(refs.items()):
 assert mapped(a,len(sigs[i]))==sigs[i],name
 print(f'PASS {name} RVA={a:08X}')

ds={int(i):bytes(int(x,16) for x in re.findall(r'0x[0-9a-f]+',v)) for i,v in re.findall(r'dedup_sig(\d+)\[\]=\{([^}]+)\}',src)}
dr={int(i):(int(a,16),name) for a,i,name in re.findall(r'check\(f,game,(0x[0-9a-f]+),dedup_sig(\d+),sizeof dedup_sig\d+,"([^"]+)"\)',src)}
assert len(ds)==len(dr)==6
for i,(a,name) in sorted(dr.items()):
 assert mapped(a,len(ds[i]))==ds[i],name
 print(f'PASS {name} RVA={a:08X}')

ss={int(i):bytes(int(x,16) for x in re.findall(r'0x[0-9a-f]+',v)) for i,v in re.findall(r'source_sig(\d+)\[\]=\{([^}]+)\}',src)}
sr={int(i):(int(a,16),name) for a,i,name in re.findall(r'check\(f,game,(0x[0-9a-f]+),source_sig(\d+),sizeof source_sig\d+,"([^"]+)"\)',src)}
assert len(ss)==len(sr)==6
for i,(a,name) in sorted(sr.items()):
 assert mapped(a,len(ss[i]))==ss[i],name
 print(f'PASS {name} RVA={a:08X}')

ls={int(i):bytes(int(x,16) for x in re.findall(r'0x[0-9a-f]+',v)) for i,v in re.findall(r'layer_sig(\d+)\[\]=\{([^}]+)\}',src)}
lr={int(i):(int(a,16),name) for a,i,name in re.findall(r'check\(f,game,(0x[0-9a-f]+),layer_sig(\d+),sizeof layer_sig\d+,"([^"]+)"\)',src)}
assert len(ls)==len(lr)==5
for i,(a,name) in sorted(lr.items()):
 assert mapped(a,len(ls[i]))==ls[i],name
 print(f'PASS {name} RVA={a:08X}')
