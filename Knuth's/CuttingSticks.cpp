#include <bits/stdc++.h>
using namespace std;
vector<int> val;
int main()
{
    while (1)
    {
        int n;
        int l;
        cin >> l;
        if (!l)
            break;
        cin >> n;
        n += 2;
        vector<vector<int>> dp, opt;
        val.resize(n);
        dp.resize(n, vector<int>(n, 0));
        opt.resize(n, vector<int>(n, 0));
        val[0] = 0;
        for (int i = 1; i < (n - 1); i++)
        {
            cin >> val[i];
        }
        for (int i = 0; i < n; i++)
        {
            opt[i][i] = i;
            if (i != (n - 1))
                opt[i][i + 1] = i;
        }
        val[n - 1] = l;
        for (int i = n - 2; i >= 0; i--)
        {
            for (int j = i + 2; j < n; j++)
            {
                int mn = INT_MAX/10;
                for (int k = max(i + 1, opt[i][j - 1]); k <= min(j - 1, opt[i + 1][j]); k++)
                {
                    if (mn > (dp[i][k] + dp[k][j] + val[j] - val[i]))
                    {
                        opt[i][j] = k;
                        mn = dp[i][k] + dp[k][j] + val[j] - val[i];
                    }
                }
                dp[i][j] = mn;
            }
        }
        // for (int i = 0; i < n; i++)
        // {
        //     for (int j = 0; j < n; j++)
        //     {
        //         cout << dp[i][j] << " ";
        //     }
        //     cout << "\n";
        // }
        cout << "The minimum cutting is " << dp[0][n - 1] << ".\n";
    }
}
