#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll gcd_extended(ll a, ll b, ll &x, ll &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll g = gcd_extended(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return g;
}

ll mod_inv(ll a, ll m)
{
    ll x, y;
    ll g = gcd_extended(a, m, x, y);
    return (x % m + m) % m;
}

struct Congruence
{
    ll a, m;
};

ll CRT(vector<Congruence> const &con)
{
    ll M = 1;
    for (auto &c : con)
    {
        M *= c.m;
    }

    ll G = 0;

    for (auto &c : con)
    {
        ll M_i = M / c.m;
        ll N_i = mod_inv(M_i, c.m);

        G = (G + c.a * M_i % M * N_i) % M;
    }

    return G;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, n, m;
    if (!(cin >> T >> n >> m))
        return 0;
    vector<int> moduli = {5, 7, 9, 11, 13, 16, 17};
    const int nights = 7;
    const int Wm = 18;
    while (T--)
    {
        vector<Congruence> Con(nights);

        for (int j = 0; j < nights; j++)
        {
            int m_j = moduli[j];
            for (int i = 0; i < Wm; i++)
            {
                if (i)
                    cout << ' ';
                cout << m_j;
            }
            cout << "\n"
                 << flush;

            vector<int> obs(Wm);

            ll S = 0;

            for (int i = 0; i < Wm; i++)
            {
                if (!(cin >> obs[i]))
                    return 0;
                S += obs[i];
            }
            if (obs[0] == -1)
                return 0;

            Con[j].a = (S % m_j + m_j) % m_j;
            Con[j].m = m_j;
        }

        ll G = CRT(Con);
        if (G == 0)
            G = 1;

        cout << G << "\n"
             << flush;

        int verdict;
        if (!(cin >> verdict))
            return 0;
        if (verdict == -1)
            return 0;
    }
}