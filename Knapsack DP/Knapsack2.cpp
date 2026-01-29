#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    int W;
    cin >> n >> W;
    vector<pair<int, int>> s(n);
    int V = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> s[i].second >> s[i].first;
        V += s[i].first;
    }
    vector<long long> dp(V+1, 1e10);
    dp[0] = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = V; j >= s[i].first; j--)
        {
            dp[j] =  min(dp[j], dp[j-s[i].first] + s[i].second);
        }
    }
    int res = 0;
    for(int i=0; i<=V; i++){
        if(dp[i] <= W) res = i;
    }
    cout << res;
}