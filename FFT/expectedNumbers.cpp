#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int MOD = 1e9 + 7;
using c = complex<double>;

ll ModPow(ll a, ll e, ll m)
{
    a %= m;
    ll r = 1 % m;
    while (e)
    {
        if (e & 1)
            r = (ll)((__int128)r * a % m);
        a = (ll)((__int128)a * a % m);
        e >>= 1;
    }
    return r;
}

ll inv_mod(ll a)
{
    return ModPow(a, MOD - 2, MOD);
}

void fft(vector<c> &a, bool invert)
{
    int n = (int)a.size();
    static vector<int> rev;
    static vector<c> roots{{0, 0}, {1, 0}};
    if ((int)rev.size() != n)
    {
        int k = __builtin_ctz(n);
        rev.assign(n, 0);
        for (int i = 0; i < n; ++i)
            rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
    }
    for (int i = 0; i < n; ++i)
        if (i < rev[i])
            swap(a[i], a[rev[i]]);

    if ((int)roots.size() < n)
    {
        int k = __builtin_ctz((int)roots.size());
        roots.resize(n);
        while ((1 << k) < n)
        {
            double angle = 2 * acos(-1) / (1 << (k + 1));
            for (int i = 1 << (k - 1); i < (1 << k); ++i)
            {
                roots[2 * i] = roots[i];
                double ang = angle * (2 * i + 1 - (1 << k));
                roots[2 * i + 1] = c(cos(ang), sin(ang));
            }
            ++k;
        }
    }

    for (int len = 1; len < n; len <<= 1)
    {
        for (int i = 0; i < n; i += 2 * len)
        {
            for (int j = 0; j < len; ++j)
            {
                c u = a[i + j];
                c v = a[i + j + len] * roots[len + j];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }

    if (invert)
    {
        reverse(a.begin() + 1, a.end());
        double inv_n = 1.0 / n;
        for (int i = 0; i < n; ++i)
            a[i] *= inv_n;
    }
}

// void fft(vector<c> &a, bool invert)
// {
//     int n = a.size();
//     for (int i = 1, j = 0; i < n; i++)
//     {
//         int bit = n >> 1;
//         while (bit & j)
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

//     for (int len = 2; len <= n; len <<= 1)
//     {
//         long double ang = 2 * acos(-1) / len * (invert ? 1 : -1);
//         c wlen = c(cosl(ang), sinl(ang));
//         for (int i = 0; i < n; i += len)
//         {
//             int half = len >> 1;
//             c w = c(1, 0);
//             for (int j = i; j < (i + half); j++)
//             {
//                 auto u = a[j];
//                 auto v = a[j + half] * w;
//                 a[j] = u + v;
//                 a[j + half] = u - v;
//                 w *= wlen;
//             }
//         }
//     }

//     if (invert)
//     {
//         ll invN = inv_mod(n);
//         for (auto &x : a)
//             x /= n;
//     }
// }

vector<ll> convolution_real(const vector<ll> &a, const vector<ll> &b)
{
    if (a.empty() || b.empty())
        return {};
    int n = a.size() + b.size() - 1;
    int sz = 1;
    while (sz < n)
        sz <<= 1;
    vector<c> fa(sz), fb(sz);
    for (int i = 0; i < (int)a.size(); i++)
    {
        fa[i] = c(a[i], 0);
    }
    for (int i = 0; i < (int)b.size(); i++)
    {
        fb[i] = c(b[i], 0);
    }
    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < sz; i++)
    {
        fa[i] *= fb[i];
    }
    fft(fa, true);
    vector<ll> res(n);
    for (int i = 0; i < n; i++)
    {
        res[i] = llround(fa[i].real());
    }
    return res;
}

vector<ll> convolution_mod(vector<ll> &a, vector<ll> &b)
{
    if (a.empty() || b.empty())
        return {};
    int n = a.size(), m = b.size();
    int sz = a.size() + b.size() - 1;
    const int BASE = 1 << 15;
    vector<ll> a0(n), a1(n), b0(m), b1(m);
    for (int i = 0; i < n; i++)
    {
        a0[i] = a[i] % BASE;
        a1[i] = a[i] / BASE;
    }
    for (int i = 0; i < m; i++)
    {
        b0[i] = b[i] % BASE;
        b1[i] = b[i] / BASE;
    }
    auto conv_l = convolution_real(a0, b0);
    auto conv_h = convolution_real(a1, b1);

    vector<ll> a_sum(n), b_sum(m);
    for (int i = 0; i < n; i++)
    {
        a_sum[i] = a0[i] + a1[i];
    }

    for (int i = 0; i < m; i++)
    {
        b_sum[i] = b0[i] + b1[i];
    }
    auto con_sum = convolution_real(a_sum, b_sum);
    vector<ll> res(sz);
    for (int i = 0; i < sz; i++)
    {
        ll l_ = (i < (int)conv_l.size()) ? conv_l[i] : 0;
        ll h_ = (i < (int)conv_h.size()) ? conv_h[i] : 0;
        ll s_ = (i < (int)con_sum.size()) ? con_sum[i] : 0;
        ll mid = s_ - l_ - h_;
        __int128 val = (__int128)l_ + (__int128)mid * BASE + (__int128)h_ * BASE * BASE;
        long long vmod = (long long)(val % MOD);
        if (vmod < 0)
            vmod += MOD;
        res[i] = vmod;
    }
    return res;
}

vector<ll> poly_inv(const vector<ll> &A, int n)
{
    vector<ll> B(1);
    B[0] = inv_mod(A[0]);
    int m = 1;
    while (m < n)
    {
        int m2 = min(2 * m, n);
        vector<ll> S(min((int)A.size(), m2));
        for (int i = 0; i < (int)S.size(); i++)
        {
            S[i] = A[i];
        }
        vector<ll> T = convolution_mod(B, S);
        T.resize(m2);
        for (int i = 0; i < m2; i++)
        {
            T[i] = (MOD - T[i]) % MOD;
        }
        T[0] = (T[0] + 2) % MOD;
        auto Bnew = convolution_mod(B, T);
        Bnew.resize(m2);
        B.swap(Bnew);
        m = m2;
    }
    B.resize(n);
    return B;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        long long m;
        cin >> n >> m;
        if (m == 1)
        {
            cout << n << "\n";
            continue;
        }
        vector<ll> p(n + 1, 0);
        ll invM = inv_mod(m % MOD);
        ll a_prev = 1;
        for (int k = 1; k <= n; k++)
        {
            if ((long long)k <= m)
            {
                ll mult = (m - (k - 1)) % MOD;
                if (mult < 0)
                    mult += MOD;
                ll a_k = a_prev * mult % MOD * invM % MOD;
                if (k < m)
                {
                    p[k] = a_k * k % MOD * invM % MOD;
                }
                else
                {
                    p[k] = a_k;
                }
                a_prev = a_k;
            }
            else
            {
                p[k] = 0;
            }
        }
        vector<ll> A(n + 1);
        A[0] = 1;
        for (int i = 1; i <= n; i++)
        {
            A[i] = (MOD - p[i]) % MOD;
        }
        auto B = poly_inv(A, n + 1);
        ll sum = 0;
        for (int i = 0; i < n; i++)
        {
            sum = (sum + B[i]) % MOD;
        }
        if (sum < 0)
        {
            sum += MOD;
        }
        cout << sum << "\n";
    }
}
