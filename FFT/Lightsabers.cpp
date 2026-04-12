#include <bits/stdc++.h>
using namespace std;
using d = double;
using ll = long long;
using c = complex<d>;
const int MOD = 1009;
void fft(vector<c> &a, bool invert)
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

    for (int len = 2; len <= n; len <<= 1)
    {
        d ang = 2 * acos(-1) / len * (invert ? 1 : -1);
        c wlen = c(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len)
        {
            int half = len >> 1;
            c w = c(1, 0);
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
        c x = fa[i];
        c y = conj(fa[(sz - i) % sz]);
        fb[i] = (x + y) * (x - y) * c(0.0, -0.25);
    }
    fft(fb, true);
    vector<int> res(n);
    for (int i = 0; i < n; i++)
    {
        res[i] = (long long)llround(fb[i].real()) % MOD; // remember to use long long, huge number
    }
    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, c, k;
    cin >> n >> c >> k;
    vector<int> cnt(c, 0);
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        cnt[--x]++;
    }
    auto cmp = [](const vector<int> &a, const vector<int> &b)
    {
        return a.size() > b.size();
    };
    priority_queue<vector<int>, vector<vector<int>>, decltype(cmp)> pq(cmp);
    for (int i = 0; i < c; i++)
    {
        if (cnt[i] > 0)
        {
            cnt[i] = min(cnt[i], k);
            pq.push(vector<int>(cnt[i] + 1, 1));
        }
    }

    if (pq.empty())
    {
        if (k == 0)
        {
            cout << 1;
        }
        else
        {
            cout << 0;
        }
        return 0;
    }

    while (pq.size() > 1)
    {
        auto x = pq.top();
        pq.pop();
        auto y = pq.top();
        pq.pop();
        auto conv = MUL(x, y);
        if ((int)conv.size() > (k + 1))
        {
            conv.resize(k + 1);
        }
        pq.push(conv);
    }

    auto ans = pq.top();
    pq.pop();
    if ((int)ans.size() <= k)
        cout << 0;
    else
    {
        cout << ans[k] % MOD;
    }
}