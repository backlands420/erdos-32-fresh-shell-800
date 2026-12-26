import sys
from ortools.sat.python import cp_model
P,T,H,k=map(int,sys.argv[1:5])
def isp(n): return n>1 and all(n%d for d in range(2,int(n**.5)+1))
lo=3 if P==0 else 4
of=[c for c in range(H+1) if c%2==P]; tg=[m for m in range(lo,T+1) if m%2!=P]
M=cp_model.CpModel(); x={c:M.NewBoolVar(str(c)) for c in of}
for m in tg: M.AddBoolOr([x[c] for c in of if isp(m+c)])
M.Add(sum(x.values())<=k)
S=cp_model.CpSolver(); S.parameters.num_workers=2; S.parameters.max_time_in_seconds=float(sys.argv[5])
r=S.Solve(M); print(P,T,H,k,S.StatusName(r),round(S.WallTime(),1))
