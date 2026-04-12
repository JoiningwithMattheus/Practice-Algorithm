#include <bits/stdc++.h>
using namespace std;
using ld = long double;
using c = complex<ld>;
void FFT(vector<c> &a, bool invert)
{
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++)
    {
        int bit = n >> 1;
        while (bit & j)
        {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j)
        {
            swap(a[i], a[j]);
        }
    }

    int len = 2;
    while (len <= n)
    {
        ld ang = 2 * acos(-1) / len * (invert ? 1 : -1);
        c wlen = c(cosl(ang), sinl(ang));
        for (int i = 0; i < n; i += len)
        {
            c w = c(1, 0);
            int half = len / 2;
            for (int j = i; j < (i + half); j++)
            {
                auto u = a[j];
                auto v = a[j + half] * w;
                a[j] = u + v;
                a[j + half] = u - v;
                w *= wlen;
            }
        }
        len <<= 1;
    }

    if (invert)
    {
        for (int i = 0; i < n; i++)
        {
            a[i] /= n;
        }
    }
}

vector<int> multi_poly(vector<int> &a, vector<int> &b)
{
    int n = a.size() + b.size() - 1;
    int sz = 1;
    while (sz <= n)
    {
        sz <<= 1;
    }
    vector<int> res(n);
    vector<c> fa(sz), fb(sz);
    for (int i = 0; i < (int)a.size(); i++)
    {
        fa[i] = c(a[i], 0);
    }
    for (int i = 0; i < (int)b.size(); i++)
    {
        fb[i] = c(b[i], 0);
    }
    FFT(fa, false);
    FFT(fb, false);
    for (int i = 0; i < sz; i++)
    {
        fa[i] *= fb[i];
    }
    FFT(fa, true);
    for (int i = 0; i < n; i++)
    {
        res[i] = round(fa[i].real());
    }
    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int n = s.size();
    vector<int> tot_conv(2 * n - 1, 0);
    for (char ch = 'a'; ch <= 'd'; ch++)
    {
        vector<int> A(n, 0);
        for (int i = 0; i < n; i++)
        {
            if (s[i] == ch)
            {
                A[i] = 1;
            }
        }
        auto B = A;
        reverse(B.begin(), B.end());
        auto conv = multi_poly(A, B);
        for (int i = 0; i < (int)conv.size(); i++)
        {
            tot_conv[i] += conv[i];
        }
    }

    int best = -1;

    for (int i = 1; i < n; i++)
    {
        if (best < tot_conv[n - 1 + i])
            best = tot_conv[n - 1 + i];
    }
    cout << best << "\n";
    for (int i = 1; i < n; i++)
    {
        if (best == tot_conv[n - 1 + i])
        {
            cout << i << " ";
        }
    }
}