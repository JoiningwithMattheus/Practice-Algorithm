#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    vector<int> A(n), B;
    for (int i = 0; i < n; i++)
    {
        cin >> A[i];
    }
    int m;
    cin >> m;
    B.resize(m);
    for (int i = 0; i < m; i++)
    {
        cin >> B[i];
    }

    vector<int> dp(m, 0);

    vector<int> prev(m, -1);

    for (int i = 0; i < n; i++)
    {
        int bestind = -1;
        int bestLen = 0;
        for (int j = 0; j < m; j++)
        {
            if (A[i] == B[j])
            {
                if (bestLen + 1 > dp[j])
                {
                    dp[j] = bestLen + 1;
                    prev[j] = bestind;
                }
            }
            else if (B[j] < A[i])
            {
                if (dp[j] > bestLen)
                {
                    bestind = j;
                    bestLen = dp[j];
                }
            }
        }
    }

    int endInd = -1;
    int maxLen = 0;
    for (int i = 0; i < m; i++)
    {
        if (dp[i] > maxLen)
        {
            maxLen = dp[i];
            endInd = i;
        }
    }
    if (maxLen == 0)
    {
        cout << maxLen;
        return 0;
    }
    int cur = endInd;
    vector<int> ans;
    while (cur != -1)
    {
        ans.push_back(B[cur]);
        cur = prev[cur];
    }

    cout << maxLen << "\n";

    for (int i = (int)ans.size() - 1; i >= 0; i--)
    {
        cout << ans[i] << " ";
    }
}