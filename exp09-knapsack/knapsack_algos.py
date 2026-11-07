import heapq

def knapsack_dp(w,v,W):
    n=len(w); dp=[[0]*(W+1) for _ in range(n+1)]; cells=0
    for i in range(1,n+1):
        for c in range(W+1):
            cells+=1; dp[i][c]=dp[i-1][c]
            if w[i-1]<=c: dp[i][c]=max(dp[i][c],dp[i-1][c-w[i-1]]+v[i-1])
    chosen=[]; c=W
    for i in range(n,0,-1):
        if dp[i][c]!=dp[i-1][c]: chosen.append(i-1); c-=w[i-1]
    return dp[n][W],sorted(chosen),cells

def knapsack_backtracking(w,v,W):
    n=len(w); best={'value':0,'items':[]}; nodes=[0]
    def solve(i,cw,cv,chosen):
        nodes[0]+=1
        if cv>best['value']: best['value'],best['items']=cv,chosen[:]
        if i==n:return
        if cw+w[i]<=W:
            chosen.append(i); solve(i+1,cw+w[i],cv+v[i],chosen); chosen.pop()
        solve(i+1,cw,cv,chosen)
    solve(0,0,0,[]); return best['value'],sorted(best['items']),nodes[0]

def _fractional_bound(order,w,v,W,level,cw,cv):
    if cw>W:return 0
    b=float(cv); tw=cw
    for k in range(level,len(order)):
        i=order[k]
        if tw+w[i]<=W: tw+=w[i]; b+=v[i]
        else: b+=(W-tw)*v[i]/w[i]; break
    return b

def knapsack_backtracking_bounded(w,v,W):
    n=len(w); order=sorted(range(n),key=lambda i:v[i]/w[i],reverse=True); best={'value':0,'items':[]}; nodes=[0]
    def solve(level,cw,cv,chosen):
        nodes[0]+=1
        if cv>best['value']: best['value'],best['items']=cv,chosen[:]
        if level==n:return
        if _fractional_bound(order,w,v,W,level,cw,cv)<=best['value']:return
        i=order[level]
        if cw+w[i]<=W: solve(level+1,cw+w[i],cv+v[i],chosen+[i])
        solve(level+1,cw,cv,chosen)
    solve(0,0,0,[]); return best['value'],sorted(best['items']),nodes[0]

def knapsack_bnb(w,v,W):
    n=len(w); order=sorted(range(n),key=lambda i:v[i]/w[i],reverse=True)
    ws=[w[i] for i in order]; vs=[v[i] for i in order]
    def bound(level,cw,cv):
        if cw>W:return 0
        b=float(cv); tw=cw; j=level
        while j<n and tw+ws[j]<=W: tw+=ws[j]; b+=vs[j]; j+=1
        if j<n:b+=(W-tw)*vs[j]/ws[j]
        return b
    best=0; best_items=[]; nodes=0; serial=0
    heap=[(-bound(0,0,0),serial,0,0,0,[])]
    while heap:
        neg_b,_,level,cw,cv,chosen=heapq.heappop(heap); nodes+=1
        if -neg_b<=best or level==n:continue
        if cw+ws[level]<=W:
            ncw,ncv,nch=cw+ws[level],cv+vs[level],chosen+[order[level]]
            if ncv>best:best,best_items=ncv,nch
            b=bound(level+1,ncw,ncv)
            if b>best: serial+=1; heapq.heappush(heap,(-b,serial,level+1,ncw,ncv,nch))
        b=bound(level+1,cw,cv)
        if b>best: serial+=1; heapq.heappush(heap,(-b,serial,level+1,cw,cv,chosen))
    return best,sorted(best_items),nodes

def greedy_ratio(w,v,W):
    order=sorted(range(len(w)),key=lambda i:v[i]/w[i],reverse=True); chosen=[]; tw=tv=0
    for i in order:
        if tw+w[i]<=W: chosen.append(i); tw+=w[i]; tv+=v[i]
    return tv,sorted(chosen)

def validate(w,v,W,result):
    value,items,*_=result
    return sum(w[i] for i in items)<=W and sum(v[i] for i in items)==value

if __name__=='__main__':
    w,v,W=[10,20,30],[60,100,120],50
    for f in (knapsack_dp,knapsack_backtracking,knapsack_bnb):
        r=f(w,v,W); assert validate(w,v,W,r); print(f.__name__,r)
