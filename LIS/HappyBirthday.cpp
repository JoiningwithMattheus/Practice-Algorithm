#include <bits/stdc++.h>
using namespace std;
struct BIT
{
    int n;
    vector<int> t;
    BIT(int _n = 0) : n(_n), t(n + 1, 0) {}
    void update(int i, int val)
    {
        for (; i <= n; i += i & -i)
        {
            t[i] = max(t[i], val);
        }
    }
    int query(int i) const
    {
        int res = 0;
        for (; i > 0; i -= i & -i)
        {
            res = max(res, t[i]);
        }
        return res;
    }
};
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    vector<int> a;
    while (cin >> n && n)
    {
        a.assign(n, 0);
        for (auto &x : a)
        {
            cin >> x;
        }

        auto ac = a;
        sort(ac.begin(), ac.end());
        ac.erase(unique(ac.begin(), ac.end()), ac.end());

        int m = ac.size();

        auto ind = [&](int x) -> int
        {
            return lower_bound(ac.begin(), ac.end(), x) - ac.begin() + 1;
        };

        vector<vector<int>>
            dp(m + 1, vector<int>(m + 1, 0));

        vector<BIT> rev_low(m + 1, BIT(m + 1)); // remember to assign val for BIT vector
        vector<BIT> high(m + 1, BIT(m + 1));

        int ans = 0;

        for (int i = 0; i < n; i++)
        {
            int s = ind(a[i]);

            vector<tuple<int, int, int>> updates;

            if (dp[s][s] < 1)
            {
                updates.emplace_back(s, s, 1);
            }

            int rev_l = m - s + 1;
            for (int h = 1; h <= m; h++)
            {
                int mx = rev_low[h].query(rev_l);
                if (mx > 0)
                {
                    if (dp[s][h] < (mx + 1))
                    {
                        updates.emplace_back(s, h, mx + 1);
                    }
                }
            }

            for (int l = 1; l <= m; l++)
            {
                int mx = high[l].query(s);
                if (mx > 0)
                {
                    if (dp[l][s] < (mx + 1))
                    {
                        updates.emplace_back(l, s, mx + 1);
                    }
                }
            }

            for (auto &t : updates)
            {
                int l, h, val;
                tie(l, h, val) = t;

                if (dp[l][h] >= val)
                    continue;

                dp[l][h] = val;
                // cout << val << " ";
                ans = max(ans, val);

                rev_low[h].update(m - l + 1, val);
                high[l].update(h, val);
            }
        }
        cout << ans << "\n";
    }
}
// 6 7 10 2 3 4 5
// 6 7 15 8 9 10 11
// 8 7 6 1 3 2 8 5 3