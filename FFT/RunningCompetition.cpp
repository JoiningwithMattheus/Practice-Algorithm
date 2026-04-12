#include <bits/stdc++.h>
using namespace std;
using c = complex<double>;
using ll = long long;
void fft(vector<c> &a, bool invert)
{
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++)
    {
        int bit = n >> 1;
        while (j & bit)
        {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j)
        {
            swap(a[i], a[j]); // swap(a[i], a[j])
        }
    }

    for (int len = 2; len <= n; len <<= 1)
    {
        double ang = 2 * acos(-1) / len * (invert ? 1 : -1);
        c wlen = c(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len)
        {
            c w = c(1, 0);
            int half = len / 2;
            for (int j = i; j < (i + half); j++)
            {
                c u = a[j];
                c v = a[j + half] * w;
                a[j] = u + v;
                a[j + half] = u - v;
                w *= wlen;
            }
        }
    }

    if (invert)
    {
        for (auto &x : a)
        {
            x /= n;
        }
    }
}

vector<int> MUL(vector<int> &a, vector<int> &b)
{
    int n = a.size() + b.size() - 1;
    int sz = 1;
    while (sz < n)
    {
        sz <<= 1;
    }
    vector<c> fa(sz), fb(sz);
    for (int i = 0; i < (int)a.size(); i++)
    {
        fa[i] = c(a[i], 0);
    }
    for (int i = 0; i < (int)b.size(); i++)
    {
        fa[i] += c(0, b[i]);
    }
    fft(fa, false);
    for (int i = 0; i < sz; i++)
    {
        auto x = fa[i];
        auto y = conj(fa[(sz - i) % sz]);
        fb[i] = (x + y) * (x - y) * c(0, -0.25);
    }
    fft(fb, true);
    vector<int> res(n);
    for (int i = 0; i < n; i++)
    {
        res[i] = round(fb[i].real());
    }
    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x, y;
    cin >> n >> x >> y;
    vector<int> a(n + 1);
    cin >> a[0];
    int K = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i + 1];
        K = max(a[i + 1], K);
    }
    K++;
    vector<int> P(K + 1, 0), Q(K + 1, 0); // because P, Q can be the max of a, size should be bigger
    for (int ai : a)
    {
        P[ai] = 1;
    }
    for (int aj : a)
    {
        Q[K - aj] = 1;
    }
    auto conv = MUL(P, Q);
    // for (int i = 0; i < (int)conv.size(); i++)
    // {
    //     cout << conv[i] << " ";
    // }
    vector<int> L;
    for (int d = 1; d < K; d++)
    {
        if (conv[d + K] > 0)
        {
            L.push_back(2 * (d + y));
        }
    }
    const int Lmax = 1e6 + 5;
    vector<int> ok(Lmax, 0);
    for (int l : L)
    {
        for (int i = l; i < Lmax; i += l)
        {
            ok[i] = max(ok[i], l);
        }
    }
    int q;
    cin >> q;
    while (q--)
    {
        int i;
        cin >> i;
        if (ok[i])
        {
            cout << ok[i] << " ";
        }
        else
        {
            cout << -1 << " ";
        }
    }
}