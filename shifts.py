"""Optional translation audit for the review note. No search logs are used."""
from collections import Counter
from pathlib import Path
import runpy

if not __debug__:
    raise RuntimeError("Enable assertions")
here = Path(__file__)
name = here.with_name("check.py" if here.name=="shifts.py"
                      else here.name.replace("-Shifts.py","-Check.py"))
check = runpy.run_path(str(name))
a,cost,cells = (check[k] for k in ("a","cost","cells"))
square = set(check["square"])

def prices(h,k):
    return ([cost(x+h,y+k) for x,y in cells]+
            [a(i+j) for j in (h,k) for i in range(1,23)])

def masks(h,k):
    """Bit j is set at index B precisely when the j-th price exceeds B."""
    w = prices(h,k)
    assert min(w)>=0 and len(w)==332
    m = [0]*(1+max(w))
    for j,t in enumerate(w):
        m[t] |= 1<<j
    for i in range(len(m)-1,0,-1):
        m[i-1] |= m[i]
    return m[1:]+[0]

def audit():
    H = 70
    small = range(-7,8)
    flags = {(h,k):masks(h,k) for h in small for k in small}
    # Each outer shell has an elementary upper bound on all 332 charges.
    rings = {t:[(h,k) for h in range(-t,t+1) for k in (-t,t)] +
               [(h,k) for h in (-t,t) for k in range(1-t,t)] for t in range(8,H+1)}
    assert len(flags)+sum(map(len,rings.values()))==(2*H+1)**2
    assert all(len(L)==8*t and a(22+t)>max(165,45+5*(t+2)+8) for t,L in rings.items())
    outer = {t:10**9 for t in rings}
    negative = set()
    forced = set()
    stats = Counter()
    saved = []
    for b,u,v,z in check['inputs']():
        X,Y = (check['axis'](s,H) for s in (b[:2],b[2:]))
        F,G = (check['diagonal'](s,H) for s in (u,v))
        B = {(h,k):X[h]+Y[k]+F[h+k]+G[h-k]-37*213 for h,k in flags}
        assert B[0,0]==z
        bad = frozenset(s for s in B if B[s]<0)
        if bad:
            stats['rejected'] += 1
            assert bad & square
        else:
            stats['survivors'] += 1
            best = min(B,key=lambda s:(B[s],s))
            assert best in square and min(B[s] for s in B if s not in square)>B[best]
            forced.add(best)
            values = {s:m[min(B[s],len(m)-1)] for s,m in flags.items()}
            union = repeated = 0
            for mask in values.values():
                repeated |= union & mask
                union |= mask
            forced.update(s for s,m in values.items() if m & ~repeated)
            saved.append((union,{s:values[s] for s in square}))
        for t,L in rings.items():
            low = min(X[h]+Y[k]+F[h+k]+G[h-k]-37*213 for h,k in L)
            if t==H:
                assert low>=0
            if bad:
                if low<0:
                    bad = bad.union((h,k) for h,k in L if X[h]+Y[k]+F[h+k]+G[h-k]-37*213<0)
            else:
                assert low>a(22+t), (b,u,v,t,low)
                outer[t] = min(outer[t],low-a(22+t))
        if bad:
            negative.add(bad)
    assert stats=={'rejected':4309,'survivors':1858}
    # 16 singleton sets, plus three disjoint sets disjoint from all singletons.
    singles = {next(iter(f)) for f in negative if len(f)==1}
    rest = {f for f in negative if f.isdisjoint(singles)}
    assert len(singles)==16 and len(rest)==4
    disjoint = [(1,-2),(-2,-1),(-1,2)]
    chosen = singles | set(disjoint)
    assert chosen<=square and all(f & chosen for f in negative)
    groups = [next(f for f in rest if s in f) for s in disjoint]
    assert sum(map(len,groups))==len(set.union(*map(set,groups)))
    print("Profiles rejected / retained:",stats['rejected'],stats['survivors'])
    print("Forced by singleton negative sets:",sorted(singles))
    for f in sorted(map(sorted,rest)):
        print("Extra negative set:",f)
    print("Minimum test count for rejection alone:",len(chosen))
    print("One choice:",sorted(chosen))
    print("Minimum outer margin over the largest inner-axis price:",min(outer.values()))
    print("Forced for the full initial data:",len(forced),sorted(forced))
    assert forced<=square and chosen<=forced
    for union,values in saved:
        got = 0
        for s in forced:
            got |= values[s]
        assert got==union
    assert len(forced)==31
    print("Minimum budgets, lexicographic minimizers and 332 flags per survivor reproduced.")

if __name__=="__main__":
    audit()
