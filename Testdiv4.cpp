#include <bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T))
        return 0;
    while (T--)
    {
        int n, m, k;
        cin >> n >> m >> k;
        vector<long long> a(n), b(m);
        for (int i = 0; i < n; i++)
            cin >> a[i];
        for (int i = 0; i < m; i++)
            cin >> b[i];
        string s;
        cin >> s;
        vector<int> D(k + 1);
        D[0] = 0;
        for (int i = 1; i <= k; i++)
            D[i] = D[i - 1] + (s[i - 1] == 'L' ? -1 : 1);
        int offset = k;
        vector<int> first(2 * k + 1, -1);
        for (int i = 1; i <= k; i++)
        {
            int idx = D[i] + offset;
            if (first[idx] == -1)
                first[idx] = i - 1;
        }

        sort(b.begin(), b.end());
        vector<int> time(k, 0);

        for (int i = 0; i < n; i++)
        {
            auto it = lower_bound(b.begin(), b.end(), a[i]);
            int left = INT_MIN, right = INT_MIN;
            if (it != b.end())
            {
                right = *it - a[i];
            }
            if (it != b.begin())
            {
                --it;
                left = *it - a[i];
            }

            int best = INT_MAX;

            if (left != INT_MIN)
            {
                int idx = left + offset;
                if (idx >= 0 && idx < (int)first.size() && first[idx] != -1)
                {
                    best = min(best, first[idx]);
                }
            }

            if (right != INT_MIN)
            {
                int idx = right + offset;
                if (idx >= 0 && idx < (int)first.size() && first[idx] != -1)
                {
                    best = min(best, first[idx]);
                }
            }

            if (best != INT_MAX)
            {
                time[best]++;
            }
        }
        int ans = n;
        for (int i = 0; i < k; i++)
        {
            ans = ans - time[i];
            cout << ans << " ";
        }
        cout << "\n";
    }
    return 0;
}
