import sys

MOD = 100000007

def ceil_pow2(x):
    p = 1
    while p < x:
        p <<= 1
    return p

def fwht(a):
    n = len(a)
    len_ = 1
    while len_ < n:
        step = len_ << 1
        for i in range(0, n, step):
            for j in range(len_):
                u = a[i + j]
                v = a[i + j + len_]
                a[i+j] = u + v
                # if(a[i+j] >= MOD):
                #     a[i+j] -= MOD
                a[i+j+len_] = u - v
                # if(a[i+j+len_] < 0):
                #     a[i+j+len_] += MOD
        len_ <<= 1
                
def mod_pow(a, e):
    r = 1
    a %= MOD
    while e:
        if e & 1:
            r = r * a % MOD
        a = a * a % MOD
        e >>= 1
    return r

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    it = iter(data)
    T = int(next(it))
    for tc in range(1, T+1):
        N = int(next(it))
        M = int(next(it))
        A = [int(next(it)) for _ in range(N)]
        B = [int(next(it)) for _ in range(M)]
        maxv = max(max(A), max(B))
        S = ceil_pow2(maxv + 1)
        cnt = [0] * S
        for x in A:
            cnt[x]+=1
        F = cnt[:]
        fwht(F)
            
        Ghat = [0] * S
        for u in range(S):
            t_minus = (N - F[u])//2
            if t_minus > 0:
                Ghat[u] = 0
            else:
                t_plus = (N + F[u])//2
                Ghat[u] = mod_pow(2, t_plus)
                
        fwht(Ghat)    
        invS = mod_pow(S, MOD-2)
        for i in range(S):
            print(f"Ghat: {Ghat[i]}")
            Ghat[i] = Ghat[i] * invS % MOD
        
        isBad = [False] * S
        for b in B:
            if b < S: isBad[b] = True
        ans = 0
        for x in range(S): 
            if isBad[x]: continue
            ans = (ans + Ghat[x]) % MOD
        print(f"Case {tc}: {ans}");       
        
if __name__ == "__main__":
    main()     