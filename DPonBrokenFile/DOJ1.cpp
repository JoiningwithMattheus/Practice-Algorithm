#include <bits/stdc++.h>
using namespace std;
const int maxn = 4;
int n, m, I, J;
int K;
// #define vv vector<vector<long long>>
using ll = long long;
int S;

static ll base_normal[maxn][16][16] = {0};
static ll base_blocked[maxn][4][16][16] = {0};

// void Mul(const ll a[16][16], const ll b[16][16], ll res[16][16])
// {
//     fill(res, res + 16, 0);
//     for (int i = 0; i < 16; i++)
//     {
//         for (int k = 0; k < 16; k++)
//         {
//             if (a[i][k])
//                 for (int j = 0; j < 16; j++)
//                 {
//                     if (b[k][j])
//                         res[i][j] = (res[i][j] + a[i][k] * b[k][j] % K) % K;
//                 }
//         }
//     }
// }

// vv mat_pow(vv a, int exp)
// {
//     vv res(S, vector<long long>(S, 0));
//     for (int i = 0; i < S; i++)
//     {
//         res[i][i] = 1;
//     }
//     while (exp)
//     {
//         if (exp & 1)
//             res = Mul(res, a);
//         a = Mul(a, a);
//         exp >>= 1;
//     }
//     return res;
// }

void calc(int x, int i, int ori_mask, int mask, int next_mask, ll M[16][16])
{
    if (x == i)
    {
        M[next_mask][ori_mask]++;
        return;
    }
    if (mask & (1 << x))
    {
        calc(x + 1, i, ori_mask, mask, next_mask, M);
    }
    else
    {
        calc(x + 1, i, ori_mask, mask /*| (1 << x)*/, next_mask | (1 << x), M);
        if (x + 1 < i && !(mask & (1 << (x + 1))))
        {
            calc(x + 2, i, ori_mask, mask /*| (1 << x) | (1 << (x + 1))*/, next_mask, M);
        }
    }
}
int main()
{
    // floating point exception -> modulo 0
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int i = 0; i < maxn; i++)
    {
        S = 1 << (i + 1);
        for (int mask = 0; mask < S; mask++)
        {
            calc(0, i + 1, mask, mask, 0, base_normal[i]);
            for (int b = 0; b < (i + 1); b++)
            {
                if (!(mask & (1 << b)))
                {
                    calc(0, i + 1, mask, mask | (1 << b), 0, base_blocked[i][b]);
                }
            }
        }
    }
    int test;
    cin >> test;
    while (test--)
    {
        cin >> n >> m >> I >> J >> K;
        I--, J--;
        if ((((ll)n * m - 1) & 1) || (K == 1))
        {
            cout << 0 << "\n";
            continue;
        }
        S = 1 << n;

        int maxB = 1;
        int e1 = J, e2 = m - J - 1;

        while ((1LL << maxB) <= max(e1, e2))
            maxB++;

        ll TP[50][16][16];
        for (int b = 0; b < maxB; b++)
        {
            for (int i = 0; i < S; i++)
            {
                for (int j = 0; j < S; j++)
                {
                    TP[b][i][j] = 0;
                }
            }
        }
        for (int r = 0; r < S; r++)
            for (int c = 0; c < S; c++)
                TP[0][r][c] = base_normal[n - 1][r][c] % K;
        for (int b = 1; b < maxB; b++)
        {
            // for (int i = 0; i < S; i++)
            //     for (int j = 0; j < S; j++)
            //         TP[b][i][j] = 0;
            for (int i = 0; i < S; i++)
            {
                for (int k = 0; k < S; k++)
                {
                    ll a = TP[b - 1][i][k];
                    if (!a)
                        continue;
                    for (int j = 0; j < S; j++)
                    {
                        ll bb = TP[b - 1][k][j];
                        if (!bb)
                            continue;
                        TP[b][i][j] = (TP[b][i][j] + a * bb % K) % K;
                    }
                }
            }
        }

        ll v[16] = {0}, tmp[16];
        v[0] = 1;
        ll e = e1;
        int bit = 0;
        while (e)
        {
            if (e & 1)
            {
                for (int i = 0; i < S; i++)
                {
                    ll s = 0;
                    for (int j = 0; j < S; j++)
                        if (TP[bit][i][j] && v[j])
                        {
                            s += TP[bit][i][j] * v[j] % K;
                            s %= K;
                        }
                    tmp[i] = s % K;
                }
                swap(v, tmp);
            }
            e >>= 1;
            bit++;
        }

        for (int i = 0; i < S; i++)
        {
            ll s = 0;
            for (int j = 0; j < S; j++)
            {
                if (base_blocked[n - 1][I][i][j] && v[j])
                {
                    s += base_blocked[n - 1][I][i][j] * v[j] % K;
                    s %= K;
                }
            }
            tmp[i] = s;
        }
        swap(v, tmp);

        e = e2, bit = 0;

        while (e)
        {
            if (e & 1)
            {
                for (int i = 0; i < S; i++)
                {
                    ll s = 0;
                    for (int j = 0; j < S; j++)
                        if (TP[bit][i][j] && v[j])
                        {
                            s += TP[bit][i][j] * v[j] % K;
                            s %= K;
                        }
                    tmp[i] = s % K;
                }
                swap(v, tmp);
            }
            e >>= 1;
            bit++;
        }

        cout << v[0] % K << "\n";
    }
}
