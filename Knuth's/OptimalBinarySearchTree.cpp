#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    while (cin >> n)
    {
        vector<vector<int>> dp(n, vector<int>(n, 0)), opt(n, vector<int>(n, 0));
        vector<int> freq(n), pre(n + 1);
        pre[0] = 0;
        for (int i = 0; i < n; i++)
        {
            cin >> freq[i];
            pre[i + 1] = pre[i] + freq[i];
        }
        for (int i = 0; i < n; i++)
        {
            opt[i][i] = i;
        }
        for (int i = n - 2; i >= 0; i--)
        {
            for (int j = i + 1; j < n; j++)
            {
                int mn = INT_MAX / 10;
                for (int k = max(i, opt[i][j - 1]); k <= min(opt[i + 1][j], j); k++)
                {
                    int left = (k > i) ? dp[i][k-1] : 0;
                    int right = (k < j) ? dp[k+1][j] : 0;
                    if (mn > (left + right + pre[j + 1] - pre[i] - freq[k]))
                    {
                        mn = left + right + pre[j + 1] - pre[i] - freq[k];
                        opt[i][j] = k;
                    }
                }
                dp[i][j] = mn;
            }
        }
        cout << dp[0][n - 1] << "\n";
    }
}