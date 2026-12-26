import itertools,subprocess,random
def isp(n): return n>1 and all(n%d for d in range(2,int(n**.5)+1))
random.seed(1)
bad=0
for trial in range(60):
    P=random.randint(0,1); T=random.randint(10,90); Hm=random.randint(3,45); k=random.randint(1,4)
    lo=3 if P==0 else 4
    tg=[m for m in range(lo,T+1) if m%2!=P]; of=[c for c in range(Hm+1) if c%2==P]
    ex=any(all(any(isp(m+c) for c in S) for m in tg) for S in itertools.combinations(of,min(k,len(of))))
    out=subprocess.run(['./hs',str(P),str(T),str(Hm),str(k)],capture_output=True,text=True).stdout
    got='UNSAT' not in out
    if got!=ex or 'FAIL' in out: bad+=1; print('MISMATCH',P,T,Hm,k,ex,out)
print('brute trials done, mismatches',bad)
