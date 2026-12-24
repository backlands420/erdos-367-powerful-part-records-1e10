# exact resolution of candidates: reads "k n" lines on stdin
import sys, math
from fractions import Fraction
from sympy import factorint
def B2(m):
    r=1
    for p,a in factorint(m).items():
        if a>=2: r*=p**a
    return r
cache={}
def b2(m):
    if m not in cache: cache[m]=B2(m)
    return cache[m]
cands={}
for line in sys.stdin:
    k,n=map(int,line.split()); cands.setdefault(k,[]).append(n)
for k in sorted(cands):
    best=None; recs=[]
    for n in sorted(cands[k]):
        P=1
        for i in range(k): P*=b2(n+i)
        q=Fraction(P,n*n)
        if best is None or q>best:
            best=q; recs.append((n,P))
    for n,P in recs:
        print(k, n, "%.10g"%(P/(n*n)), "%.6f"%(math.log(P)/math.log(n)), P)
