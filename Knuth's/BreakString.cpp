#include <bits/stdc++.h>
using namespace std;
int main()
{
    int L, n;
    while (cin >> L >> n)
    {
        n += 2;
        vector<int> val(n);
        val[0] = 0;
        vector<vector<int>> dp(n, vector<int>(n, 0)), opt(n, vector<int>(n, 0));
        for (int i = 1; i < (n - 1); i++)
        {
            cin >> val[i];
        }
        val[n - 1] = L;
        for (int i = 0; i < n; i++)
        {
            opt[i][i] = i;
            if (i + 1 != n)
                opt[i][i + 1] = i;
        }
        for (int i = n - 2; i >= 0; i--)
        {
            for (int j = i + 2; j < n; j++)
            {
                int mn = INT_MAX / 10;
                for (int k = max(i+1, opt[i][j-1]); k<= min(opt[i+1][j], j-1); k++){
                    if (mn > (dp[i][k] + dp[k][j] + val[j] - val[i]))
                    {
                        mn = dp[i][k] + dp[k][j] + val[j] - val[i];
                        opt[i][j] = k;
                    }
                }
                dp[i][j] = mn;
            }
        }
        cout << dp[0][n - 1] << "\n";
    }
}