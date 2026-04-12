import sys
def xorSer(n):
    Lbit = 1
    while Lbit < n:
        Lbit <<= 1
    if Lbit == n:
        return [-1] * 2
    Lbit >>= 1
    p = [0] * (n+1)
    p[n] = 1
    if n % 2:
        p[n-1] = n
        p[1] = n-1
        for i in range(2, n-1):
            p[i] = i ^ 1
    else:
        r = n - Lbit
        p[1] = r+1
        p[r] = n
        for i in range(2, n):
            if i == r:
                continue
            p[i] = i ^ 1
    return p
def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    it = iter(data)
    tc = int(next(it))
    for _ in range(tc):
        n = int(next(it))
        print(*xorSer(n)[1:n+1])
if __name__ == "__main__":
    main()
    