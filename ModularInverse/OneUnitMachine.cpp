#include <bits/stdc++.h>
using namespace std;
const int M = 1e9 + 7, maxn = 1e6 + 10;
int main()
{
    int t;
    cin >> t;
    vector<long long> fact(maxn + 1), inv(maxn + 1), invfact(maxn + 1);
    auto combinatoria = [&](int n, int k) -> long long
    {
        return (((fact[n] * invfact[k] % M) * invfact[n - k]) % M + M) % M;
    };
    inv[1] = 1;
    for (int i = 2; i <= maxn; i++)
    {
        inv[i] = M - (M / i) * inv[M % i] % M;
    }
    fact[0] = 1, invfact[0] = 1;
    for (int i = 1; i <= maxn; i++)
    {
        fact[i] = fact[i - 1] * i % M;
        invfact[i] = invfact[i - 1] * inv[i] % M;
    }
    for (int j = 1; j <= t; j++)
    {
        int n;
        cin >> n;
        vector<int> k(n);
        for (int i = 0; i < n; i++)
        {
            cin >> k[i];
        }
        int S = 0;
        long long ans = 1;
        for (int i = 0; i < n; i++)
        {
            S += k[i];
            if (k[i] == 0)
            {
                ans = 0;
                break;
            }
            ans = (ans * combinatoria(S - 1, k[i] - 1) % M) % M;
        }
        cout << "Case " << j << ": " << ans << "\n";
    }
}