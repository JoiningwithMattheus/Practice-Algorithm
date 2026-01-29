#include <algorithm>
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
        int n, h, l;
        cin >> n >> h >> l;
        vector<int> a(n);
        for (int i = 0; i < n; i++)
        {
            cin >> a[i];
        }
        sort(a.begin(), a.end());
        auto maxh = lower_bound(a.begin(), a.end(), h);
        int mh = *maxh;
        while (mh > h)
        {
            mh = *(--maxh);
        }
        while (mh == *(maxh + 1))
        {
            mh = *(++maxh);
        }
        auto maxl = lower_bound(a.begin(), a.end(), l);
        int ml = *maxl;
        while (ml > l)
        {
            ml = *(--maxl);
        }

        while (ml == *(maxl + 1))
        {
            ml = *(++maxl);
        }
        if (maxl < a.begin() || maxh < a.begin())
        {
            cout << 0 << "\n";
            continue;
        }
        // cout << mh << " " << ml << "\n";
        // cout << maxh - a.begin() << " " << maxl - a.begin() << "\n";
        if (ml > mh)
        {
            swap(maxl, maxh);
            swap(ml, mh);
        }
        int posh = maxh - a.begin() + 1;
        int posl = maxl - a.begin() + 1;
        if (posh / 2 >= posl)
        {
            cout << posl << "\n";
        }
        else
        {
            cout << posh / 2 << "\n";
        }
    }
}
// 2 2 2 2 3 4 4
// 1 3 4 4 5 6 10 || 3 6