#include <bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    const int maxd = 31;
    long long C[maxd][maxd] = {0};
    for (int i = 0; i < maxd; i++)
    {
        C[i][0] = 1;
        for (int j = 1; j < i; j++)
        {
            C[i][j] = C[i - 1][j] + C[i - 1][j - 1];
        }
        C[i][i] = 1;
    }
    // vector<int> dp;
    // const int INF = INT_MAX / 10;
    // unordered_map<int, int> seen;
    while (t--)
    {
        int n, k;
        cin >> n >> k;
        if (k >= n)
        {
            std::cout << 0 << "\n";
            continue;
        }

        n = log2(n);

        long long ans = 0;

        for (int maxbit = 1; maxbit < n; maxbit++)
        {
            for (int c = 1; c <= maxbit + 1; c++)
            {
                if (maxbit + c <= k)
                    continue;
                ans += C[maxbit][c - 1];
            }
        }
        if (n + 1 > k)
        {
            ans++;
        }
        std::cout << ans << "\n";
        // dp.resize(n + 1, INF);
        // dp[0] = 0;
        // dp[1] = 1;
        // function<int(int)> BS = [&](int x) -> int
        // {
        //     if (x <= 1)
        //     {
        //         return dp[x];
        //     }
        //     if (dp[x] != INF)
        //         return dp[x];
        //     if (x % 2 == 0)
        //         return dp[x] = min(dp[x], min(BS(x / 2), BS(x - 1)) + 1);
        //     else
        //         return dp[x] = min(dp[x], BS(x - 1) + 1);
        // };
        // if (!seen[n])
        // {
        //     BS(n);
        //     seen[n] = 1;
        // }
        // int count = 0;
        // for (int i = 1; i <= n; i++)
        // {
        //     // std::cout << dp[i] << " ";
        //     if (dp[i] > k && dp[i] < INF / 2)
        //         count++;
        // }
        // std::cout << count << "\n";
    }
}