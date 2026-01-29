#include <bits/stdc++.h>
using namespace std;

struct DSU
{
    int n;
    vector<int> p, sz;
    DSU(int n_ = 0) : n(n_), p(n + 1), sz(n + 1, 1)
    {
        for (int i = 0; i <= n; i++)
        {
            p[i] = i;
        }
    }

    int findparent(int u)
    {
        if (p[u] != u)
        {
            return p[u] = findparent(p[u]);
        }
        return u;
    }

    bool Union(int x, int y, long long &a, long long &b)
    {
        int u = findparent(x);
        int v = findparent(y);
        if (u == v)
            return false;
        a = sz[u], b = sz[v];
        if (a < b)
        {
            swap(u, v);
        }
        p[v] = u;
        sz[u] += sz[v];
        return true;
    }
};
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<int> p(n);
        for (int i = 0; i < n; i++)
        {
            cin >> p[i];
        }
        vector<vector<int>> d(n);
        for (int i = 1; i < n; i++)
        {
            int diff = abs(p[i] - p[i - 1]);
            d[diff].push_back(i);
        }
        long long cur = 0;
        vector<long long> dp(n, 0);
        DSU dsu(n);
        for (int i = n - 1; i >= 1; i--)
        {
            long long a, b;
            for (int pos : d[i])
                if (dsu.Union(pos, pos + 1, a, b))
                {
                    cur += a * b;
                }
            dp[i] = cur;
        }
        for (int i = 1; i < n; i++)
        {
            cout << dp[i] << " ";
        }
        cout << "\n";
    }
}