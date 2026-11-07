import random
from knapsack_algos import *
print('TASK 1 - VALIDATION')
for w,v,W in [([10,20,30],[60,100,120],50),([2,3,4,5],[3,4,5,6],8)]:
    print('\nInstance:',w,v,'W=',W)
    for f in (knapsack_dp,knapsack_backtracking,knapsack_bnb):
        r=f(w,v,W); assert validate(w,v,W,r); print(f.__name__,r,'VALID')
print('\nTASK 2 - GREEDY')
for name,w,v,W in [('Greedy optimal',[10,20],[60,100],30),('Greedy fails',[10,20,30],[60,100,120],50)]:
    opt=knapsack_dp(w,v,W)[0]; gv,gi=greedy_ratio(w,v,W); gap=100*(opt-gv)/opt
    print(name,': greedy=',gv,'optimal=',opt,'gap=%.2f%%'%gap,'items=',gi)
r=random.Random(7); gaps=[]
for k in range(20):
    w=[r.randint(1,50) for _ in range(15)]; v=[r.randint(1,100) for _ in range(15)]; W=sum(w)//2
    opt=knapsack_dp(w,v,W)[0]; gv,_=greedy_ratio(w,v,W); gaps.append(100*(opt-gv)/opt)
print('Average greedy gap over 20 random instances: %.2f%%'%(sum(gaps)/len(gaps)))
print('\nTASK 3 - NODE COMPARISON')
for n in [10,14,18,22]:
    r=random.Random(1); w=[r.randint(1,50) for _ in range(n)]; v=[r.randint(1,100) for _ in range(n)]; W=sum(w)//2
    a=knapsack_backtracking(w,v,W); b=knapsack_backtracking_bounded(w,v,W); c=knapsack_bnb(w,v,W)
    assert a[0]==b[0]==c[0]
    print('n=%2d basic=%8d bounded=%8d BnB=%8d optimal=%d'%(n,a[2],b[2],c[2],a[0]))
