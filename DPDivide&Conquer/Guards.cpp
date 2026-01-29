#include <bits/stdc++.h>
using namespace std;
vector<long long> dp_cur, dp_before, val, pre;

long long C(int l, int r)
{
    return (pre[r + 1] - pre[l]) * (r - l + 1);
}

void compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    pair<long long, int> best = {LLONG_MAX, -1};
    for (int i = optl; i <= min(mid, optr); i++)
    {
        best = min(best, {(i ? dp_before[i - 1] : 0) + C(i, mid), i});
    }
    dp_cur[mid] = best.first;
    compute(l, mid - 1, optl, best.second);
    compute(mid + 1, r, best.second, optr);
}
int main()
{
    int n, k;
    cin >> n >> k;
    val.resize(n);
    dp_before.resize(n);
    dp_cur.resize(n);
    pre.resize(n + 1, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> val[i];
        pre[i + 1] = pre[i] + val[i];
    }
    for (int i = 0; i < n; i++)
    {
        dp_before[i] = C(0, i);
    }
    for (int i = 1; i < k; i++)
    {
        compute(i, n - 1, i, n - 1);
        dp_before = dp_cur;
        // for (int j = 0; j < n; j++)
        // {
        //     cout << dp_before[j] << " ";
        // }
        // cout << "\n";
    }
    cout << dp_before[n - 1];
}