#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n))
        return 0;

    vector<int> primes;
    vector<pair<int, int>> ps[n + 1];
    bool u[n + 1];
    int rem[n + 1];
    fill(rem, rem + n + 1, -1);
    fill(u, u + n + 1, false); // set it to false, no assumption

    for (int p = 2; p <= n; p++)
    {
        if (u[p])
            continue;
        primes.push_back(p);
        for (int i = p; i <= n; i += p)
        {
            u[i] = true;

            int x = i;
            int a = 0;
            while (x % p == 0)
            {
                x /= p;
                ++a;
            }
            ps[i].push_back({p, a});
        }
    }

    bool nice = true;
    for (int i = 1; i <= n; i++)
    {
        int x;
        cin >> x;
        if (x == -1)
            continue;
        for (auto &pr : ps[i])
        {
            int p = pr.first;
            int pw = pr.second;
            int cur = p;
            for (int j = 1; j <= pw; j++)
            {
                int r = x % cur;
                if (rem[cur] == -1)
                {
                    rem[cur] = r;
                }
                if (rem[cur] != r)
                {
                    nice = false;
                }
                cur *= p;
            }
        }
    }

    if (!nice)
    {
        cout << "0\n";
        return 0;
    }

    ll ans = 1;
    for (int p : primes)
    {
        int cur = 1, a = 0, b = 0;
        while (cur <= (n / p))
        {
            cur *= p;
            a++;
            if (rem[cur] != -1)
            {
                b = a;
            }
        }
        for (int i = 0; i < (a - b); i++)
        {
            ans = ans * p % MOD;
        }
    }

    cout << ans % MOD << '\n';

    return 0;
}
