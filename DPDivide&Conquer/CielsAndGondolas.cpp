#include <bits/stdc++.h>
using namespace std;
static int pre[4005][4005];
static int dp_before[4005], dp_cur[4005];
// static int opt[805][4005];

inline int C(int i, int j)
{
    i++, j++;
    if (i > j)
        return 0;
    return (pre[j][j] - pre[i - 1][j] - pre[j][i - 1] + pre[i - 1][i - 1]) >> 1;
}

void compute(int layer, int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int best = INT_MAX;
    int ind;
    int mid = (l + r) >> 1;
    for (int i = optl; i <= min(mid, optr); i++)
    {
        auto cal = (i ? dp_before[i - 1] : 0) + C(i, mid);
        if (cal < best)
        {
            best = cal;
            ind = i;
        }
    }
    dp_cur[mid] = best;
    // opt[layer][mid] = m;
    compute(layer, l, mid - 1, optl, ind);
    compute(layer, mid + 1, r, ind, optr);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    pre[0][0] = 0;
    for (int i = 1; i <= n; i++)
    {
        pre[i][0] = 0;
        for (int j = 1; j <= n; j++)
        {
            pre[0][j] = 0;
            char x;
            cin >> x;
            pre[i][j] = (x - '0') + pre[i - 1][j] - pre[i - 1][j - 1] + pre[i][j - 1];
            // cout << pre[i][j] << " ";
        }
        // cout << "\n";
    }
    // SET DP_BEFORE BASE
    for (int i = 0; i < n; i++)
    {
        dp_before[i] = C(0, i);
    }
    // DP ALWAYS HAS BASE
    for (int i = 1; i < k; i++)
    {
        compute(i, i, n - 1, i, n - 1);
        swap(dp_before, dp_cur);
    }
    // int r = n-1;
    // vector<int> gondolas;
    // for(int layer = k-1; layer >=0; layer--){
    //     int p = opt[layer][r];
    //     gondolas.push_back(p);
    // }
    // reverse(gondolas.begin(), gondolas.end());
    cout << dp_before[n - 1];
    // for(int i=0; i<n; i++){
    //     cout << dp_cur[i] << " ";
    // }
    // cout << "\n";
    // for(int i=0; i<k; i++){
    //     cout << gondolas[i] << " ";
    // }
}
