import sys

MOD = 998244353
G = 3

def BinPow(a, e):
    r = 1
    while(e):
        if(e & 1):
            r = r * a % MOD
        a = a * a % MOD
        e >>= 1
    return r

def ntt(a, invert):
    n = len(a)
    lg = 1
    while(1 << lg) < n:
        lg += 1 # lg not sz
    rev = [0] * n
    for i in range(n):
        rev[i] = (rev[i>>1] >> 1) | ((i & 1) << (lg - 1)) # << not &
        if i < rev[i]:
            a[i], a[rev[i]] = a[rev[i]], a[i]
            
    length = 2 # be careful with len and length in Py naming
    while length <= n:
        wlen = BinPow(G, (MOD-1)//length) # if / -> float
        if invert:
            wlen = BinPow(wlen, MOD-2)
        for i in range(0, n, length):
            w = 1
            half = length//2
            for j in range(i, i+half):
                u = a[j]
                v = a[j+half] * w % MOD
                a[j] = (u + v) % MOD
                a[j+half] = (u-v+MOD)% MOD
                w = w * wlen % MOD
        length <<= 1
    
    if invert:
        inv_n = BinPow(n, MOD-2) #DONT / n
        for i in range(n):
            a[i] = a[i] * inv_n % MOD

def MUL(a, b):
    n = len(a) + len(b) - 1
    sz = 1
    while(sz < n):
        sz <<= 1
    fa = a + [0] * (sz - len(a))
    fb = b + [0] * (sz - len(b))
    ntt(fa, False)
    ntt(fb, False)
    for i in range(sz):
        fa[i] = fa[i] * fb[i] % MOD
    ntt(fa, True)
    result = [fa[i] for i in range(n)]
    return result;

def main():
    s = sys.stdin.read().strip()
    if not s:
        return
    n = len(s)
    A = [0] * n
    B = [0] * n
    for i, ch in enumerate(s):
        if ch == 'A':
            A[i] = 1
        else:
            B[i] = 1
    A = A[::-1] # reversed(A) returns an iterator, not modify anything
    conv = MUL(A, B)
    for k in range(1, n):
        print(conv[n-k-1])
        
if __name__ == "__main__":
    main()
    
    
