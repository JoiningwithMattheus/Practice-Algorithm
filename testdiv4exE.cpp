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
        long long h;
        cin >> n >> m >> h;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i)
            cin >> a[i];

        vector<long long> delta(n, 0);
        vector<int> ver(n, 0);
        int cur_ver = 1;

        for (int i = 0; i < m; ++i)
        {
            int pos;
            long long c;
            cin >> pos >> c;
            --pos;
            if (ver[pos] != cur_ver)
            {
                ver[pos] = cur_ver;
                delta[pos] = 0;
            }
            delta[pos] += c;
            if (a[pos] + delta[pos] > h)
            {
                ++cur_ver;
            }
        }

        for (int i = 0; i < n; ++i)
        {
            if (i)
                cout << ' ';
            if (ver[i] == cur_ver)
                cout << (a[i] + delta[i]);
            else
                cout << a[i];
        }
        cout << '\n';
    }
    return 0;
}
