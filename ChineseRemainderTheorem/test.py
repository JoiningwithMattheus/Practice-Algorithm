# debug_nice_seq.py
# Usage: python3 debug_nice_seq.py < input.txt
import sys
from math import gcd

MOD = 10**9+7

def egcd(a,b):
    if b==0:
        return abs(a), 1 if a>=0 else -1, 0
    g,x1,y1 = egcd(b, a % b)
    x = y1
    y = x1 - (a//b)*y1
    return g,x,y

def mod_inv(a,m):
    a %= m
    g,x,y = egcd(a,m)
    if g != 1:
        return None
    return x % m

def crt_pair(r1,m1,r2,m2):
    r1 %= m1; r2 %= m2
    g = gcd(m1,m2)
    if ((r2 - r1) % g + g) % g != 0:
        return None,None
    m1p = m1//g; m2p = m2//g
    rhs = (r2 - r1)//g % m2p
    inv = mod_inv(m1p % m2p, m2p)
    if inv is None: return None,None
    t = (rhs * inv) % m2p
    R = (r1 + m1 * t) % (m1 * m2p)
    M = m1 * m2p
    return R, M

def debug_run(n, a, limit_print=300):
    divisors = [[] for _ in range(n+1)]
    for d in range(1, n+1):
        for m in range(d, n+1, d):
            divisors[m].append(d)

    ans = 1
    for m in range(1, n+1):
        # collect fixed divisors
        fixed_divs = [(d, a[d]) for d in divisors[m] if a[d] != -1]
        # collect fixed multiples (j = m,2m,...)
        fixed_mults = []
        j = m
        while j <= n:
            if a[j] != -1:
                fixed_mults.append((j, a[j] % m))
            j += m

        # merge divisor constraints via CRT
        have = False
        cur_r = 0
        cur_mod = 1
        ok = True
        for d, val in fixed_divs:
            r2 = val % d
            if not have:
                cur_r = r2; cur_mod = d; have = True
            else:
                rnew, mnew = crt_pair(cur_r, cur_mod, r2, d)
                if mnew is None:
                    print("INCONSISTENT at m", m, "when merging divisor", d, 
                          "fixed_divs=", fixed_divs, "fixed_mults=", fixed_mults)
                    return None
                cur_r, cur_mod = rnew, mnew

        # check multiple constraints (they all are mod m)
        if fixed_mults:
            # all residues mod m must agree
            mult_r = fixed_mults[0][1]
            for (jj, rr) in fixed_mults[1:]:
                if rr != mult_r:
                    print("INCONSISTENT multiples for m", m, "multiples=", fixed_mults)
                    return None
            # merge mult_r (mod m) into cur
            if not have:
                cur_r = mult_r; cur_mod = m; have = True
            else:
                rnew, mnew = crt_pair(cur_r, cur_mod, mult_r, m)
                if mnew is None:
                    print("INCONSISTENT merge divisor vs multiples at m", m,
                          "cur=", (cur_r, cur_mod), "mult_r=", mult_r)
                    return None
                cur_r, cur_mod = rnew, mnew

        # compute ways
        if a[m] != -1:
            ways = 1
            # verify given value is consistent
            if have:
                if ((a[m] - cur_r) % cur_mod + cur_mod) % cur_mod != 0:
                    print("INCONSISTENT given value at m", m, "a[m]=", a[m],
                          "cur=", (cur_r,cur_mod),"fixed_divs=", fixed_divs, "fixed_mults=", fixed_mults)
                    return None
        else:
            if not have:
                ways = m
            else:
                if m % cur_mod != 0:
                    print("ERROR cur_mod does not divide m at m", m, "cur_mod", cur_mod,
                          "fixed_divs=", fixed_divs, "fixed_mults=", fixed_mults)
                    return None
                ways = m // cur_mod
            ans = (ans * (ways % MOD)) % MOD

        if m <= limit_print:
            print(f"m={m:3d} fixed_divs={fixed_divs} fixed_mults={fixed_mults} -> cur=({cur_r},{cur_mod}) have={have} ways={ways} ans={ans}")
    print("FINAL ans:", ans)
    return ans

def read_input():
    data = sys.stdin.read().strip().split()
    if not data: 
        print("no input"); sys.exit(1)
    it = iter(data)
    n = int(next(it))
    a = [-1]*(n+1)
    for i in range(1, n+1):
        try:
            a[i] = int(next(it))
        except StopIteration:
            a[i] = -1
    return n,a

if __name__ == "__main__":
    n,a = read_input()
    debug_run(n,a, limit_print=300)
