"""Build a distinct-key comparison table (markdown) from settings_B.tsv and settings_AB.tsv.
Usage: keytable.py settings_B.tsv settings_AB.tsv"""
import sys, re, collections
def load(p):
    rows = [l.rstrip('\n').split('\t') for l in open(p, encoding='latin-1')][1:]
    return rows
def fam(k):
    k2 = re.sub(r'\((\d+|ii)\)$', '(n)', k)
    k2 = re.sub(r'^(Ch_D|NAME_A|CHA|BACKCHA)\d+$', r'\1<n>', k2)
    k2 = re.sub(r'^(User color|Scolor|Trans) ?\(?\d+\)?$', r'\1 <n>', k2)
    k2 = re.sub(r'^TrigSlop\(.*\)$', 'TrigSlop(<ch>)', k2)
    k2 = re.sub(r'^TrigWd(\d)([AB])$', r'TrigWd<n>\2', k2)
    k2 = re.sub(r'^v_tshd\d?$', 'v_tshd<n>', k2)
    k2 = re.sub(r'^Rate\d$', 'Rate<n>', k2)
    k2 = re.sub(r'^dso(29|59)', 'dsoXX', k2)
    return k2
def summarize(rows, col):
    d = collections.OrderedDict()
    for r in rows:
        f = fam(r[1])
        e = d.setdefault(f, {'lines': [], 'vals': []})
        e['lines'].append(int(r[0])); e['vals'].append(r[col])
    return d
def fmt(e):
    if not e: return '-', '-'
    L = e['lines']; v = e['vals']
    lines = f"{L[0]}" if len(L) == 1 else f"{L[0]}..{L[-1]} (x{len(L)})"
    c = collections.Counter(v)
    if len(v) == 1: vs = v[0]
    elif len(c) == 1: vs = f"all {v[0]}"
    elif len(v) <= 12: vs = ','.join(v)
    else: vs = '; '.join(f"{k}x{n}" for k, n in c.most_common(5)) + (' ...' if len(c) > 5 else '')
    return lines, vs
B = load(sys.argv[1]); A = load(sys.argv[2])
bd = [summarize(B, i) for i in (3, 4, 5)]
ad = [summarize(A, i) for i in (3, 4)]
keys = list(bd[0].keys()) + [k for k in ad[0] if k not in bd[0]]
print("| key (family) | B line(s) | B Dso29xx.ini | B default.ini | B 0070814 Dso29xx.ini | A&B line(s) | A&B Dso59xx.ini | A&B default.ini |")
print("|---|---|---|---|---|---|---|---|")
for k in keys:
    bl, b0 = fmt(bd[0].get(k)); _, b1 = fmt(bd[1].get(k)); _, b2 = fmt(bd[2].get(k))
    al, a0 = fmt(ad[0].get(k)); _, a1 = fmt(ad[1].get(k))
    esc = lambda s: s.replace('|', '\\|')
    print(f"| `{esc(k)}` | {bl} | {esc(b0)} | {esc(b1)} | {esc(b2)} | {al} | {esc(a0)} | {esc(a1)} |")
