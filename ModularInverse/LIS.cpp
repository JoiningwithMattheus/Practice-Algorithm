#include <bits/stdc++.h>
using namespace std;
const long long M = 1e9 + 7;
long long powmod(long long a, long long b)
{
    long long r = 1 % M;
    a %= M;
    while (b > 0)
    {
        if (b & 1)
            r = (r * a) % M;
        a = (a * a) % M;
        b >>= 1;
    }
    return r;
}
const int maxn = 6e5 + 1;
int main()
{
    int t;
    cin >> t;
    vector<long long> inv(maxn), facinv(maxn), fac(maxn);
    fac[0] = 1;
    for (int i = 1; i <= maxn; i++)
    {
        fac[i] = (fac[i - 1] * i) % M;
    }
    inv[1] = 1;
    for (int i = 2; i <= maxn; i++)
    {
        inv[i] = M - ((M / i) * inv[M % i]) % M;
    }
    facinv[0] = 1;
    for (int i = 1; i <= maxn; i++)
    {
        facinv[i] = (inv[i] * facinv[i - 1]) % M;
    }
    // while (t--)
    // {
    //     long long m, n;
    //     cin >> m >> n;
    //     long long ans = 0;
    //     auto Combinatoria = [&](long long n, long long k) -> long long{
    //         return (fac[n] * ((facinv[k] * facinv[n-k]) % M)) % M;
    //     };
    //     for (int x = 0; x <= (m - n); x++)
    //     {
    //         ans += (powmod(n, x) % M * powmod(n - 1,m - x - n) % M) % M * Combinatoria(m - x - 1, n - 1) % M;
    //     }
    //     cout << ans << "\n";
    // }
    while (t--)
    {
        int m, n;
        cin >> m >> n;
        if (n == 1)
        {
            std::cout << 1 << "\n";
            continue;
        }
        long long ans = 0;
        auto Combinatoria = [&](int n, int k) -> long long
        {
            return (fac[n] * ((facinv[k] * facinv[n - k]) % M)) % M;
        };

        long long powmod_nx = 1;
        long long powmod_n_1 = powmod(n - 1, m - n);

        for (int x = 0; x <= (m - n); x++)
        {
            long long term = Combinatoria(m - x - 1, n - 1);
            term = (term * powmod_nx) % M;
            term = (term * powmod_n_1) % M;
            ans = (ans + term) % M;

            powmod_nx = (powmod_nx * n) % M;
            if (n > 1)
                powmod_n_1 = (powmod_n_1 * inv[n - 1]) % M;
        }

        cout << ans << "\n";
    }
}