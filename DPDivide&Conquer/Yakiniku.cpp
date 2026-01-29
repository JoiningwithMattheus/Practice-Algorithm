#include <bits/stdc++.h>
using namespace std;

vector<long long> path;
int m, n;
vector<long long> dp;
vector<vector<vector<long long>>> B;
long long C(int l, int r)
{
    long long ans = 0;
    int bl = __lg(r - l + 1);
    for (int i = 0; i < n; i++)
    {
        ans += max(B[l][i][bl], B[r - (1 << bl) + 1][i][bl]);
    }
    ans -= path[r] - path[l];
    return ans;
}

void Compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    pair<long long, int> best = make_pair(LLONG_MIN, -1);
    int mid = (l + r) >> 1;
    for (int k = optl; k <= min(optr, mid); k++)
    {
        best = max(best, {C(k, mid), k});
    }

    dp[mid] = best.first;
    int opt = best.second;
    Compute(l, mid - 1, optl, opt); // mid is already calculated
    Compute(mid + 1, r, opt, optr);
}

int main()
{
    cin >> m >> n;
    path.resize(m);
    path[0] = 0;
    B.resize(m, vector<vector<long long>>(n, vector<long long>(__lg(m) + 1)));
    long long ans = 0;
    for (int i = 1; i < m; i++)
    {
        cin >> path[i];
        path[i] += path[i - 1];
    }
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> B[i][j][0];
        }
    }
    dp.assign(m, 0);
    for (int j = 0; j < n; j++)
    {
        for (int k = 1; k < (int)(__lg(m) + 1); k++)
        {
            for (int i = 0; i + (1 << (k - 1)) < m; i++)
            {
                B[i][j][k] = max(B[i][j][k - 1], B[i + (1 << (k - 1))][j][k - 1]);
            }
        }
    }
    Compute(0, m - 1, 0, m - 1);
    for(int i=0; i<m; i++){
        ans = max(ans, dp[i]);
    //    cout << dp[i] << " ";
    }
    cout << ans;
}