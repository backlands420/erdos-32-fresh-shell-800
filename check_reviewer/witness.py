# Independent witness check (Miller-Rabin-free: simple sieve + cross-check by trial division)
import json,sys
L=2000
s=bytearray([1])*(L+1); s[0]=s[1]=0
for i in range(2,int(L**.5)+1):
    if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
def td(n): return n>1 and all(n%d for d in range(2,int(n**.5)+1))
assert all(bool(s[n])==td(n) for n in range(L+1))
T=json.load(open(sys.argv[1]))
assert sorted(map(int,T))==list(range(541,801)), "keys"
bad=0
for k,C in T.items():
    N=int(k);H=(N-1)//2
    ok = len(C)==14 and len(set(C))==14 and all(isinstance(c,int) and 0<=c<=H for c in C) \
         and all(any(s[m+c] for c in C) for m in range(1,N+1))
    if not ok: bad+=1; print("BAD",N,C)
print("witnesses checked",len(T),"bad",bad)
