#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    vector<int> d;
    for (int i = 0; i < n; i++)
    {
        int c = a[i] - i;
        if (c <= 0)
            continue;
        auto j = upper_bound(d.begin(), d.end(), c);
        if (j == d.end())
        {
            d.push_back(c);
        }
        else
        {
            *j = c;
        }
    }
    // for (int i = 0; i < (int)d.size(); i++)
    // {
    //     cout << d[i] << "\n";
    // }
    /*
        a[j] - a[i] >= j-i
        a[j] - j >= a[i] - i => LNDS
    */
    cout << n - d.size();
}