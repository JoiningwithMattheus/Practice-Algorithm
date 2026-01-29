#include <bits/stdc++.h>
using namespace std;
const int M = 1e9 + 7;

long long addM(long long a, long long b)
{
    return (a + b) % M;
}
long long subM(long long a, long long b)
{
    return (a - b + M) % M;
}
long long mulM(long long a, long long b)
{
    return (a * b) % M;
}

long long binpow(long long a, long long b)
{
    long long r = 1 % M;
    while (b)
    {
        if (b & 1)
            r = r * a % M;
        a = a * a % M;
        b >>= 1;
    }
    return r;
}

long long invM(long long a)
{
    return binpow((a + M) % M, M - 2);
}

// build Ring
struct R
{
    long long a, b;
    R() : a(0), b(0) {}
    R(long long aa, long long bb) : a(aa), b(bb) {}
};
inline R addR(const R &a, const R &b)
{
    return {addM(a.a, b.a), addM(a.b, b.b)};
}
inline R mulR(const R &a, const R &b)
{
    return {addM(mulM(a.a, b.a), 5 * mulM(a.b, b.b)), addM(mulM(a.a, b.b), mulM(a.b, b.a))};
}

const R R0 = R{0, 0};
const R R1 = R{1, 0};

long long normR(const R x)
{
    return subM(mulM(x.a, x.a), mulM(5, mulM(x.b, x.b)));
}

R invR(const R x)
{
    long long N = normR(x);
    if (N == 0)
        return R0;
    long long invN = invM(N);
    return R{mulM(invN, x.a), mulM(subM(0, x.b), invN)};
}

// 1 + beta + .. beta^(n-1)
R geom_calc(const R &beta, long long n)
{
    R resS = R0;
    R resP = R1;
    R curP = beta;
    R curS = R1;
    while (n)
    {
        if (n & 1)
        {
            resS = addR(resS, mulR(resP, curS));
            resP = mulR(resP, curP);
        }
        curS = addR(curS, mulR(curP, curS));
        curP = mulR(curP, curP);
        n >>= 1;
    }
    return resS;
}

R powR(R base, long long n)
{
    R r = R1;
    while (n)
    {
        if (n & 1)
            r = mulR(r, base);
        base = mulR(base, base);
        n >>= 1;
    }
    return r;
}

R geom_sum_range(const R &beta, long long l, long long r)
{
    if (r < l)
        return R0;
    long long len = r - l + 1;
    return mulR(geom_calc(beta, len), powR(beta, l));
}

// n <= k;
void precomputeStirlingSigned(std::vector<vector<long long>> &s, int K)
{
    s[0][0] = 1;
    for (int i = 1; i <= K; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            s[i][j] = subM(s[i - 1][j - 1], mulM((i - 1), s[i - 1][j]));
        }
    }
}

int main()
{
    long long k, l, r;
    cin >> k >> l >> r;
    l += 2, r += 2;
    vector<long long> inv(k + 1, 1), fact(k + 1, 1), invfact(k + 1, 1);
    for (int i = 2; i <= k; i++)
    {
        fact[i] = mulM(fact[i - 1], i);
        inv[i] = subM(M, mulM((M / i), inv[M % i]));
        invfact[i] = mulM(invfact[i - 1], inv[i]);
    }

    vector<vector<long long>> s(k + 1, vector<long long>(k + 1));
    precomputeStirlingSigned(s, k);

    // combinatorial
    vector<long long> c(k + 1);
    for (int i = 0; i <= k; i++)
    {
        c[i] = mulM(s[k][i], invfact[k]);
    }

    long long inv2 = invM(2);// if k = 1 -> inv[2] has not been computed yet
    R phi = R(inv2, inv2);
    R psi = R(inv2, subM(0, inv2));
    R sqrt5 = R(0, 1);

    vector<R> pow_sqrt5(k + 1), inv_pow_sqrt5(k + 1);
    pow_sqrt5[0] = R1;
    inv_pow_sqrt5[0] = invR(R1);
    for (int i = 1; i <= k; i++)
    {
        pow_sqrt5[i] = mulR(pow_sqrt5[i - 1], sqrt5);
        inv_pow_sqrt5[i] = invR(pow_sqrt5[i]);
    }

    unordered_map<int, R> phiPow;
    phiPow.reserve(2 * k + 5);
    phiPow[0] = R1;
    for (int t = 1; t <= k; t++)
    {
        phiPow[t] = mulR(phiPow[t - 1], phi);
        phiPow[-t] = invR(phiPow[t]);
    }

    long long ans = 0;
    for (int m = 0; m <= k; m++)
    {
        vector<long long> binomial(m + 1);
        binomial[0] = 1;
        for (int j = 1; j <= m; j++)
        {
            binomial[j] = mulM(binomial[j - 1], mulM(m - j + 1, inv[j]));
        }

        R accum = R0;
        for (int j = 0; j <= m; j++)
        {
            int sign = (j % 2 == 0 ? 1 : -1);
            int t = m - 2 * j;
            R beta = phiPow[t];
            R minusOne = R(subM(0, 1), 0);
            // this is for flipping the phi;
            if (sign == -1)
                beta = mulR(beta, minusOne);

            R G = geom_sum_range(beta, l, r);
            if (sign == -1)
            {
                binomial[j] = subM(0, binomial[j]);
            }
            accum = addR(accum, R(mulM(G.a, binomial[j]), mulM(G.b, binomial[j])));
        }

        accum = mulR(accum, inv_pow_sqrt5[m]);
        accum.a = accum.a % M;
        if (accum.a < 0)
            accum.a += M;
        ans = addM(ans, mulM(accum.a, c[m]));
    }
    cout << ans;
}
