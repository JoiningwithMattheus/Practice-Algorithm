#include <bits/stdc++.h>
using namespace std;
int Triangulation(vector<int> value)
{
    int n = value.size();
    vector<vector<long long>> dp(n, vector<long long>(n, 0));
    // base case should be 0, because later on, no value to be added
    for (int len = 2; len < n; len++)// len = n-1, i = 0, j = n-1 
    {
        for (int i = 0; i < (n-len); i++)
        {
            int j = i + len;
            dp[i][j] = 1e18;
            for (int k = i + 1; k < j; k++)
            {
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j] + value[i] * value[j] * value[k]);
            }
        }
    }
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            cout << dp[i][j] << " ";
        }
        cout << "\n";
    }
    return dp[0][n-1];
}
int main()
{
    vector<int> value = {1, 3, 1, 4, 1, 5};
    cout << Triangulation(value);
}