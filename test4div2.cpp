#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<unordered_map<int, int>> freq(n);
        vector<int> mex(n), nextmex(n);
        unordered_map<int, ll> addInc;
        unordered_map<int, ll> cnt;
        ll totalElems = 0;
        ll totMex = 0;
        ll sum = 0;

        for (int i = 0; i < n; i++)
        {
            int li;
            cin >> li;
            totalElems += li;
            for (int j = 0; j < li; j++)
            {
                int x;
                cin >> x;
                freq[i][x]++;
                cnt[x]++;
            }
        }

        for (int i = 0; i < n; i++)
        {
            int m = 0;
            while (freq[i].count(m))
                ++m;
            mex[i] = m;
            totMex += m;
            int nm = m + 1;
            while (freq[i].count(nm))
                ++nm;
            nextmex[i] = nm;
            addInc[m] += (ll)(nm - m);

            for (auto &p : freq[i])
            {
                int v = p.first;
                int f = p.second;
                if (f == 1 && v < m)
                {
                    sum += (ll)(v - m);
                }
            }
        }

        ll sum_deltas = 0;
        for (auto &p : cnt)
        {
            int v = p.first;
            ll c = p.second;
            auto it = addInc.find(v);
            if (it != addInc.end())
                sum_deltas += c * it->second;
        }
        sum_deltas += (ll)(n - 1) * sum;

        ll total_ops = totalElems * (ll)(n - 1);
        ll ans = totMex * total_ops + sum_deltas;
        cout << ans << "\n";
    }
    return 0;
}
