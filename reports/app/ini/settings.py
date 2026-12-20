"""Parse the key/value settings region of DSO29xx/DSO59xx ini files (lines 1..'state').
Usage: settings.py MAIN [OTHER ...]   (files of the same family = same line layout)
Prints TSV: line, key, occurrence#, value in each file (line-aligned)."""
import sys
def load(p):
    L = open(p, 'rb').read().decode('latin-1').split('\r\n')
    if L and L[-1] == '': L.pop()
    return L
def pairs(L):
    out = []  # (lineno(1-based), key, valueline)
    i = 0
    while i < len(L):
        s = L[i]
        if s == 'state': break
        if '=' in s and i < 3:
            out.append((i+1, s.split('=')[0], i)); i += 1; continue
        if s == '':
            i += 1; continue
        out.append((i+1, s, i+1)); i += 2
    return out
files = [load(p) for p in sys.argv[1:]]
occ = {}
print("line\tkey\tocc\t" + "\t".join(sys.argv[1:]))
for ln, k, vi in pairs(files[0]):
    occ[k] = occ.get(k, 0) + 1
    vals = []
    for F in files:
        if F[ln-1] != files[0][ln-1]:
            vals.append('KEYMISMATCH:' + F[ln-1])
        else:
            v = F[vi]
            if '=' in v and vi == ln-1: v = v.split('=', 1)[1]
            vals.append(v.strip() if v.strip() else repr(v))
    print(f"{ln}\t{k}\t{occ[k]}\t" + "\t".join(vals))
