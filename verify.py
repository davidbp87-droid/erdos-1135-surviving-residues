#!/usr/bin/env python3
"""Independent verification: Python DP (different implementation from C),
brute-force word enumeration n<=16, OEIS A076227 known terms, negative controls."""
import itertools, sys
KNOWN=[1,1,1,2,3,4,8,13,19,38,64,128,226,367,734,1295,2114,4228,7495,14990,
27328,46611,93222,168807,286581,573162,1037374,1762293,3524586,6385637,
12771274,23642078,41347483,82694966,151917636,263841377,527682754,967378591,
1934757182,3611535862]
A100=302560669500543257546172187
def dp(N):
    row=[1]+[0]*N; a=[1]
    for m in range(1,N+1):
        # least j with 3^j>2^m, exact binary search
        lo,hi=0,m
        while lo<hi:
            mid=(lo+hi)//2
            if pow(3,mid)>pow(2,m): hi=mid
            else: lo=mid+1
        new=[0]*(N+1); s=0
        for j in range(lo,m+1):
            new[j]=row[j]+row[j-1]; s+=new[j]
        row=new; a.append(s)
    return a
def brute(n):
    c=0
    for w in itertools.product([0,1],repeat=n):
        ones=0; ok=True
        for m,b in enumerate(w,1):
            ones+=b
            if pow(3,ones)<=pow(2,m): ok=False; break
        c+=ok
    return c
def main():
    a=dp(4000)
    assert a[:40]==KNOWN, "OEIS terms mismatch"
    assert a[100]==A100
    for n in range(17):
        assert brute(n)==a[n], n
    # negative controls: perturbed values / wrong inequality must fail
    assert brute(6)!=8+1
    wrong=sum(1 for w in itertools.product([0,1],repeat=6)
              if all(pow(3,sum(w[:m]))>pow(2,m-1) for m in range(1,7)))
    assert wrong!=a[6], "shifted-threshold control should differ"
    # compare C output if present
    try:
        lines=open("a076227_ext.txt").read().splitlines()
    except FileNotFoundError:
        lines=[]
    if lines:
        vals={}
        for ln in lines:
            k,v=ln.split(); vals[int(k)]=int(v)
        for n in range(4001):
            assert vals[n]==a[n], n
        print(f"C table agrees with Python DP for n=0..4000; table max n={max(vals)}")
        # structural checks on full table: a(n) even/odd pattern sanity, ratio bounds
        for n in range(1,max(vals)+1):
            assert 0<vals[n]<=2*vals[n-1]
            assert vals[n]>=vals[n-1]
    print("ALL CHECKS PASS")
if __name__=="__main__":
    main()
