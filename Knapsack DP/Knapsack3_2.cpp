#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    vector<pair<long long, long long>> list;
    int index = 0;
    for (int i = 0; i < n; i++)
    {
        int c = 1;
        int slot, vol, profit;
        cin >> slot >> vol >> profit;
        while (slot > c)
        {
            slot -= c;
            list.push_back({1LL*vol * c, 1LL * profit * c});
            index++;
            c *= 2;
        }
        list.push_back({1LL * vol * slot, 1LL * profit * slot});
        index++;
    }
    long long ans = LLONG_MIN;
    vector<long long> dp(5e3 + 1, 0);
    for (int i = 0; i < index; i++)
    {
        for (int j = dp.size() - 1; j >= list[i].first; j--)
        {
            dp[j] = max(dp[j], dp[j - list[i].first] + list[i].second);
        }
    }
    while (m--)
    {
        int x, cost;
        cin >> x >> cost;
        ans = max(ans, dp[x] - cost);
    }
    cout << ans;
}