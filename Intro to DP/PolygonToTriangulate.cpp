#include <bits/stdc++.h>
using namespace std;

vector<vector<long long>> dp;

long long f(vector<int> value, int i, int j)
{
    if (j - i <= 1)
        return 0;
    if (dp[i][j] != -1)
        return dp[i][j];
    long long res = 1e18;
    for (int k = i + 1; k < j; k++)
    {
        res = min(res, f(value, i, k) + f(value, k, j) + value[i] * value[j] * value[k]); // they can be a triangle
    }
    return dp[i][j] = res;
}

long long Triangulate(vector<int> &value)
{
    int n = value.size();
    dp.resize(n, vector<long long>(n, -1));
    return f(value, 0, n - 1);
}

int main()
{
    vector<int> value = {1, 2, 3};
    cout << Triangulate(value);
}