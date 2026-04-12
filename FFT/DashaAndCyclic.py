import sys
def rotate_right(bits, y, m, mask):
    y %= m
    if y == 0:
        return bits & mask
    return (bits >> y | (bits << (m - y))) & mask

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    it = iter(data)
    
    n = int(next(it))
    m = int(next(it))
    
    T = [next(it) for _ in range(n)]
    
    r = int(next(it))
    c = int(next(it))
    
    P = [next(it) for _ in range(r)]
    
    mask = (1 << m) - 1
    
    G = [[0] * n for _ in range(26)]
    for i in range(n):
        for j in range(m):
            ch = ord(T[i][j]) - ord('a')
            G[ch][i] |= (1 << j)
    
    R = [mask for _ in range(n)]
    for i in range(r):
        for j in range(c):
            if(P[i][j] == '?'):
                continue
            ch = ord(P[i][j]) - ord('a')
            for u in range(n):
                src = (u + i) % n
                R[u] &= rotate_right(G[ch][src], j, m, mask)
    
    out_lines = []
    for i in range(n):
        line = ''.join('1' if ((R[i] >> j) & 1) else '0' for j in range(m))
        out_lines.append(line)
    sys.stdout.write("\n".join(out_lines))
        
if __name__ == '__main__':
    main()
