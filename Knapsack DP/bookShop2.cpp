#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, x;
    cin >> n >> x;
    vector<int> prices(n), copies(n), pages(n);
    for (int i = 0; i < n; i++)
    {
        cin >> prices[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> pages[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> copies[i];
    }
    vector<pair<int, int>> l;
    int index = 0;
    for (int i = 0; i < n; i++)
    {
        int c = 1;
        while (copies[i] > c)
        {
            copies[i] -= c;
            l.push_back({c * prices[i], c * pages[i]});
            index++;
            c*=2;
        }
        l.push_back({copies[i] * prices[i], copies[i] * pages[i]});
        index++;
    }
    vector<int> dp(x + 1, 0);
    for (int j = 0; j < index; j++)
    {
        for (int i = x; i>=l[j].first; i--)
        {
            dp[i] = max(dp[i], dp[i-l[j].first] + l[j].second);
        }
    }
    // for (int i = 0; i < x; i++)
    // {
    //     cout << dp[i] << " ";
    // }
    cout << dp[x];
}
/*
3 10
3 6 2
4 5 8
2 5 3
*/