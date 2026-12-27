from fractions import Fraction
def divs(n):
    ds=[];i=1
    while i*i<=n:
        if n%i==0:
            ds.append(i)
            if i*i!=n: ds.append(n//i)
        i+=1
    return sorted(ds)
def G(n):
    d=divs(n); return sum(Fraction(d[i],d[i+1]) for i in range(len(d)-1))
c={}
for l in open('out1e9.txt'):
    if l.startswith('cand'):
        _,n,g,t=l.split(); c[int(n)]=(float(g),int(t))
recs=[10810800,14414400,17297280,21621600,32432400,36756720,43243200,61261200,73513440,110270160,122522400,147026880,183783600,245044800,294053760,367567200,551350800,698377680,735134400]
ok=True;prev=Fraction(0)
for n in recs:
    g=G(n)
    if abs(float(g)-c[n][0])>1e-9 or len(divs(n))!=c[n][1] or g<=prev: ok=False; print('BAD',n)
    prev=g
print('records exact ok',ok)
for n in sorted(c,key=lambda x:-c[x][0])[:64]:
    if abs(float(G(n))-c[n][0])>1e-9: print('BAD top',n)
print('top64 ok')
