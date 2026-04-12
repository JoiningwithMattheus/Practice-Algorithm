#include <bits/stdc++.h>
using namespace std;

using d = double;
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
            swap(a[i], a[j]);
        }
    }
    for (int len = 2; len <= n; len <<= 1)
    {
        double ang = 2 * acos(-1) / len * (invert ? 1 : -1);
        c wlen = c(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len)
        {
            int half = len / 2;
            c w = c(1, 0);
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

vector<ll> MUL(vector<int> &a, vector<int> &b)
{
    int n = a.size() + b.size() - 1;
    int sz = 1;
    while (sz <= n)
    {
        sz <<= 1;
    }
    vector<c> fa(sz, 0), fb(sz, 0);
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
    vector<ll> res(n);
    for (int i = 0; i < n; i++)
    {
        res[i] = llround(fb[i].real()); // long long !!!
    }
    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    int maxA = -1e6 + 10;
    int minA = 1e6 + 10;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        maxA = max(maxA, a[i]);
        minA = min(minA, a[i]);
    }
    unordered_map<int, int> cnt_map;
    cnt_map.reserve(2 * n);
    for (int i = 0; i < n; i++)
    {
        cnt_map[a[i]]++;
    }
    vector<int> cnt(maxA - minA + 1, 0);
    for (auto &p : cnt_map)
    {
        cnt[p.first - minA] = p.second;
    }

    auto conv = MUL(cnt, cnt);
    ll tot_ans = 0;
    // for (int i = 0; i < (int)conv.size(); i++)
    // {
    //     cout << conv[i] << " ";
    // }

    for (auto &p : cnt_map)
    {
        int v = p.first;
        int cnts = p.second;
        int idx = v - 2 * minA;
        if (idx >= 0 && idx < (int)conv.size())
        {
            tot_ans += 1LL * cnts * conv[idx];
        }
    }

    ll same_sum = 0;
    for (auto &p : cnt_map)
    {
        int t = p.first;
        int cnts = p.second;
        auto it = cnt_map.find(2 * t);
        if (it != cnt_map.end())
        {
            same_sum += 1LL * cnts * it->second;
        }
    }

    ll ans = tot_ans - same_sum - ((cnt_map[0] != 0) ? (2LL * cnt_map[0] * (n - 1)) : 0);
    cout << ans;

    // for (int v = minA; v <= ((minA > 0) ? (maxA - minA) : maxA); v++)
    // {
    //     int val;
    //     if (minA < 0)
    //         val = v - 2 * minA;
    //     else
    //     {
    //         val = v - minA;
    //     }
    //     int valid_pairs = conv[val];
    //     if (minA > 0)
    //     {
    //         if ((v + minA) % 2 == 0)
    //         {
    //             int t = (v + minA) / 2;
    //             valid_pairs -= cnt[t - minA];
    //         }
    //     }
    //     else
    //     {
    //         if (v % 2 == 0)
    //         {
    //             int t = v / 2;
    //             valid_pairs -= cnt[t - minA];
    //         }
    //     }

    //     if (cnt[0 - minA])
    //     {
    //         if (v != 0)
    //             valid_pairs -= 2LL * cnt[0 - minA] * cnt[v - minA];
    //         else
    //         {
    //             valid_pairs -= cnt[0 - minA] + 1;
    //         }
    //     }
    //     if (valid_pairs < 0)
    //         continue;
    //     tot_ans += valid_pairs * ((minA < 0) ? cnt[v - minA] : cnt[v]);
    //     // if (valid_pairs * ((minA > 0) ? cnt[v] : cnt[v - minA]) != 0)
    //     // {
    //     //     cout << v << " " << tot_ans << "\n";
    //     // }
    // }
    // cout << tot_ans;
}
/*
9
-11 -10 -6 -4 1 2 5 6 7
*/