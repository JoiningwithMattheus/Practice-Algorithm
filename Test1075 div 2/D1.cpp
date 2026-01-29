#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long MOD = 1000000007LL;

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        long long c;
        string s;
        cin >> n >> c;
        cin >> s;
        if (c == 1)
        {
            cout << "-1\n";
            continue;
        }
        if (s.empty() || s[0] != '1' || s[n - 1] != '1')
        {
            cout << "-1\n";
            continue;
        }

        long long ans_mod = 1;
        long long ans_modc = 1 % c;
        bool zero_modc = false;

        for (int i = 1; i <= n - 1; ++i)
        {
            long long mul;
            if (s[i - 1] == '1')
                mul = 2;
            else
                mul = (long long)(i - 1);

            ans_mod = (long long)((__int128)ans_mod * mul % MOD);

            ans_modc = (long long)((__int128)ans_modc * (mul % c) % c);
        }
        if (ans_modc % c == 0)
        {
            cout << "-1\n";
        }
        else
        {
            cout << (ans_mod % MOD) << "\n";
        }
    }
    return 0;
}
