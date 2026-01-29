#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 998244353;
void fwht(vector<ll> &a)
{
    int n = a.size();
    for (int len = 1; len < n; len <<= 1)
    {
        for (int i = 0; i < n; i += (len << 1)) // mul by 2, not pow(2, len)
        {
            for (int j = 0; j < len; j++)
            {
                ll u = a[i + j];
                ll v = a[i + j + len];
                a[i + j] = (u + v) % MOD;
                a[i + j + len] = (u - v + MOD) % MOD;
            }
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    ll S = 1LL << n;
    vector<ll> a(S, 0), b(S, 0);
    for (auto &x : a)
    {
        cin >> x;
    }
    fwht(a);
    for (auto &x : b)
    {
        cin >> x;
    }
    fwht(b);
    vector<ll> c(S);
    for (int i = 0; i < S; i++)
    {
        c[i] = a[i] * b[i] % MOD;
    }
    fwht(c);
    ll invS = 1;
    ll tmpS = S;
    ll m = MOD - 2;
    while (m)
    {
        if (m & 1)
            invS = invS * tmpS % MOD;
        tmpS = tmpS * tmpS % MOD;
        m >>= 1;
    }
    for (int i = 0; i < S; i++)
    {
        cout << c[i] * invS % MOD << " "; // use little Fermat to have inv
    }
}