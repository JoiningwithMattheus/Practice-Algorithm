#include <bits/stdc++.h>
using namespace std;
using ld = double;
using c = complex<ld>;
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
            swap(a[i], a[j]);
        }
    }

    for (int len = 2; len <= n; len <<= 1)
    {
        ld ang = 2 * acos(-1) / len * (invert ? 1 : -1);
        c wlen = c(cos(ang), sin(ang));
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
    }

    if (invert)
    {
        for (auto &x : a)
        {
            x /= n;
        }
    }
}

vector<int> r(6, 0), parent(6);

int find_parent(int v)
{
    if (v == parent[v])
        return parent[v];
    return parent[v] = find_parent(parent[v]);
}

void Union(int a, int b)
{
    a = find_parent(a);
    b = find_parent(b);
    if (a == b)
        return;
    if (r[a] < r[b])
        swap(a, b);
    if (r[a] == r[b]) // only increase in case both are equal
        r[a]++;
    parent[b] = a;
}

vector<int> MUL(vector<int> &a, vector<int> &b)
{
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
        fa[i] += c(0, b[i]);
    }
    fft(fa, false);
    for (int i = 0; i < sz; i++)
    {
        c x = fa[i];
        c y = conj(fa[(sz - i) % sz]);
        fb[i] = (x + y) * (x - y) * c(0.0, -0.25);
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
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size();

    vector<vector<int>> conv;

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (i == j)
                continue;
            vector<int> a(n, 0), b(m, 0);
            for (int c = 0; c < n; c++)
                if (s[c] == (char)(i + 'a'))
                    a[c] = 1;
            for (int c = 0; c < m; c++)
                if (p[c] == (char)(j + 'a'))
                    b[c] = 1;
            reverse(b.begin(), b.end());
            conv.push_back(MUL(a, b));
        }
    }

    for (int st = 0; st <= (n - m); st++)
    {
        r.assign(6, 0);
        for (int i = 0; i < 6; i++)
        {
            parent[i] = i;
        }
        for (int i = 0; i < 6; i++)
        {
            for (int j = 0; j < 6; j++)
            {
                if (i == j)
                    continue;
                if (conv[i * 5 + j + (j > i ? -1 : 0)][st + m - 1] > 0)
                {
                    Union(i, j);
                }
            }
        }
        array<int, 6> comp = {0};
        for (int i = 0; i < 6; i++)
        {
            comp[find_parent(i)]++;
        }
        int ans = 0;
        for (int i = 0; i < 6; i++)
        {
            if (comp[i] > 0)
                ans += (comp[i] - 1);
        }
        cout << ans << " ";
    }
}