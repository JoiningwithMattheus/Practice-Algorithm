#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1e9 + 7;
ll modpow(ll n, ll e)
{
    ll ans = 1 % MOD;
    while (e)
    {
        if (e & 1)
            ans = (ans * n) % MOD;
        n = (n * n) % MOD;
        e >>= 1;
    }
    return ans % MOD;
}

int main()
{
    int n, k;
    cin >> n >> k;
    // if (k >= n)
    // {
    //     k = n;
    // }
    vector<ll> dp_pre(k + 1, 0), dp_cur(k + 1, 0);

    for (int i = 0; i <= min(n, k); i++)
    {
        dp_pre[i] = modpow(2, n - i) % MOD;
    }

    for (int a = 1; a <= k; a++)
    {
        for (int b = 0; b <= k; b++)
        {
            ll val = (b * dp_pre[b] % MOD) + ((b <= k) ? ((n - b) * dp_pre[b + 1] % MOD) : 0);
            dp_cur[b] = val % MOD;
        }
        swap(dp_pre, dp_cur);
    }
    cout << dp_pre[0] % MOD;
}