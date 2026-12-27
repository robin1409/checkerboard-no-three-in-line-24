"""Exact, standard-library checks. Run with Python 3.9+ and assertions on."""
from collections import Counter
from functools import lru_cache
from itertools import combinations, product
from pathlib import Path
import argparse

if not __debug__:
    raise RuntimeError("Enable assertions")

# Max Cohen, construction_p0_36.json, release v1.1.0, sorted.
points = [(0,14),(1,11),(1,15),(2,4),(2,20),(3,7),
          (3,13),(4,0),(4,4),(5,17),(5,21),(6,2),
          (6,18),(7,23),(9,1),(10,2),(10,18),(13,15),
          (14,22),(15,3),(15,21),(16,10),(16,22),(17,1),
          (17,3),(18,6),(19,19),(19,23),(20,0),(20,14),
          (21,11),(21,19),(22,12),(22,20),(23,7),(23,9)]
cells = [(x,y) for x,y in product(range(24),repeat=2) if (x+y)%2==0]
U, V = range(-23,24,2), range(-22,23,2)
edges = ['2222','1222','0222','1122','1212','1221']
square = list(product(range(-3,4),repeat=2))

def a(i):
    t = max(0,8-i,i-15)
    return t*(t+2)

def d(j):
    n = abs(j)
    return (234+27*(n%2)+10*max(0,n-9)+6*(n==9)-n*n)//2

def cost(i,j):
    return a(i)+a(j)+d(i+j-23)+d(i-j)-213

def basic():
    assert len(set(points))==len(points)==36 and set(points)<=set(cells)
    n = 0
    for (x,y),(u,v),(s,t) in combinations(points,3):
        assert (u-x)*(t-y)!=(v-y)*(s-x)
        n += 1
    assert n==7140
    assert [d(j) for j in range(30)]==[117,130,115,126,109,118,99,106,85,93,
        72,80,60,66,44,48,24,26,0,0,-28,-30,-60,-64,-96,-102,-136,-144,-180,-190]
    assert sum(map(a,range(24)))==552 and a(0)==a(23)==80
    assert [2*sum(max(d(i),0) for i in J) for J in [U,V]]==[3172,2666]
    assert 4*552+3172+2666-37*213==165 and cost(20,12)==0
    for i,j in product(range(-70,94),repeat=2):
        r,s = sorted([abs(2*i-23),abs(2*j-23)],reverse=True)
        p,q = (r+s)//2,(r-s)//2
        e = lambda w: -3 if w==1 else int(w==5)
        z = 5*(max(0,9-p)+max(0,q-9))+3*((p==9)+(q==9))+e(r)+e(s)
        assert cost(i,j)==z>=0
    print("Cohen witness: 36 points, 7140 nonzero determinants")
    print("Prices and identity checked on [-70,93]^2")

def words(J):
    """Combine two halves. Bound the total price by the best remaining slots."""
    total = 2*sum(max(0,d(i)) for i in J)
    cap = lambda i: 1 if abs(i)==23 else 2
    def part(L,R):
        available = [sorted((d(i) for i in L[j:]+R for _ in range(cap(i))),
                            reverse=True) for j in range(len(L)+1)]
        def gen(w,n,p):
            j = len(w)
            if (n>37 or n+len(available[j])<37
                or p+sum(available[j][:37-n])<total-165):
                return
            if j==len(L):
                yield w,n,p
                return
            for k in range(cap(L[j])+1):
                yield from gen(w+str(k),n+k,p+k*d(L[j]))
        return gen('',0,0)
    A,B = list(J[:len(J)//2]),list(J[len(J)//2:])
    halves = [[] for _ in range(38)]
    for w,n,t in part(A,B):
        halves[37-n].append((w,t))
    result = {}
    for v,n,s in part(B,A):
        for w,t in halves[n]:
            if t+s>=total-165:
                assert w+v not in result
                result[w+v] = total-t-s
    return result

@lru_cache(None)
def diagonal(w,r):
    J = U if len(w)==24 else V
    return {i:sum(int(c)*d(j+i) for j,c in zip(J,w)) for i in range(-2*r,2*r+1)}

@lru_cache(None)
def axis(b,r):
    return {i:sum(int(c)*a(j+i) for j,c in enumerate(b[0]+'2'*22+b[1]))
            for i in range(-r,r+1)}

def inputs():
    S,T = words(U),words(V)
    assert (len(S),len(T))==(1084,1037)
    print("Diagonal words:",len(S),len(T))
    for u,x in S.items():
        for v,y in T.items():
            if x+y>165:
                continue
            for b in edges:
                if b=='2222' and (u>u[::-1] or v>v[::-1]):
                    continue
                z = 165-x-y-80*(8-sum(map(int,b)))
                if z>=0:
                    yield b,u,v,z

def budgets(b,u,v,r):
    X,Y = axis(b[:2],r),axis(b[2:],r)
    F,G = diagonal(u,r),diagonal(v,r)
    return {(h,k):x+y+F[h+k]+G[h-k]-37*213 for h,x in X.items() for k,y in Y.items()}

def cases():
    bins = [Counter() for _ in range(4)]
    result = {}
    for b,u,v,z in inputs():
        B = budgets(b,u,v,3)
        assert B[0,0]==z
        radius = min((max(abs(h),abs(k)) for (h,k),t in B.items() if t<0),default=4)
        for j in range(radius):
            bins[j][b] += 1
        if radius==4:
            assert (b,u,v) not in result
            result[b,u,v] = min(B.values())
    counts = [[c[b] for b in edges] for c in bins]
    assert counts==[[5495,656,4,4,4,4],[1824,179,1,0,0,0],[1690,169,1,0,0,0],[1688,169,1,0,0,0]]
    print("Radius",*edges,"total")
    for j,c in enumerate(counts):
        print(j,*c,sum(c))
    return result

def verify(path):
    basic()
    expected = cases()
    totals = Counter()
    for i,line in enumerate(path.read_text(encoding="ascii").splitlines()):
        num,b,u,v,t,hit,n = line.split()
        assert int(num)==i and hit=='0' and int(n)>0 and expected.pop((b,u,v))==int(t)
        totals[b] += int(n)
    assert not expected and totals=={'2222':86001150581,'1222':4196024905,'0222':3487420}
    print("All 1858 inputs and budgets match. Recorded nodes:",sum(totals.values()))
    print("Run the C search to verify the exclusions.")

if __name__=="__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file",type=Path,nargs="?",default=Path("results.txt"))
    verify(parser.parse_args().file)
