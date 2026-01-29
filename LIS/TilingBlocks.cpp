#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    while (true)
    {
        cin >> n;
        if (n == 0)
        {
            cout << "*\n";
            break;
        }
        vector<pair<int, int>> a(n);
        for (int i = 0; i < n; i++)
        {
            cin >> a[i].first >> a[i].second;
        }

        sort(a.begin(), a.end());
        vector<int> d;
        d.reserve(n);

        for (int i = 0; i < n; i++)
        {
            auto it = upper_bound(d.begin(), d.end(), a[i].second);
            if (it == d.end())
            {
                d.push_back(a[i].second);
            }
            else
            {
                *it = a[i].second;
            }
        }
        cout << d.size() << "\n";
    }
}