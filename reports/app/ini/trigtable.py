"""Decode A&B sequence-trigger section ('triglevel'/'trigseq'/'trigword' + 512 records).
Usage: trigtable.py file"""
import sys, collections
L = open(sys.argv[1], 'rb').read().decode('latin-1').split('\r\n')
s = L.index('triglevel'); print("triglevel at", s+1)
i = s + 1; seq = []
while L[i] == 'trigseq': seq.append(int(L[i+1])); i += 2
print(f"trigseq x{len(seq)} lines {s+2}-{i}; nonzero idx:", [(k, v) for k, v in enumerate(seq) if v])
assert L[i] == 'trigword'; print("trigword at", i+1); i += 1
recs = []
while L[i] == 'Trigger word0':
    r0 = i; words = []
    while L[i] == 'Trigger word0': words.append(L[i+1]); i += 2
    vals = []
    while L[i] == 'Trigger value': vals.append(L[i+1].strip()); i += 2
    other = {}
    for k in ['Trigger source', 'Trigger number', 'Trigger mode', 'Trigger edge', 'Trigger if', 'Trigger rate']:
        assert L[i] == k, (i, L[i]); other[k] = L[i+1].strip(); i += 2
    recs.append((r0+1, i-r0, tuple(words), tuple(vals), tuple(other.items())))
print("records:", len(recs), "lines/record:", collections.Counter(r[1] for r in recs), "end line", i)
grp = collections.OrderedDict()
for n, r in enumerate(recs):
    key = (collections.Counter(r[2]).most_common(), r[3], r[4])
    grp.setdefault(repr(key), []).append(n)
for k, v in grp.items():
    print(f"records {v[0]}..{v[-1]} (n={len(v)}): {k}")
print("following:", [L[k].strip() for k in range(i, i+12)])
