#include <bits/stdc++.h>
using namespace std;

struct BIT
{
    int n;
    vector<int> t;
    BIT(int n_) : n(n_), t(n + 1)
    {
    }
    void update(int i, int v)
    {
        for (; i <= n; i += i & -i)
        {
            t[i] = max(v, t[i]);
        }
    }
    int query(int i)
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
    int test;
    cin >> test;
    while (test--)
    {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++)
        {
            cin >> a[i];
        }
        // vector<int> ac = a;
        // sort(ac.begin(), ac.end());
        // ac.erase(unique(ac.begin(), ac.end()), ac.end());

        // for (int i = 0; i < n; i++)
        // {
        //     auto it = upper_bound(d.begin(), d.end(), a[i]);
        //     if (it == d.end())
        //     {
        //         d.push_back(a[i]);
        //     }
        //     else
        //     {
        //         *it = a[i];
        //     }
        // }
        // int ans = d.size();
        // if (ans == n)
        // {
        //     cout << "0\n";
        // }
        // else
        //     cout << ans + 1 << "\n";

        vector<int> ac = a;
        sort(ac.begin(), ac.end());
        ac.erase(unique(ac.begin(), ac.end()), ac.end());
        int m = ac.size();
        auto rank_of = [&](int i) -> int
        {
            return lower_bound(ac.begin(), ac.end(), i) - ac.begin() + 1;
        };

        BIT bitL(m);
        vector<int> dpL(n), dpR(n);

        for (int i = 0; i < n; i++)
        {
            int r = rank_of(a[i]);
            int q = bitL.query(r);
            dpL[i] = q + 1;
            bitL.update(r, dpL[i]);
        }

        BIT bitR(m);
        for (int i = n - 1; i >= 0; i--)
        {
            int r = rank_of(a[i]);
            int rev = m - r + 1;
            int q = bitR.query(rev);
            dpR[i] = q + 1;
            bitR.update(rev, dpR[i]);
        }

        BIT bitC(m);
        int ans = 0;
        for (int i = 0; i < n; i++)
        {
            int r = rank_of(a[i]);
            int rev = m - r + 1;
            if (rev - 1 >= 1)
            {
                int q = bitC.query(rev - 1);
                if (q > 0)
                    ans = max(ans, dpR[i] + q);
            }
            bitC.update(rev, dpL[i]);
        }

        cout << ans << "\n";
    }
}
/*
1 2 5 10 4 3 20
*/