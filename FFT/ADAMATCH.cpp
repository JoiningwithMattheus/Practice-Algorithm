#include <bits/stdc++.h>
using namespace std;
using ld = long double;
using c = complex<ld>;
using ll = long long;
// void FFT(vector<c> &a, bool invert)
// {
//     int n = a.size();
//     for (int i = 1, j = 0; i < n; i++)
//     {
//         int bit = n >> 1;
//         while (j & bit)
//         {
//             j ^= bit;
//             bit >>= 1;
//         }
//         j ^= bit;
//         if (i < j)
//         {
//             swap(a[i], a[j]);
//         }
//     }

//     int len = 2;
//     while (len <= n)
//     {
//         ld ang = 2 * acos(-1) / len * (invert ? 1 : -1);
//         c wlen = c(cosl(ang), sinl(ang));
//         for (int i = 0; i < n; i += len)
//         {
//             c w = c(1, 0);
//             int half = len / 2;
//             for (int j = i; j < (i + half); j++)
//             {
//                 auto u = a[j];
//                 auto v = a[j + half] * w;
//                 a[j] = u + v;
//                 a[j + half] = u - v;
//                 w *= wlen;
//             }
//         }
//         len <<= 1;
//     }
//     if (invert)
//     {
//         for (auto &x : a)
//         {
//             x /= n;
//         }
//     }
// }

const int MOD = 998244353; // !!!
const int G = 3;

ll modpow(ll a, ll e)
{
    ll r = 1;
    while (e)
    {
        if (e & 1)
            r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r % MOD;
}

void ntt(vector<ll> &a, bool invert)
{
    int n = a.size();
    int lg = 1;
    while ((1 << lg) < n)
        lg++;
    vector<ll> rev(n);
    for (int i = 0; i < n; i++)
    {
        rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
        if (i < rev[i])
            swap(a[i], a[rev[i]]);
    }

    for (int len = 2; len <= n; len <<= 1)
    {
        ll wlen = modpow(G, (MOD - 1) / len);
        if (invert)
            wlen = modpow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len)
        {
            ll w = 1;
            int half = len >> 1;
            for (int j = i; j < (i + half); j++)
            {
                ll u = a[j];
                ll v = a[j + half] * w % MOD;
                a[j] = (u + v) % MOD;
                a[j + half] = (u - v + MOD) % MOD;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert)
    {
        ll inv_n = modpow(n, MOD - 2);
        for (ll &x : a)
        {
            x = x * inv_n % MOD;
        }
    }
}

vector<ll> multi_poly(vector<ll> &a, vector<ll> &b)
{
    int n = a.size() + b.size() - 1;
    ll sz = 1;
    while (sz < n)
    {
        sz <<= 1;
    }
    vector<ll> fa(sz), fb(sz);
    for (int i = 0; i < (int)a.size(); i++)
    {
        fa[i] = a[i];
    }
    for (int i = 0; i < (int)b.size(); i++)
    {
        fb[i] = b[i];
    }
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < sz; i++)
    {
        fa[i] = fa[i] * fb[i] % MOD;
    }
    ntt(fa, true);
    fa.resize(n);
    return fa;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, p;
    cin >> s >> p;
    vector<int> total_conv(s.size() + p.size() - 1, 0);
    int n = s.size(), m = p.size();
    char c[] = {'A', 'C', 'T', 'G'};
    for (auto ch : c)
    {
        vector<ll> A(n, 0), B(m, 0);

        for (int i = 0; i < n; i++)
        {
            if (s[i] == ch)
                A[i] = 1;
        }
        for (int i = 0; i < m; i++)
        {
            if (p[i] == ch)
                B[i] = 1;
        }
        reverse(B.begin(), B.end());
        auto conv = multi_poly(A, B);
        for (int i = 0; i < (int)conv.size(); i++)
        {
            total_conv[i] += conv[i];
        }
    }

    int best = -1;
    for (int i = 0; i <= (n - m); i++)
    {
        if (best < total_conv[m - 1 + i])
        {
            best = total_conv[m - 1 + i];
        }
        // cout << total_conv[m - 1 + i] << " ";
    }
    cout << m - best;
}