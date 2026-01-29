#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// ll egcd(ll a, ll b, ll &x, ll &y)
// {
//     if (b == 0)
//     {
//         x = 1;
//         y = 0;
//         return a;
//     }
//     ll x1, y1;
//     ll g = egcd(a, b, x1, y1);
//     x = y1;
//     y1 = x1 - y1 * (a / b);
//     return g;
// }
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> need;

    for (int i = 2; i * i <= k; i++)
    {
        int cnt = 0;
        while (k % i == 0)
        {
            cnt++;
            k /= i;
        }
        if (cnt)
            need.push_back({i, cnt});
    }
    if (k > 1)
    {
        need.push_back({k, 1}); // remember last number
    }

    vector<int> c(n);
    for (int &x : c)
    {
        cin >> x;
    }

    for (auto &[a, pw] : need)
    {
        // cout << a << " " << pw << "\n";
        bool ok = false;
        for (int &x : c)
        {
            int cnt = 0; // avoid overcounting
            while (x % a == 0)
            {
                cnt++;
                x /= a;
            }
            if (cnt >= pw)
            {
                ok = true;
                break;
            }
        }
        if (!ok)
        {
            cout << "No\n";
            return 0;
        }
    }
    cout << "Yes\n";
}