# helpers: map VA -> UTF-16 string in a VB6 exe
import struct,sys
def load(path):
    d=open(path,'rb').read()
    pe=struct.unpack_from('<I',d,0x3c)[0]
    ns=struct.unpack_from('<H',d,pe+6)[0]; osz=struct.unpack_from('<H',d,pe+20)[0]
    ib=struct.unpack_from('<I',d,pe+24+28)[0]
    secs=[struct.unpack_from('<8sIIII',d,pe+24+osz+40*i) for i in range(ns)]
    def v2f(v):
        for n,vs,va,rs,ra in secs:
            if ib+va<=v<ib+va+max(vs,rs): return v-ib-va+ra
    def ustr(v):
        o=v2f(v)
        if o is None: return None
        e=o
        while e+1<len(d) and (d[e]|d[e+1])!=0: e+=2
        try: return d[o:e].decode('utf-16le')
        except: return None
    return ustr
if __name__=='__main__':
    ustr=load(sys.argv[1])
    for a in sys.argv[2:]: print(a, repr(ustr(int(a,16))))
