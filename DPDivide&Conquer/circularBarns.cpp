#include <bits/stdc++.h>
using namespace std;

using ll = long long;
vector<ll> dp_cur, dp_before;
vector<ll> arr;
vector<ll> cost, pref;

ll C(int l, int r)
{
    l++, r++;
    return pref[r] - pref[l - 1] - l * 1LL * (cost[r] - cost[l - 1]);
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
    ifstream input("cbarn.in");
    ofstream output("cbarn.out");
    int n, k;
    input >> n >> k;
    arr.resize(n * 2);
    for (int i = 0; i < n; i++)
    {
        input >> arr[i];
        arr[i + n] = arr[i];
    }

    dp_before.resize(2 * n, 0);
    dp_cur.resize(2 * n, 0);
    cost.resize(2 * n + 1, 0);
    pref.resize(2 * n + 1, 0);

    for (int i = 0; i < 2 * n; i++)
    {
        cost[i + 1] = cost[i] + arr[i];
        pref[i + 1] = arr[i] * (i + 1) + pref[i];
    }

    ll bestAns = LLONG_MAX;
    for (int s = 0; s < n; s++)
    {
        for (int i = 0; i < n; i++)
        {
            dp_before[i + s] = C(s, i + s);
            // cout <<
        }
        for (int i = 1; i < k; i++)
        {
            compute(s, n - 1 + s, s, n - 1 + s);
            dp_before = dp_cur;
        }
        bestAns = min(bestAns, dp_before[s + n - 1]);
    }
    output << bestAns << "\n";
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