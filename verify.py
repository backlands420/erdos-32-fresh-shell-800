# Standard library only. Checks every witness in table_541_800.json (covers 1..N, offsets in [0, (N-1)/2], size 14) and
# that both exact searches give minE(N) = minO(N) = 7 (UNSAT with 6 offsets, SAT with 7) for every N in 541..800.
import json, re, glob
def isprime(n):
    if n<2: return False
    i=2
    while i*i<=n:
        if n%i==0: return False
        i+=1
    return True
T={int(k):v for k,v in json.load(open('table_541_800.json')).items()}
B={r['N']:r for r in map(json.loads,open('logs/covb_541_800.jsonl'))}
O={}
for f in sorted(glob.glob('logs/own6_*.txt')):
    for l in open(f):
        m=re.match(r'N=(\d+) half=(\w) k=(\d+) (\w+)',l); O[(int(m[1]),m[2],int(m[3]))]=m[4]
for N in range(541,801):
    C=T[N]; H=(N-1)//2
    assert len(set(C))==len(C)==14 and all(0<=c<=H for c in C), N
    assert all(any(isprime(m+c) for c in C) for m in range(1,N+1)), N
    b=B[N]; assert b['minE']==b['minO']==7 and b['logE']['6'] is False and b['logO']['6'] is False, N
    for h in 'EO': assert O[(N,h,6)]=='UNSAT' and O[(N,h,7)]=='SAT', (N,h)
print('witnesses OK; both exact methods give minE = minO = 7, so F(N) = 14 for every N in 541..800')
open('RESULT.txt','w').write(''.join('%d 14\n'%N for N in range(541,801)))
