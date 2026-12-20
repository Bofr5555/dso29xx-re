# minimal MSVC demangler for free functions with simple pointer/builtin params
import sys
B={'C':'signed char','D':'char','E':'unsigned char','F':'short','G':'unsigned short','H':'int','I':'unsigned int','J':'long','K':'unsigned long','M':'float','N':'double','X':'void','_N':'bool'}
def dem(s):
    name,rest=s[1:].split('@@',1)
    cc=rest[1]; rest=rest[2:]
    ccs={'A':'__cdecl','G':'__stdcall','E':'__thiscall'}[cc]
    back=[]; i=0
    def typ(top=True):
        nonlocal i
        c=rest[i]
        if c.isdigit(): i+=1; return back[int(c)]
        st=i
        if c=='P' or c=='Q':
            i+=2  # PA / QA
            t=typ(False)+'*'
        elif c=='_': t=B[rest[i:i+2]]; i+=2
        else: t=B[c]; i+=1
        if top and i-st>1 and len(back)<10: back.append(t)
        return t
    ret=typ(False)
    args=[]
    while i<len(rest) and rest[i]!='@' and rest[i]!='Z':
        args.append(typ())
    return f"{ret} {ccs} {name}(" + ", ".join(f"{a} a{n+1}" for n,a in enumerate(args)) + f")  // {len(args)} args"
for s in sys.argv[1:]: print(dem(s))
