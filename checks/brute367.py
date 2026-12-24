# Brute force for Erdos #367: exact records of Q_k(n) = prod_{i<k} B_2(n+i) / n^2, k=2..8, n in [2, X].
import sys
from fractions import Fraction
X=int(sys.argv[1]); KM=8; M=X+KM
spf=list(range(M+1))
for i in range(2,int(M**.5)+1):
    if spf[i]==i:
        for j in range(i*i,M+1,i):
            if spf[j]==j: spf[j]=i
def B2(m):
    r=1
    while m>1:
        p=spf[m]; a=0
        while m%p==0: m//=p; a+=1
        if a>=2: r*=p**a
    return r
b=[0,1]+[B2(m) for m in range(2,M+1)]
for k in range(2,KM+1):
    best=None
    for n in range(2,X+1):
        pr=1
        for i in range(k): pr*=b[n+i]
        q=Fraction(pr,n*n)
        if best is None or q>best:
            best=q; print(k,n,"%.12f"%float(q))
