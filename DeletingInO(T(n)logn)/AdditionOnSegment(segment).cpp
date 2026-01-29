#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> t;
const int maxn = 1e4 + 1;
int n, m;

void insert(int v, int l, int r, int tl, int tr, int x)
{
    if (tl > tr)
    {
        return;
    }
    if (tl == l && tr == r)
    {
        t[v].push_back(x);
        return;
    }
    int mid = (l + r) >> 1;
    insert(2 * v, l, mid, tl, min(mid, tr), x);
    insert(2 * v + 1, mid + 1, r, max(mid + 1, tl), tr, x);
}

void add_query(int l, int r, int x)
{
    insert(1, 1, n, l, r, x);
}

int main()
{
    cin >> n >> m;
    t.resize(4 * n + 10);
    bitset<maxn> dp;
    vector<bool> ans(n + 1, false);
    int count = 0;
    for (int i = 0; i < m; i++)
    {
        int l, r, x;
        cin >> l >> r >> x;
        add_query(l, r, x);
    }
    dp[0] = 1;
    function<void(int, int, int)> dfs = [&](int node, int l, int r)
    {
        bitset<maxn> dp_old = dp;
        for (int x : t[node])
        {
            dp |= dp << x;
        }
        if (l == r)
            for (int i = 1; i <= n; i++)
            {
                if (dp[i])
                {
                    if (ans[i] == false)
                        count++;
                    ans[i] = true;
                }
            }
        else
        {
            int mid = (l + r) >> 1;
            dfs(2 * node, l, mid);
            dfs(2 * node + 1, mid + 1, r);
        }
        dp = dp_old;
    };
    dfs(1, 1, n);
    cout << count << "\n";
    for (int i = 1; i <= n; i++)
    {
        if (ans[i])
        {
            cout << i << " ";
        }
    }
}