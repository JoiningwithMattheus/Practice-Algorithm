#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    vector<long long> c;
    vector<string> s;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int energy;
        cin >> energy;
        c.push_back(energy);
    }
    for (int i = 0; i < n; i++)
    {
        string str;
        cin >> str;
        s.push_back(str);
    }
    vector<vector<long long>> dp(n + 1, vector<long long>(2, INF));
    dp[0][0] = 0;
    dp[0][1] = c[0];
    for (int i = 0; i < (n-1); i++)
    {
        // check equal sign!!!
        if (s[i] <= s[i + 1])
        {
            dp[i + 1][0] = min(dp[i+1][0], dp[i][0]);
        }
        if (s[i] <= string(s[i + 1].rbegin(), s[i + 1].rend()))
        {
            dp[i + 1][1] = min(dp[i+1][1], dp[i][0] + c[i+1]);
        }
        if (string(s[i].rbegin(), s[i].rend()) <= s[i + 1])
        {
            dp[i + 1][0] = min(dp[i+1][0], dp[i][1]);
        }
        if (string(s[i].rbegin(), s[i].rend()) <= string(s[i+1].rbegin(), s[i+1].rend()))
        {
            dp[i + 1][1] = min(dp[i+1][1], dp[i][1] + c[i+1]);
        }
    }
    long long res = min(dp[n-1][0], dp[n-1][1]);
    if(res >= INF){
        cout << -1 << "\n";
    }else{
        cout << res << "\n";
    }
}
