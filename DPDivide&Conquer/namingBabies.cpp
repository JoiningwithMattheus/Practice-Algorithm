#include <bits/stdc++.h>
using namespace std;

using ll = long long;
vector<ll> dp_cur, dp_before;
vector<int> pos(30);
vector<ll> cost, pref, pre;

ll C(int l, int r)
{
    l++, r++;
    return (pref[r] - pref[l - 1]) - (l - 1) * (pre[r] - pre[l - 1]) - (cost[r] - cost[l - 1]);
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
    int T;
    cin >> T;
    for (int test = 1; test <= T; test++)
    {
        pos.assign(30, 0);
        int n, k;
        string alpha;
        cin >> alpha >> k;
        for (int i = 0; i < (int)alpha.size(); i++)
        {
            pos[alpha[i] - 'a'] = i;
        }
        string s;
        cin >> s;
        n = s.size();

        dp_before.resize(n);
        dp_cur.resize(n);
        cost.resize(n + 1, 0);
        pref.resize(n + 1, 0);
        pre.resize(n + 1, 0);

        for (int i = 0; i < n; i++)
        {
            cost[i + 1] = cost[i] + pos[s[i] - 'a'] * pos[s[i] - 'a'];
            pre[i + 1] = pre[i] + pos[s[i] - 'a'];
            pref[i + 1] = pos[s[i] - 'a'] * i + pref[i];
            // cout << "cost " << cost[i + 1] << " pre " << pre[i + 1] << " pref " << pref[i + 1] << "\n";
            dp_before[i] = C(0, i);
        }

        // for (int i = 0; i < n; i++)
        // {
        //     cout << dp_before[i] << " ";
        // }

        for (int i = 1; i < k; i++)
        {
            compute(i, n - 1, i, n - 1);
            dp_before = dp_cur;
        }
        cout << "Case " << test << ": " << dp_before[n - 1] << "\n";
    }
}
/*
1
abcdefghijklmnopqrstuvwzyx 2
abazz
*/