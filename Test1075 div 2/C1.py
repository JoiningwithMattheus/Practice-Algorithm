import sys

def xorSer(n):
    p = [0] * (n+1)
    p[n] = 1
    used = [False] * (n+1)
    used[1] = True
    for i in range (2, n):
        p[i] = i ^ 1
        used[i ^ 1] = True
    
    rem = -1
    for i in range(1, n+1):
        if not used[i]:
            p[1] = i;
            break;
    
    return p

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    it  = iter(data)
    tc = int(next(it))
    for _ in range(tc):
        n = int(next(it))
        print(*xorSer(n)[1:n+1])

if __name__ == "__main__":
    main()    