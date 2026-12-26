# Compare method 1 (covb minima, cov_*.jsonl) with method 2 (own6 at k=6 and k=7, own_*.txt) for 541..800.
import json, glob, re
R={}
for f in glob.glob('cov_*.jsonl'):
    for l in open(f): r=json.loads(l); R[r['N']]=r
O={}
for f in glob.glob('own_*.txt'):
    for l in open(f):
        m=re.match(r'N=(\d+) half=(\w) k=(\d+) (\w+)',l); O[(int(m[1]),m[2],int(m[3]))]=m[4]
bad=[]; n=0
for N in range(541,801):
    r=R[N]
    for h,mk in (('E',r['minE']),('O',r['minO'])):
        a=O.get((N,h,mk-1)); b=O.get((N,h,mk))
        if mk!=7 or a!='UNSAT' or b!='SAT': bad.append((N,h,mk,a,b))
    if r['F']!=14 or r['lb']!=14: bad.append((N,'F',r['F']))
    n+=1
print('N checked',n,'mismatches',len(bad),bad[:5])
