"""Summarize runs of repeated 'key\\nvalue' pairs (same key name) and numeric runs.
Usage: keyruns.py file [startline]"""
import sys, re, collections
NUM = re.compile(r'^\s*-?\d+(\.\d+)?\s*$')
L = open(sys.argv[1], 'rb').read().decode('latin-1').split('\r\n')
if L and L[-1] == '': L.pop()
start = int(sys.argv[2]) if len(sys.argv) > 2 else 1
i = start - 1
while i < len(L):
    s = L[i]
    if NUM.match(s):
        j = i
        while j < len(L) and NUM.match(L[j]): j += 1
        v = [int(float(x)) for x in L[i:j]]
        c = collections.Counter(v)
        print(f"{i+1}-{j}: NUM n={j-i} min={min(v)} max={max(v)} distinct={len(c)} top={c.most_common(4)}")
        i = j; continue
    if s == '':
        i += 1; continue
    # key with following value: count run of same key (key,value) pairs
    j = i; vals = []
    while j + 1 < len(L) and L[j] == s and not (L[j+1] == s):
        vals.append(L[j+1].strip()); j += 2
    if len(vals) >= 3:
        c = collections.Counter(vals)
        print(f"{i+1}-{j}: KEYRUN {s!r} x{len(vals)} values={c.most_common(6)}")
        i = j; continue
    print(f"{i+1}: {s!r}" + (f" = {L[i+1].strip()!r}" if i+1 < len(L) and NUM.match(L[i+1]) else ""))
    i += 2 if (i+1 < len(L) and NUM.match(L[i+1]) and not NUM.match(L[i+2] if i+2 < len(L) else '')) else 1
