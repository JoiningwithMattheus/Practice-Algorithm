import math, sys
MOD = 1000000007

def ModPow(a, e, m):
    r = 1
    while e:
        if e & 1:
            r = r * a % m;
        a = a * a % m;
        e >>= 1
    return r

def inv_mod(x):
    return ModPow(x, MOD-2, MOD)

def fft(a, invert):
    n = len(a)
    j = 0
    for i in range(1, n):
        bit = n>>1
        while j & bit:
            j ^= bit
            bit >>= 1
        j ^= bit
        if i < j:
            a[i], a[j] = a[j], a[i]
    
    length = 2
    while (length <= n):
        ang = 2 * math.pi / length * (1 if invert else -1)
        wlen = complex(math.cos(ang), math.sin(ang))
        for i in range(0, n, length):
            w = 1 + 0j
            half = length//2
            for j in range(i, half+i):
                u = a[j]
                v = a[j+half] * w
                a[j] = u + v
                a[j+half] = u-v
                w *= wlen
        length <<= 1
    
    if invert:
        for i in range(n):
            a[i] /= n
    
    
def _convolve(a, b):
    if not a or not b:
        return []
    n = len(a) + len(b) - 1
    sz = 1
    while sz < n:
        sz <<= 1
    fa = [complex(x, 0.0) for x in a] + [0j] * (sz - len(a))
    fb = [complex(x, 0.0) for x in b] + [0j] * (sz - len(b))
    fft(fa, False)
    fft(fb, False)
    for i in range(sz):
        fa[i] *= fb[i]
    fft(fa, True)
    res = [0] * n
    for i in range(n):
        val = fa[i].real
        if val >= 0:
            val = int(val + 0.5)
        else:
            val = int(val - 0.5)
        res[i] = val
    return res

def MUL(a, b):
    if not a or not b:
        return []
    
    n = len(a) + len(b) - 1
    base = 1 << 15
    
    a0 = [x % base for x in a]
    a1 = [x // base for x in a]
    b0 = [x % base for x in b]
    b1 = [x // base for x in b]
    
    c0 = _convolve(a0, b0)
    a01 = [a0[i] + a1[i] for i in range(len(a))]
    b01 = [b0[i] + b1[i] for i in range(len(b))]
    c1 = _convolve(a01, b01)
    c2 = _convolve(a1, b1)
    
    res = [0] * n
    base2 = base * base
    for i in range(n):
        v0 = c0[i] if i < len(c0) else 0
        v1 = c1[i] if i < len(c1) else 0
        v2 = c2[i] if i < len(c2) else 0
        mid = v1 - v0 - v2
        res[i] = (v0 + mid * base + v2 * base2) % MOD
    return res

def poly_inv(A, n):
    B = [inv_mod(A[0])]
    m = 1
    while m < n:
        m2 = min(2*m, n)
        S_len = min(len(A), m2)
        S = [0] * S_len
        for i in range(S_len):
            S[i] = A[i]
        
        T = MUL(B, S)
        T = T[:m2]
        for i in range(m2):
            T[i] = (MOD - T[i]) % MOD
        
        T[0] = (T[0] + 2) % MOD
        Bnew = MUL(B, T)
        Bnew = Bnew[:m2]
        B, Bnew = Bnew, B
        m = m2
    return B[:n]

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    it = iter(data)
    T = int(next(it))
    for _ in range(T):
        n = int(next(it))
        m = int(next(it))
        if m == 1:
            print(n)
            continue
        p = [0] * (n+1)
        invM = inv_mod(m)
        a_pre = 1
        for k in range(1, n+1):
            if k <= m:
                mult = m - (k-1)
                a_k = a_pre * mult % MOD * invM % MOD
                if k < m:
                    p[k] = a_k * k % MOD * invM % MOD
                else:
                    p[k] = a_k
                a_pre = a_k
            else:
                p[k] = 0
            
        A = [0] * (n+1)
        A[0] = 1
        for j in range(1, n+1):
            A[j] = (MOD - p[j]) % MOD
        B = poly_inv(A, n+1)
        sum = 0
        for i in range(n):
            sum = (sum + B[i]) % MOD
        print(sum)
    
if __name__ == "__main__":
    main()
        
    
    
    
        
