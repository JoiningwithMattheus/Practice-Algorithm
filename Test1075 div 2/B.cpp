#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        int64 x;
        cin >> n >> x;
        int64 base = 0;
        int64 best_gain = LLONG_MIN;
        for (int i = 0; i < n; ++i)
        {
            int64 a, b, c;
            cin >> a >> b >> c;
            base += (b - 1) * a;
            int64 gain = b * a - c;
            best_gain = max(best_gain, gain);
        }

        if (base >= x)
        {
            cout << 0 << '\n';
        }
        else if (best_gain <= 0)
        {
            cout << -1 << '\n';
        }
        else
        {
            int64 need = x - base;
            int64 rolls = (need + best_gain - 1) / best_gain;
            cout << rolls << '\n';
        }
    }
    return 0;
}
