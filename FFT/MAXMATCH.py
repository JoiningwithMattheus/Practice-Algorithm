import sys, math

def ceil_pow2(n):
    p = 1
    while p < n:
        p <<= 1
    return p

def fft(a, invert):
    n = len(a)
    j = 0
    for i in range(1, n):
        bit = n>>1
        while bit & j:
            j ^= bit
            bit >>= 1
        j ^= bit
        if i < j:
            a[i], a[j] = a[j], a[i]
    
    length = 2
    while length <= n:
        ang = 2*math.pi/length * (1 if invert else -1)
        wlen = complex(math.cos(ang), math.sin(ang))
        for i in range(0, n, length):
            w = 1 + 0j
            half = length//2
            for j in range(i, i + half):
                u = a[j]
                v = a[j + half] * w
                a[j] = u + v
                a[j + half] = u - v
                w *= wlen
        length<<=1
        
    if invert:
        for i in range(n):
            a[i] /= n

def multi_poly(a, b):
    if not a or not b:
        return []
    
    res_size = len(a) + len(b) - 1
    n = ceil_pow2(res_size)
    
    fa = [complex(x, 0) for x in a] + [0] * (n- len(a))
    fb = [complex(x, 0) for x in b] + [0] * (n - len(b))
    
    fft(fa, False)
    fft(fb, False)
    
    for i in range(n):
        fa[i] *= fb[i]
        
    fft(fa, True)
    
    result = [round(fa[i].real) for i in range(res_size)]
    return result

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    S = (next(iter(data)))
    sys.stdout.write(f"")
    n = len(S)
    total_conv = [0] * (2 * n - 1)
    for ch in ['a', 'b', 'c']:
        A = [1 if S[i] == ch else 0 for i in range(n)]
        B = A[::-1]
        conv = multi_poly(A, B)
        for i in range(len(conv)):
            total_conv[i] += conv[i]
    
    val = -1
    for i in range(1, n):
        if(val < total_conv[n-1+i]):
            val = total_conv[n-1+i]
    print(f"{val}")
    ans = [i for i in range(1, n) if val == total_conv[n-1+i]]
    print(f"{ans}")

if __name__ == "__main__":
    main()