#include <bits/stdc++.h>
using namespace std;
vector<vector<double>> dp;
vector<vector<int>> opt;
vector<string> code;
void build(int l, int r, string s)
{
    if (l == r)
    {
        code[l] = s;
        return;
    }
    int k = opt[l][r];
    build(l, k, s + "0");
    build(k + 1, r, s + "1"); // SPLIT AT K
}
int main()
{
    while (1)
    {
        int n;
        cin >> n;
        if (!n)
            break;
        double prob[n], pre[n + 1];
        pre[0] = 0;
        for (int i = 0; i < n; i++)
        {
            cin >> prob[i];
            pre[i + 1] = pre[i] + prob[i];
        }

        code.assign(n, "");
        dp.assign(n, vector<double>(n, 0));
        opt.assign(n, vector<int>(n, 0));

        for (int i = 0; i < n; i++)
        {
            opt[i][i] = i;
        }

        for (int i = n - 2; i >= 0; i--)
        {
            for (int j = i + 1; j < n; j++)
            {
                double mn = INT_MAX;
                for (int k = max(i, opt[i][j - 1]); k <= min(j - 1, opt[i + 1][j]); k++)
                {
                    if (mn > (pre[j + 1] - pre[i] + dp[i][k] + dp[k + 1][j]))
                    {
                        mn = (pre[j + 1] - pre[i] + dp[i][k] + dp[k + 1][j]);
                        opt[i][j] = k;
                    }
                }
                dp[i][j] = mn;
            }
        }
        // for (int i = 0; i < n; i++)
        // {
        //     for (int j = 0; j < n; j++)
        //     {
        //         cout << fixed << setprecision(4) << dp[i][j] << " ";
        //     }
        //     cout << "\n";
        // }
        // for (int i = 0; i < n; i++)
        // {
        //     for (int j = 0; j < n; j++)
        //     {
        //         cout << opt[i][j] << " ";
        //     }
        //     cout << "\n";
        // }
        cout << fixed << setprecision(4) << dp[0][n - 1] << "\n";
        build(0, n - 1, "");
        for (int i = 0; i < n; i++)
        {
            cout << code[i] << "\n";
        }
        cout << "\n";
    }
}