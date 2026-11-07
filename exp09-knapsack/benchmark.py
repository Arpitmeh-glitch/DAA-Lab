import csv,random,time,tracemalloc,os
import matplotlib.pyplot as plt
from knapsack_algos import knapsack_dp,knapsack_backtracking,knapsack_bnb
OUT='outputs'; os.makedirs(OUT,exist_ok=True)
def measure(f,w,v,W,repeats=3):
    times=[]; peak=0; last=None
    for _ in range(repeats):
        tracemalloc.start(); t=time.perf_counter(); last=f(w,v,W); times.append((time.perf_counter()-t)*1000); _,p=tracemalloc.get_traced_memory(); tracemalloc.stop(); peak=max(peak,p/1024)
    return last[0],last[2],sum(times)/len(times),peak
rows=[]
def record(exp,xlabel,x,w,v,W,allow_bt=True):
    for name,f in [('DP',knapsack_dp),('Backtracking',knapsack_backtracking),('Branch and Bound',knapsack_bnb)]:
        if name=='Backtracking' and not allow_bt: continue
        val,work,ms,kb=measure(f,w,v,W); rows.append([exp,xlabel,x,W,name,val,work,ms,kb])
# A
for n in range(10,31,4):
    r=random.Random(1); w=[r.randint(1,50) for _ in range(n)]; v=[r.randint(1,100) for _ in range(n)]; W=sum(w)//2
    record('A','n',n,w,v,W,allow_bt=n<=22)
# B: base instance, scale weights and W
r=random.Random(2); basew=[r.randint(1,12) for _ in range(20)]; v=[r.randint(1,100) for _ in range(20)]
for s in [1,10,100,1000]:
    w=[x*s for x in basew]; W=sum(w)//2; record('B','scale',s,w,v,W,allow_bt=False)
# C
r=random.Random(3); w=[r.randint(1,50) for _ in range(20)]
sets=[('uncorrelated',[r.randint(1,100) for _ in range(20)]),('strongly_correlated',[x+20 for x in w]),('nearly_same_ratio',[2*x+r.randint(-2,2) for x in w])]
for typ,vv in sets: record('C','structure',typ,w,vv,sum(w)//2,allow_bt=False)
with open(os.path.join(OUT,'benchmark_results.csv'),'w',newline='') as f:
    cw=csv.writer(f); cw.writerow(['experiment','parameter','x','W','algorithm','optimal_value','nodes_or_cells','time_ms','peak_kb']); cw.writerows(rows)

def plot(exp,metric,ylabel,filename,log=False):
    sub=[r for r in rows if r[0]==exp]; algs=sorted(set(r[4] for r in sub))
    plt.figure(figsize=(8,5))
    for alg in algs:
        a=[r for r in sub if r[4]==alg]; xs=[r[2] for r in a]; ys=[r[7] if metric=='time' else r[6] for r in a]; plt.plot(xs,ys,marker='o',label=alg)
    if log: plt.yscale('log')
    plt.xlabel(sub[0][1]); plt.ylabel(ylabel); plt.title('Experiment '+exp); plt.legend(); plt.tight_layout(); plt.savefig(os.path.join(OUT,filename),dpi=180); plt.close()
plot('A','time','Average running time (ms)','A_time.png',True); plot('A','work','Nodes / cells','A_work.png')
plot('B','time','Average running time (ms)','B_time.png',True); plot('B','work','Nodes / cells','B_work.png')
plot('C','time','Average running time (ms)','C_time.png',True); plot('C','work','Nodes / cells','C_work.png')
print('Saved CSV and 6 graphs in outputs/')
