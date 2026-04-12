import math
import sys

def ceil_pow2(x):
    p = 1
    while p < x:
        p <<= 1
    return p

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
    while length <= n:
        ang = 2*math.pi /length * (1 if invert else -1)
        wlen = complex(math.cos(ang), math.sin(ang))
        for i in range(0, n, length):
            w = 1 + 0j
            half = length//2
            for j in range(i, i+half):
                u = a[j]
                v = a[j+half] * w
                a[j] = u + v
                a[j + half] = u - v
                w *= wlen
        length <<= 1
        
    if invert:
        for i in range(n):
            a[i] /= n
    
def multi_poly(a, b):
    if not a or not b:
        return []
    
    res_size = len(a) + len(b) - 1
    n = ceil_pow2(res_size)
    
    fa = [complex(x, 0) for x in a] + [0] * (n - len(a))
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
    it = iter(data)
    T = int(next(it))
    outlines = []
    for tc in range(T):
        deg = int(next(it))
        deg+=1
        A = [int(next(it)) for _ in range(deg)]
        B = [int(next(it)) for _ in range(deg)]
        result = multi_poly(A, B)
        outlines.append(" ".join(map(str, result)))
    sys.stdout.write("\n".join(outlines))   

if __name__ == "__main__":
    main()