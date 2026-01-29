#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;
int main()
{
    long long a, b, n;
    cin >> a >> b >> n;
    if (a > b)
        swap(a, b);
    vector<long long> fact(n+1), invfac(n+1), inv(n+1);
    fact[0] = 1;
    for (long long i = 1; i <= n; i++)
    {
        fact[i] = fact[i - 1] * i % MOD;
    }

    inv[1] = 1;
    for (int i = 2; i <= n; i++)
    {
        inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    }

    invfac[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        invfac[i] = invfac[i - 1] * inv[i] % MOD;
    }

    long long Smin = n * a;
    long long Smax = n * b;

    queue<long long> q;
    long long ans = 0;
    q.push(a);
    q.push(b);
    while (!q.empty())
    {
        long long S = q.front();
        q.pop();

        if (S > Smax)
            continue;
        if (S >= Smin)
        {
            long long k = n * b - S;
            if (k % (b - a) == 0)
            {
                k /= (b - a);
                if (0 <= k && k <= n)
                {
                    ans = (ans + ((fact[n] * invfac[n - k] % MOD) * invfac[k] % MOD)) % MOD;
                }
            }
        }
        q.push(S * 10 + a);
        q.push(S * 10 + b);
    }
    cout << ans;
}