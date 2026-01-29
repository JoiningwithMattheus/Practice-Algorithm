#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    int W;
    cin >> n >> W;
    long long value[n];
    int weight[n];
    for (int i = 0; i < n; i++)
    {
        cin >> weight[i] >> value[i];
    }
    vector<long long> dp(W+1, 0);
    for (int i = 0; i < n; i++)
    {
        for (int j = W; j >= weight[i]; j--)
        {
            dp[j] = max(dp[j], dp[j-weight[i]] + value[i]);
        }
    }
    for(int i=0; i<=W; i++){
        cout << i << ": " << dp[i] << "\n";
    }
}