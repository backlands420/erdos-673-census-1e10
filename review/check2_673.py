# Own check for #673: exact G(n) (Fractions, divisors from factorisation) for all 29 records,
# running maxima over the candidate lists, and the full sum of G and tau up to 10^6.
import sys, os
from fractions import Fraction
def fac(n):
    f={};p=2
    while p*p<=n:
        while n%p==0: f[p]=f.get(p,0)+1; n//=p
        p+=1 if p==2 else 2
    if n>1: f[n]=f.get(n,0)+1
    return f
def divs(n):
    ds=[1]
    for p,e in fac(n).items(): ds=[d*p**k for d in ds for k in range(e+1)]
    return sorted(ds)
def G(n):
    d=divs(n); return sum(Fraction(d[i],d[i+1]) for i in range(len(d)-1)), len(d)
R=[(10810800,463.782583),(14414400,487.497465),(17297280,495.318288),(21621600,559.079834),(32432400,582.685785),(36756720,622.560128),(43243200,654.386886),(61261200,702.043556),(73513440,749.857328),(110270160,781.460563),(122522400,845.339786),(147026880,877.162072),(183783600,940.934701),(245044800,988.644424),(294053760,1004.468152),(367567200,1132.230854),(551350800,1179.833950),(698377680,1259.593718),(735134400,1323.535210),(1102701600,1419.130534),(1396755360,1514.891528),(2095133040,1578.492649),(2205403200,1658.434492),(2327925600,1706.378307),(2793510720,1770.195630),(3491888400,1897.969826),(4655851200,1993.681736),(5587021440,2025.501446),(6983776800,2281.267126)]
d=sys.argv[1]; bad=0; prev=Fraction(432008569,10**6)
for n,g in R:
    x,t=G(n)
    if abs(float(x)-g)>1e-6 or x<=prev: bad+=1; print('BAD',n,float(x))
    prev=x
print('29 records exact, increasing:', 'ok' if not bad else 'BAD')
def cands(f):
    out={}
    for l in open(os.path.join(d,'data',f)):
        if l.startswith('cand'): _,n,g,t=l.split(); out[int(n)]=float(g)
    return out
c9=cands('results_1e9_G_gt_430.txt'); c10=cands('results_1e10_G_gt_1000.txt')
best=432.008569439819440; got=[]
for n in sorted(c9):
    if n>8648640 and c9[n]>best+1e-9: best=c9[n]; got.append(n)
for n in sorted(c10):
    if n>10**9 and c10[n]>best+1e-9: best=c10[n]; got.append(n)
print('records from candidate lists:', 'match' if got==[n for n,_ in R] else got)
N=int(sys.argv[2]); L=[[] for _ in range(N+1)]
for a in range(1,N+1):
    for m in range(a,N+1,a): L[m].append(a)
S=Fraction(0); T=0; Sf=0.0
for n in range(1,N+1):
    ds=L[n]; T+=len(ds)
    S+=sum(Fraction(ds[i],ds[i+1]) for i in range(len(ds)-1)) if n<=2000 else 0
    Sf+=sum(ds[i]/ds[i+1] for i in range(len(ds)-1))
print('N',N,'sum G (float) %.6f'%Sf,'sum tau',T)
