#include <bits/stdc++.h>
using namespace std;

const int mod = 1e7 + 7;

vector<int> dp;

//dp.size() = n+1

void add(int x)
{
    for (int s = ((int)dp.size() - 1); s >= x; s--)
    {
        dp[s] = (dp[s] + dp[s - x]) % mod;
    }
}

void remove(int x)
{
    for (int s = x; s < (int)dp.size(); s++)
    {
        dp[s] = (dp[s] - dp[s - x] + mod) % mod;
    }
}

struct Events
{
    vector<int> adds, rems;
};

int main()
{
    int n, m;
    cin >> n >> m;

    dp.resize(n + 1, 0);
    dp[0] = 1;
    vector<Events> e(n + 2);
    for (int i = 0; i < m; i++)
    {
        int l, r, x;
        cin >> l >> r >> x;
        e[l].adds.push_back(x);
        e[r + 1].rems.push_back(x);
    }

    vector<bool> ans(n + 1, false);
    int count = 0;

    for (int p = 1; p <= n; p++)
    {
        for (int x : e[p].adds)
        {
            add(x);
        }
        for (int x : e[p].rems)
        {
            remove(x);
        }
        for (int i = 1; i <= n; i++)
        {
            if (dp[i] != 0)
            {
                if (ans[i] == false)
                    count++;
                ans[i] = true;
            }
        }
    }
    cout << count << "\n";
    for (int i = 1; i <= n; i++)
    {
        if (ans[i])
            cout << i << " ";
    }
}