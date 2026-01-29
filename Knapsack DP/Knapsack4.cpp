// #include <bits/stdc++.h>
// using namespace std;
// int main()
// {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int t;
//     cin >> t;
//     while (t--)
//     {
//         int n, m;
//         cin >> n >> m;
//         vector<pair<int, int>> list(n + m);
//         int sumW = 0;
//         for (int i = 0; i < (m + n); i++)
//         {
//             cin >> list[i].first >> list[i].second;
//             sumW += list[i].first;
//         }
//         int maxD = 2 * sumW;
//         vector<long long> dp_old(2*sumW + 1, LLONG_MIN/4), dp_new(2*sumW + 1, LLONG_MIN/4);
//         dp_old[sumW] = 0; // this is the offset
//         for (int i = 0; i<(n+m); i++)
//         {
//             auto [w, v] = list[i];
//             dp_new = dp_old;
//             for (int d = 0; d <= maxD; d++)
//             {
//                 // the real_difference of team A, B = d - offset, -sumW <= real_diff <= sumW
//                 if (dp_old[d] == LLONG_MIN/4)
//                     continue;
//                 if (d + w <= maxD)
//                     dp_new[d + w] = max(dp_new[d + w], dp_old[d] + v); // assign to team A
//                 if (d - w >= 0)
//                     dp_new[d - w] = max(dp_new[d - w], dp_old[d] + v);
//             }
//             dp_old.swap(dp_new);
//         }
//         if(dp_old[sumW] < 0) cout << 0 << "\n";
//         else cout << dp_old[sumW] << "\n";
//     }
// }
// /*
#include <bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        int n, m;
        cin >> n >> m;
        vector<pair<int, int>> mathies(n), engineers(m);
        int sumW1 = 0, sumW2 = 0;
        for (int i = 0; i < n; i++)
        {
            cin >> mathies[i].first >> mathies[i].second;
            sumW1 += mathies[i].first;
        }
        for (int i = 0; i < m; i++)
        {
            cin >> engineers[i].first >> engineers[i].second;
            sumW2 += engineers[i].first;
        }
        vector<long long> dp_mathies(sumW1 + 1, LLONG_MIN / 4), dp_engineers(sumW2 + 1, LLONG_MIN / 4);
        dp_mathies[0] = 0, dp_engineers[0] = 0; // this is the offset
        for (int i = 0; i < n; i++)
        {
            for (int j = sumW1; j >= mathies[i].first; j--)
            {
                if (dp_mathies[j-mathies[i].first] != LLONG_MIN / 4)
                    dp_mathies[j] = max(dp_mathies[j], dp_mathies[j - mathies[i].first] + mathies[i].second);
            }
        }
        for (int i = 0; i < m; i++)
        {
            for (int j = sumW2; j >= engineers[i].first; j--)
            {
                if (dp_engineers[j-engineers[i].first] != LLONG_MIN / 4)
                    dp_engineers[j] = max(dp_engineers[j], dp_engineers[j - engineers[i].first] + engineers[i].second);
            }
        }
        int sumW = min(sumW1, sumW2);
        long long ans = 0;
        for (int i = 0; i < sumW; i++)
        {
            ans = max(ans, dp_engineers[i] + dp_mathies[i]);
        }
        cout << ans << "\n";
    }
}
/*
1
3 4
4 7
3 8
2 2
1 4
5 8
1 3
4 4*/