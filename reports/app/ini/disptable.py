"""Analyse the 4801-number block that follows the 160 'Chan D n'/'Chan LA n' names
(after 'searchgroup'). Usage: disptable.py file firstline(1-based, the lone value)"""
import sys
L = open(sys.argv[1], 'rb').read().decode('latin-1').split('\r\n')
s = int(sys.argv[2]) - 1
v = [int(x) for x in L[s:s+4801]]
print("lead value:", v[0], " next line:", repr(L[s+4801]))
t = [tuple(v[1+3*i:4+3*i]) for i in range(1600)]
for g in range(160):
    grp = t[10*g:10*g+10]
    if len(set(grp)) == 1:
        print(f"row{g:3d}: {grp[0]} x10")
    else:
        print(f"row{g:3d}: {grp}")
