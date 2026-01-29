#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n+1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    vector<vector<int>> dp(n + 1, vector<int>(3, INT_MAX));
    dp[1][0] = 1;
    if ((a[1] & 1) == 1) dp[1][1] = 0;
    if ((a[1] & 2) == 2) dp[1][2] = 0;
    for (int i = 2; i <= n; i++)
    {
        dp[i][0] = 1 + min({dp[i - 1][0], dp[i - 1][1], dp[i - 1][2]});
        if ((a[i] & 1) == 1)
            dp[i][1] = min(dp[i - 1][0], dp[i - 1][2]);
        if ((a[i] & 2) == 2)
            dp[i][2] = min(dp[i - 1][0], dp[i - 1][1]);
    }
    cout << min({dp[n][0], dp[n][1], dp[n][2]}) << "\n";
}
