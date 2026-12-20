"""Decode the 'statedis' state/symbol table (1024 records).
Usage: statetable.py file  -- finds 'statedis', record = pattern, label, W codes, 8 chars"""
import sys, collections
L = open(sys.argv[1], 'rb').read().decode('latin-1').split('\r\n')
s = L.index('statedis')
print(f"'statedis' at line {s+1} = {L[s+1]!r}")
i = s + 2
W = len(L[i])  # pattern width (16 B, 24 A&B)
n = 0; nondef = []
stats = collections.Counter()
while i < len(L) and L[i] != 'searchgroup':
    pat, lab = L[i], L[i+1]
    codes = [int(x) for x in L[i+2:i+2+W]]
    chars = [int(x) for x in L[i+2+W:i+2+W+8]]
    assert len(pat) == W, (i, pat)
    stats.update(codes)
    name = ''.join(chr(c) for c in chars)
    if pat != 'X'*W or lab or set(codes) != {255} or name.strip():
        nondef.append((n, i+1, pat, lab, codes, name))
    n += 1; i += 2 + W + 8
print(f"pattern width {W}, records {n}, record lines {2+W+8}, ends before line {i+1} ({L[i]!r})")
print("code value histogram:", dict(stats))
for r in nondef:
    print(f"rec {r[0]:4d} line {r[1]}: pat={r[2]} label={r[3]!r} codes={r[4]} chars={r[5]!r}")
print("searchgroup section:", [L[k] for k in range(i, i+15)])
