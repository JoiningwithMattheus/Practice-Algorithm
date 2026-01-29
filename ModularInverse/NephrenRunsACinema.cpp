#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 gcd(int64 a, int64 b, int64 &x, int64 &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    int64 x1, y1;
    int64 g = gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

int64 modInv(int64 a, int64 m)
{
    int64 x, y;
    int64 g = gcd((a % m + m) % m, m, x, y);
    if (g != 1)
        return -1;
    return (x % m + m) % m;
}

int64 powmod(int64 a, int64 b, int64 m)
{
    int64 r = 1 % m;
    while (b)
    {
        if (b & 1)
            r = r * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return r;
}

vector<pair<int64, int>> factorize(int64 m)
{
    vector<pair<int64, int>> res;
    for (int p = 2; p * p <= m; p++)
    {
        if (m % p == 0)
        {
            int cnt = 0;
            while (m % p == 0)
            {
                m /= p;
                cnt++;
            }
            res.push_back({p, cnt});
        }
    }
    if (m > 1)
        res.push_back({m, 1});
    return res;
}

struct PrimePower
{
    int64 p;                 // prime
    int64 pk;                // p^a
    int64 a;                 // exponent
    vector<int64> fact_wo_p; // product j mod pk (p∤j)
    vector<int64> exp_p;

    PrimePower(int64 _a, int64 _p, int64 maxn) : a(_a), p(_p)
    {
        pk = p;
        for (int i = 1; i < a; i++)
            pk *= p;

        fact_wo_p.assign(maxn + 1, 1);
        exp_p.assign(maxn + 1, 0);

        for (int t = 1; t <= maxn; t++)
        {
            int j = t;
            int cnt = 0;
            while (j % p == 0)
            {
                j /= p;
                cnt++;
            }
            fact_wo_p[t] = fact_wo_p[t - 1] * j % pk;
            exp_p[t] = exp_p[t - 1] + cnt;
        }
    }
};

int64 binom_mod_prime_power(int64 n, int64 k, PrimePower &PP)
{
    if (k < 0 || k > n)
        return 0;
    int64 p = PP.p;
    int64 pk = PP.pk;
    int64 e = PP.exp_p[n] - PP.exp_p[k] - PP.exp_p[n - k];
    if (e >= PP.a)
        return 0;
    int64 inv = modInv(PP.fact_wo_p[k] * PP.fact_wo_p[n - k] % pk, pk) % pk;
    if (inv == -1)
        return 0;
    int64 res = PP.fact_wo_p[n] % pk * inv % pk;
    int64 p_pow_e = 1; // e = 0
    for (int i = 0; i < e; i++)
        p_pow_e = p_pow_e * p % pk;
    res = res * p_pow_e % pk;
    return res;
}

int64 CRT(vector<int64> &residues, vector<int64> &moduli)
{
    int64 M = 1;
    int m = residues.size();
    for (int i = 0; i < m; i++)
    {
        M *= moduli[i];
    }
    int64 x = 0;
    for (int i = 0; i < m; i++)
    {
        int64 r = residues[i];
        int64 mi = M / moduli[i];
        int64 inv = modInv(mi, moduli[i]);
        x = (x + r * mi % M * inv) % M;
    }
    return x;
}

struct Binom_mod_comp
{
    int64 M;
    vector<PrimePower> pps;
    vector<int64> moduli;

    Binom_mod_comp(int64 n, int64 mod) : M(mod)
    {
        auto fac = factorize(M);
        for (auto &pr : fac)
        {
            int64 p = pr.first;
            int a = pr.second;
            pps.push_back(PrimePower(a, p, n));
            moduli.push_back(pps.back().pk);
        }
    }
    int64 C(int64 n, int64 k)
    {
        if (k < 0 || k > n)
            return 0;
        int m = pps.size();
        vector<int64> residues(m), mods(m);
        for (int i = 0; i < m; i++)
        {
            residues[i] = binom_mod_prime_power(n, k, pps[i]);
            mods[i] = pps[i].pk;
        }
        if (m == 0)
            return 0;
        int64 res = (CRT(residues, mods) % M + M) % M;
        return res;
    }
};

int64 valid_path_y0_mod(int64 n, int64 y0, Binom_mod_comp &B)
{
    if ((n - y0) % 2 != 0)
        return 0;
    int64 ind1 = (n - y0) / 2;
    int64 ind2 = (n + y0 + 2) / 2;
    int64 a = B.C(n, ind1);
    int64 b = B.C(n, ind2);
    int64 diff = (a - b) % B.M;
    if (diff < 0)
        diff += B.M;
    return diff;
}

int64 valid_path_range_mod(int64 n, int64 l, int64 r, Binom_mod_comp &B)
{
    if ((n - l) % 2 != 0)
        l++;
    if ((n - r) % 2 != 0)
        r--;
    if (l > r)
        return 0;
    int64 ind1 = (n - l) / 2;
    int64 ind2 = (n + r + 2) / 2;
    int64 a = B.C(n, ind1);
    int64 b = B.C(n, ind2);
    int64 diff = (a - b) % B.M;
    if (diff < 0)
        diff += B.M;
    return diff;
}

int64 with_vip(int64 n, int64 i, Binom_mod_comp &B)
{
    return B.C(n, i) % B.M;
}

int main()
{
    int n, l, r;
    int64 p;
    cin >> n >> p >> l >> r;
    Binom_mod_comp B(n, p);
    int64 ans = 0;
    for (int i = 0; i <= n; i++) // all are vips
    {
        int64 ways_wo_vips = valid_path_range_mod(n - i, l, r, B);
        ans = (ans + ways_wo_vips * with_vip(n, i, B) % p) % p;
    }
    cout << ans;
}

// 13 143 6 11