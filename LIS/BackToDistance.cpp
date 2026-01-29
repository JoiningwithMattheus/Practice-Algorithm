#include <bits/stdc++.h>
using namespace std;
int main()
{
    int test;
    cin >> test;
    for (int t = 1; t <= test; t++)
    {
        int n;
        cin >> n;
        vector<int> a(n + 1), b(n + 1), pos(n + 1), posa(n + 1);

        for (int i = 1; i <= n; i++)
        {
            cin >> a[i];
            posa[a[i]] = i;
        }

        for (int i = 1; i <= n; i++)
        {
            cin >> b[i];
        }

        for (int i = 1; i <= n; i++)
        {
            pos[i] = posa[b[i]];
            // cout << pos[i] << " ";
        }
        // cout << "\n";

        vector<int> d;
        d.reserve(n);

        for (int i = 1; i <= n; i++)
        {
            auto it = lower_bound(d.begin(), d.end(), pos[i]);
            if (it == d.end())
                d.push_back(pos[i]);
            else
                *it = pos[i];
        }
        cout << "Case " << t << ": " << 2 * n - 2 * d.size() << "\n";
    }
}
/*
1 3 5 4 2
1 5 4 3 2
1 3 4 2 5
*/