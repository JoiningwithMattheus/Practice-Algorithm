#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> dp_cur(n), dp_before(n, 0);
    vector<int> arr(n);
    vector<int> cost(n * n, 0);
    vector<int> cnt(n, 0), pref(n, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    for (int r = 0; r < n; r++)
    {
        for (int i = 0; i < r; i++)
        {
            if (arr[i] > arr[r])
                cnt[i]++;
        }
        if (r == 0)
        {
            cost[0] = 0;
            continue;
        }
        pref[0] = cnt[0];
        for (int i = 1; i < r; i++)
        {
            pref[i] = pref[i - 1] + cnt[i];
        }
        int total = pref[r - 1];
        cost[r] = total;
        for (int l = 1; l <= r; l++)
        {
            cost[l * n + r] = total - pref[l - 1];
        }
    }
    // for (int i = 0; i < n; i++)
    // {
    //     vector<int> tails;
    //     tails.reserve(n - i);
    //     for (int j = i; j < n; j++)
    //     {
    //         int x = -arr[j];
    //         auto it = lower_bound(tails.begin(), tails.end(), x);
    //         if (it == tails.end())
    //             tails.push_back(x);
    //         else
    //             *it = x;
    //         LDS[i][j] = tails.size() - 1;
    //     }
    // }
    // cout << LDS[4][5] << "\n";
    // for (int i = 0; i < n; i++)
    // {
    //     cout << LDS[i] << " ";
    // }

    function<void(int, int, int, int)> compute = [&](int l, int r, int optl, int optr)
    {
        if (l > r)
            return;
        int mid = (l + r) >> 1;
        pair<int, int> best = {INT_MAX / 10, -1};
        for (int i = optl; i <= min(optr, mid); i++)
        {
            best = min(best, {(i ? dp_before[i - 1] : 0) + cost[i * n + mid], i});
        }
        dp_cur[mid] = best.first;
        compute(l, mid - 1, optl, best.second);
        compute(mid + 1, r, best.second, optr);
    };
    for (int i = 0; i < n; i++)
    {
        dp_before[i] = cost[i];
        // cout << dp_before[i] << "\n";
    }
    for (int i = 1; i < k; i++)
    {
        compute(0, n - 1, 0, n - 1);
        dp_before = dp_cur;
        // for (int j = 0; j < n; j++)
        // {
        //     cout << dp_before[j] << " ";
        // }
        // cout << "\n";
    }
    // vector<int> brute_opt(n, -1);
    // for (int mid = 0; mid < n; ++mid)
    // {
    //     long long bestv = (1LL << 60);
    //     int bestj = -1;
    //     for (int j = 0; j <= mid; ++j)
    //     {
    //         long long left = (j > 0 ? dp_before[j - 1] : 0LL);
    //         long long cand = left + LDS[j][mid]; // change cost -> LDS if needed
    //         if (cand < bestv)
    //         {
    //             bestv = cand;
    //             bestj = j;
    //         }
    //     }
    //     brute_opt[mid] = bestj;
    // }
    // // check monotonicity
    // bool ok = true;
    // for (int i = 1; i < n; ++i)
    //     if (brute_opt[i] < brute_opt[i - 1])
    //     {
    //         ok = false;
    //         break;
    //     }
    // cerr << "monotone = " << ok << "\n";

    cout << dp_before[n - 1];
}
