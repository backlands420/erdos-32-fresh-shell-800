# usage: drive.py N0 N1 step offset out.jsonl ; minE/minO for each N with covb (exact DFS), union witness, F if exact
import sys, json, subprocess, time, os
N0,N1,st,off,out=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4]),sys.argv[5]
done=set()
if os.path.exists(out): done={json.loads(l)['N'] for l in open(out)}
def isp(n):
    if n<2: return False
    i=2
    while i*i<=n:
        if n%i==0: return False
        i+=1
    return True
def cov(N,h,k):
    r=subprocess.run(['./covb',str(N),h,str(k)],capture_output=True,text=True,timeout=3600).stdout
    if ' SAT ' in r: return True,[int(x) for x in r.split('sol=')[1].split('nodes=')[0].split()]
    assert 'UNSAT' in r, r
    return False,None
def mn(N,h,g):
    log={}
    k=g
    s,w=cov(N,h,k); log[k]=s
    if s:
        while k>1:
            s2,w2=cov(N,h,k-1); log[k-1]=s2
            if not s2: break
            k-=1; w=w2
        return k,w,log
    while True:
        k+=1; s,w=cov(N,h,k); log[k]=s
        if s: return k,w,log
gE=gO=7
for N in range(N0+off,N1+1,st):
    if N in done: continue
    t=time.time(); H=(N-1)//2
    kE,wE,lE=mn(N,'E',gE); kO,wO,lO=mn(N,'O',gO)
    C=sorted(set(wE+wO)); ok=lambda C: all(any(isp(m+c) for c in C) for m in range(1,N+1))
    patched=False
    if not ok(C):
        patched=True
        for x in range(H+1):
            if ok(C+[x]): C=sorted(C+[x]); break
    assert ok(C) and all(0<=c<=H for c in C)
    lb=kE+kO
    rec=dict(N=N,minE=kE,minO=kO,lb=lb,ub=len(C),F=len(C) if len(C)==lb else None,C=C,patched=patched,logE=lE,logO=lO,sec=round(time.time()-t,1))
    open(out,'a').write(json.dumps(rec)+'\n')
