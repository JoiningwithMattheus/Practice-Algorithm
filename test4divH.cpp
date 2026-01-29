#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Fenwick
{
    int n;
    vector<int> bit;
    Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
    void reset(int m)
    {
        n = m;
        bit.assign(n + 1, 0);
    }
    void add(int idx, int val)
    {
        for (; idx <= n; idx += idx & -idx)
            bit[idx] += val;
    }
    int sum(int idx) const
    {
        int r = 0;
        for (; idx > 0; idx -= idx & -idx)
            r += bit[idx];
        return r;
    }
    int lower_bound(int target) const
    {
        if (target <= 0)
            return 0;
        int idx = 0;
        int bitMask = 1;
        while (bitMask <= n)
            bitMask <<= 1;
        for (int k = bitMask; k; k >>= 1)
        {
            if (idx + k <= n && bit[idx + k] < target)
            {
                idx += k;
                target -= bit[idx];
            }
        }
        if (idx + 1 > n)
            return n + 1;
        return idx + 1;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        int k;
        cin >> n >> k;
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> a[i];

        vector<ll> pref(n + 1, 0);
        for (int i = 1; i <= n; i++)
            pref[i] = pref[i - 1] + a[i];

        vector<ll> baseT(n + 1);
        for (int j = 1; j <= n; j++)
            baseT[j] = a[j] - pref[j - 1];

        vector<int> X(n + 2, 0);
        for (int pos = n - 1; pos >= 0; --pos)
        {
            if (pos == n - 1)
            {
                X[pos] = (baseT[n] > 0 ? 1 : 0);
            }
            else if (pos >= 0)
            {
                X[pos] = X[pos + 1] + ((pos + 1 <= n && baseT[pos + 1] > 0) ? 1 : 0);
            }
        }
        vector<int> Xpos(n + 2, 0);
        for (int i = 1; i <= n; i++)
        {
            // number of j in [i+1..n] with baseT>0
            if (i <= n - 1)
                Xpos[i] = X[i];
            else
                Xpos[i] = 0;
        }

        vector<pair<ll, int>> vt;
        vt.reserve(n);
        for (int j = 1; j <= n; j++)
            vt.emplace_back(baseT[j], j);
        sort(vt.begin(), vt.end(), [](const pair<ll, int> &p1, const pair<ll, int> &p2)
             {
            if(p1.first != p2.first) return p1.first > p2.first;
            return p1.second < p2.second; });

        vector<int> idxs(n);
        for (int i = 0; i < n; i++)
            idxs[i] = i + 1;
        sort(idxs.begin(), idxs.end(), [&](int i, int j)
             {
            if(a[i] != a[j]) return a[i] > a[j];
            return i < j; });

        Fenwick bit(n);
        int ptr = 0;

        vector<int> ans(n + 1, 0);

        for (int id : idxs)
        {
            ll threshold = a[id];
            while (ptr < n && vt[ptr].first > threshold)
            {
                int position = vt[ptr].second;
                bit.add(position, 1);
                ++ptr;
            }

            int cnt2 = Xpos[id];

            int total_good = 0;

            int need0 = (a[id] <= pref[id - 1]) ? 1 : 0;
            if (need0 + cnt2 <= k)
                ++total_good;

            if (id > 1)
            {
                int total_gt = bit.sum(id - 1);

                int b;
                {
                    auto it = lower_bound(pref.begin(), pref.begin() + (id - 1), a[id]);
                    if (it == pref.begin() + (id - 1))
                        b = id;
                    else
                    {
                        int t = int(it - pref.begin());
                        b = t + 1; // pos = t+1
                        if (b < 1)
                            b = 1;
                        if (b > id)
                            b = id;
                    }
                }
                long long R0 = (long long)total_gt + cnt2 - k;
                long long R1 = R0 + 1;

                int idx0;
                if (R0 <= 0)
                    idx0 = 0;
                else
                {
                    int lb = bit.lower_bound((int)R0);
                    if (lb == n + 1)
                        idx0 = n + 1;
                    else
                        idx0 = lb;
                }
                int idx1;
                if (R1 <= 0)
                    idx1 = 0;
                else
                {
                    int lb = bit.lower_bound((int)R1);
                    if (lb == n + 1)
                        idx1 = n + 1;
                    else
                        idx1 = lb;
                }

                if (b - 1 >= 1)
                {
                    int segL = 1, segR = b - 1;
                    int startPos;
                    if (R0 <= 0)
                        startPos = segL;
                    else
                    {
                        if (idx0 == n + 1 || idx0 > segR)
                            startPos = segR + 1; // none
                        else
                            startPos = max(segL, idx0 + 1);
                    }
                    if (startPos <= segR)
                        total_good += (segR - startPos + 1);
                }
                if (b <= id - 1)
                {
                    int segL = b, segR = id - 1;
                    int startPos;
                    if (R1 <= 0)
                        startPos = segL;
                    else
                    {
                        if (idx1 == n + 1 || idx1 > segR)
                            startPos = segR + 1;
                        else
                            startPos = max(segL, idx1 + 1);
                    }
                    if (startPos <= segR)
                        total_good += (segR - startPos + 1);
                }
            }

            if (id < n)
            {
                int b2;
                {
                    ll target = 2LL * a[id];
                    auto it = lower_bound(pref.begin() + (id + 1), pref.begin() + (n + 1), target);
                    if (it == pref.begin() + (n + 1))
                        b2 = n + 1;
                    else
                        b2 = int(it - pref.begin());
                }
                auto findPosLE = [&](int lo, int hi, int thresh) -> int
                {
                    if (lo > hi)
                        return hi + 1;
                    int L = lo, R = hi, ans = hi + 1;
                    while (L <= R)
                    {
                        int mid = (L + R) >> 1;
                        if (Xpos[mid] <= thresh)
                        {
                            ans = mid;
                            R = mid - 1;
                        }
                        else
                            L = mid + 1;
                    }
                    return ans;
                };
                int segL = id + 1, segR = n;
                int p0 = findPosLE(segL, segR, k);
                int p1 = findPosLE(segL, segR, k - 1);

                int left1 = segL;
                int right1 = min(segR, b2 - 1);
                if (left1 <= right1)
                {
                    int start = max(left1, p0);
                    if (start <= right1)
                        total_good += (right1 - start + 1);
                }
                int left2 = max(segL, b2);
                int right2 = segR;
                if (left2 <= right2)
                {
                    int start = max(left2, p1);
                    if (start <= right2)
                        total_good += (right2 - start + 1);
                }
            }

            ans[id] = total_good;
        }

        for (int i = 1; i <= n; i++)
        {
            cout << ans[i] << (i == n ? '\n' : ' ');
        }
    }
    return 0;
}
