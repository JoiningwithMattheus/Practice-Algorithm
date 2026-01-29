#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int MOD = 998244353;

inline int subMod(int a, int b)
{
    return (a - b + MOD) % MOD;
}

inline int addMOD(int a, int b)
{
    return (a + b) % MOD;
}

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
        string s;
        cin >> s;
        s = " " + s;
        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n - 1; i++)
        {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> tin(n + 1), order(n + 1), sz(n + 1);
        int timer = 0;
        function<void(int, int)> dfs = [&](int u, int p)
        {
            sz[u] = 1;
            tin[u] = ++timer;
            order[timer] = u;
            for (int v : g[u])
            {
                if (v != p)
                {
                    dfs(v, u);
                    sz[u] += sz[v];
                }
            }
        };
        dfs(1, 0);

        int N = n + 3;

        auto ind = [&](int x, int y) -> int
        {
            return x * N + y;
        };

        int tot = N * N;

        vector<int> f(tot, 0), suff(tot, 0);

        auto rec_sum = [&](int a, int b, int c, int d)
        {
            if (a > b || c > d)
                return 0;
            return addMOD(subMod(subMod(suff[ind(a, c)], suff[ind(b+1, c)]), suff[ind(a, d+1)]), suff[ind(b+1, d+1)]); };

        for (int i = n; i >= 1; i--)
        {
            int u = order[i];
            // t[u] = i;
            for (int j = n; j >= 1; j--)
            {
                int v = order[j];

                int val = 0;
                if (s[u] == s[v])
                {
                    val = rec_sum(i + 1, i + sz[u] - 1, j + 1, j + sz[v] - 1);
                    // i + 1 to avoid over counting the the root
                    val = addMOD(1, val);
                }
                f[ind(i, j)] = val;
                suff[ind(i, j)] = addMOD(addMOD(val, suff[ind(i + 1, j)]), subMod(suff[ind(i, j + 1)], suff[ind(i + 1, j + 1)]));
            }
        }

        for (int u = 1; u <= n; u++)
        {
            cout << rec_sum(tin[u], tin[u] + sz[u] - 1, tin[u], tin[u] + sz[u] - 1) << " ";
        }
        cout << "\n";
    }
}