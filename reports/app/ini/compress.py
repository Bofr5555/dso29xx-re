"""Compressed view of a VB6 Print#-style ini: text lines shown verbatim,
runs of >8 numeric lines collapsed with stats. Usage: compress.py file"""
import sys, re
NUM = re.compile(r'^\s*-?\d+(\.\d+)?(E[+-]?\d+)?\s*$')
lines = open(sys.argv[1], 'rb').read().decode('latin-1').split('\r\n')
if lines and lines[-1] == '': lines.pop()
i = 0
out = []
while i < len(lines):
    if NUM.match(lines[i]):
        j = i
        while j < len(lines) and NUM.match(lines[j]): j += 1
        if j - i > 8:
            vals = [float(x) for x in lines[i:j]]
            out.append(f"{i+1}-{j}: NUMRUN n={j-i} min={min(vals):g} max={max(vals):g} first={lines[i].strip()!r}..{lines[j-1].strip()!r}")
        else:
            for k in range(i, j): out.append(f"{k+1}: {lines[k]!r}")
        i = j
    else:
        # collapse runs of identical text lines
        j = i
        while j < len(lines) and lines[j] == lines[i]: j += 1
        if j - i > 3:
            out.append(f"{i+1}-{j}: TEXTRUN x{j-i} {lines[i]!r}")
        else:
            for k in range(i, j): out.append(f"{k+1}: {lines[k]!r}")
        i = j
print("\n".join(out))
