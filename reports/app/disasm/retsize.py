import json,sys,re
asm=open(sys.argv[1]).read().splitlines()
exp=json.load(open(sys.argv[2]))
def find(o):
    if isinstance(o,dict):
        if 'exports' in o and isinstance(o['exports'],list): return o['exports']
        for v in o.values():
            r=find(v)
            if r: return r
e=find(exp)
idx={}
for i,l in enumerate(asm):
    m=re.match(r'\s*([0-9a-f]+):',l)
    if m: idx[int(m.group(1),16)]=i
addrs=sorted(int(x['address'],16) for x in e)
for x in sorted(e,key=lambda x:int(x['address'],16)):
    a=int(x['address'],16); i=idx.get(a)
    if i is None: print(x['name'],'?'); continue
    # follow jmp thunk
    l=asm[i]
    m=re.search(r'\tjmp\s+(?:0x)?([0-9a-f]+)',l)
    if m:
        a=int(m.group(1),16); i=idx[a]
    rets=[]
    for j in range(i,min(i+6000,len(asm))):
        if re.search(r'\tret',asm[j]):
            mm=re.search(r'ret\s+0x([0-9a-f]+)',asm[j]); rets.append(int(mm.group(1),16) if mm else 0); break
    print(f"{x['name']:40s} {x['address']} impl={a:#x} ret={rets} nargs={[r//4 for r in rets]}")
