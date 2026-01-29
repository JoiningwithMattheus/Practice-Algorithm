#include <bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> slot(n), vol(n), profit(n);
    vector<pair<int, int>> truck(m);
    for (int i = 0; i < n; i++)
    {
        cin >> slot[i] >> vol[i] >> profit[i];
    }
    int W = 0;
    for (int i = 0; i < m; i++)
    {
        cin >> truck[i].first >> truck[i].second;
        W = max(W, truck[i].first);
    }
    long long ans = LLONG_MIN;
    vector<long long> f_prev(W + 1, 0), f_cur(W + 1, 0);
    for (int i = 0; i < n; i++)
    {
        if (vol[i] > 5e3)
            continue;
        for (int j = 0; j < vol[i]; j++) // residue y
        {
            int Xmax = (W - j) / vol[i];
            deque<int> dq;
            for (int x = 0; x <= Xmax; x++)
            {
                int index = x * vol[i] + j;
                long long Gx = f_prev[index] - 1LL * profit[i] * x;
                while (!dq.empty() && (f_prev[dq.back() * vol[i] + j] - 1LL * dq.back() * profit[i]) <= Gx)
                {
                    dq.pop_back(); // only take the maximum
                }
                dq.push_back(x); //!!!
                while (!dq.empty() && dq.front() < (x - slot[i]))
                    dq.pop_front();
                if (!dq.empty())
                {
                    int t = dq.front();
                    f_cur[index] = f_prev[t * vol[i] + j] + 1LL * profit[i] * x - 1LL * profit[i] * t;
                }
            }
        }
        f_cur.swap(f_prev);
    }
    for (auto [w, cost] : truck)
    {
        ans = max(ans, f_prev[w] - cost);
    }
    cout << ans;
}