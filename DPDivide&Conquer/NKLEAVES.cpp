#include <bits/stdc++.h>
using namespace std;

using ll = long long;
vector<ll> dp_cur, dp_before;
vector<ll> arr;
vector<ll> cost, pref;

ll C(int l, int r)
{
    l++, r++;
    return pref[r] - pref[l] - (l - 1) * (cost[r] - cost[l]);
}

void compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    pair<ll, int> best = {LLONG_MAX / 10, -1}; // PAY ATTENTION TO DOUBLE
    for (int k = optl; k <= min(mid, optr); k++)
    {
        // if (mid == 4)
        // {
        //     cout << (k ? dp_before[k - 1] : 0) << " " << C(k, mid) << "\n";
        // }
        best = min(best, {(k ? dp_before[k - 1] : 0) + C(k, mid), k});
    }
    dp_cur[mid] = best.first;
    int opt = best.second;
    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}

int main()
{
    int n, k;
    cin >> n >> k;
    arr.resize(n);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    dp_before.resize(n);
    dp_cur.resize(n);
    cost.resize(n + 1, 0);
    pref.resize(n + 1, 0);

    for (int i = 0; i < n; i++)
    {
        cost[i + 1] = cost[i] + arr[i];
        pref[i + 1] = arr[i] * i + pref[i];
        dp_before[i] = pref[i + 1];
    }

    for (int i = 1; i < k; i++)
    {
        compute(i, n - 1, i, n - 1);
        dp_before = dp_cur;
    }
    cout << dp_before[n - 1];
    // for (int i = 0; i < n; i++)
    // {
    //     cout << dp_before[i] << " ";
    // }
    // cost.assign(n, vector<ll>(n, 0));
    // pref.assign(n+1, vector<ll>(n+1, 0));

    // for (int i = 0; i < n; i++)
    // {
    //     for (int j = 0; j < n; j++)
    //     {
    //         cost[i][j] = arr[j] * i;
    //         pref[i+1][j] = pref[i][j] + cost[i][j];
    //     }
    // }
}