#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int n = 5;
const int S = 1 << n;

ll base_normal[S][S] = {0}, base_blocked[n][S][S] = {0};

void calc(int x, int ori_mask, int mask, int next_mask, ll M[S][S])
{
    if (x == n)
    {
        M[next_mask][ori_mask]++;
        return;
    }
    if (mask & (1 << x))
    {
        calc(x + 1, ori_mask, mask, next_mask, M);
    }
    else
    {
        calc(x + 1, ori_mask, mask | (1 << x), next_mask | (1 << x), M);
        if (x + 1 < n && !(mask & (1 << (x + 1))))
            calc(x + 2, ori_mask, mask | (1 << x) | (1 << (x + 1)), next_mask, M);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int mask = 0; mask < S; mask++)
    {
        calc(0, mask, mask, 0, base_normal);
        for (int b = 0; b < n; b++)
        {
            if (!(mask & (1 << b)))
            {
                calc(0, mask, mask | (1 << b), 0, base_blocked[b]);
            }
        }
    }

    const int MOD = 1000000007;

    vector<vector<pair<ll, ll>>> sparseA(S);
    for (int i = 0; i < S; i++)
    {
        for (int j = 0; j < S; j++)
        {
            ll v = base_normal[i][j] % MOD;
            if (v) // for optimization
                sparseA[i].push_back({j, v});
        }
    }

    int test;
    cin >> test;
    struct Query
    {
        int m, I, J;
    };

    vector<Query> qs;
    qs.reserve(test); // not S

    int maxE;

    while (test--)
    {
        int m;
        cin >> m;
        char c;
        int J;
        cin >> c >> J;
        int I = c - 'A';
        J--;
        if ((5 * m - 1) % 2 == 0)
            qs.push_back({m, I, J});
        maxE = max(maxE, max(J, m - J - 1)); // compare with maxE too
    }

    // Precompute u[e] = A^e * e0 for e=0..maxE
    vector<vector<ll>> v(maxE + 1, vector<ll>(S, 0));
    v[0][0] = 1;
    for (int i = 1; i <= maxE; i++)
    {
        auto &prev = v[i - 1];
        auto &cur = v[i];
        for (int j = 0; j < S; j++)
        {
            ll s = 0;
            for (auto &pr : sparseA[j])
            {
                s += prev[pr.first] * pr.second % MOD;
                s %= MOD;
            }
            cur[j] = s;
        }
    }

    // Precompute r[e] = (A^e)^T * e0 for e=0..maxE
    vector<vector<ll>> r(maxE + 1, vector<ll>(S, 0));
    r[0][0] = 1;

    for (int e = 1; e <= maxE; e++)
    {
        auto pre = r[e - 1];
        auto &cur = r[e];
        for (int i = 0; i < S; i++)
        {
            for (auto &pr : sparseA[i])
            {
                cur[pr.first] = (cur[pr.first] + pre[i] * pr.second % MOD) % MOD;
            }
        }
    }

    // z[I][e] = B_I^T * r[e] for I = 0..n-1, e=0..maxE
    vector<vector<vector<ll>>> z(n, vector<vector<ll>>(maxE + 1, vector<ll>(S, 0)));

    for (int b = 0; b < n; b++)
    {
        for (int e = 0; e <= maxE; e++)
        {
            auto &rv = r[e];
            auto &zbe = z[b][e];
            for (int i = 0; i < S; i++)
            {
                ll s = 0;
                // zbe = sumj B[b][j][i] * rv[j] (B^T * r)
                for (int j = 0; j < S; j++)
                {
                    s += base_blocked[b][j][i] * rv[j];
                }
                zbe[i] = s % MOD;
            }
        }
    }

    for (auto &q : qs)
    {
        int m = q.m;
        int I = q.I;
        int J = q.J;
        int e1 = J;
        int e2 = m - J - 1;

        if ((5 * m - 1) % 2)
        {
            cout << "0\n";
            continue;
        }

        auto ve = v[e1];
        auto ze = z[I][e2];

        int ans = 0;
        for (int i = 0; i < S; i++)
        {
            ans = (ans + ve[i] * ze[i] % MOD) % MOD;
        }
        cout << ans << "\n";
    }
    return 0;
}
