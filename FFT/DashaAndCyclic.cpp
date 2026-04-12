#include <bits/stdc++.h>
using namespace std;
const int MAXM = 400;
using bs = bitset<400>;
bs rotate_right(bs &bits, int y, int m, bs &mask)
{
    y %= m;
    if (y == 0)
        return bits & mask;
    return ((bits >> y) | (bits << (m - y))) & mask;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<char>> T(n, vector<char>(m));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> T[i][j];
        }
    }
    int r, c;
    cin >> r >> c;
    vector<vector<char>> P(r, vector<char>(c));
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            cin >> P[i][j];
        }
    }

    vector<vector<bs>> G(26, vector<bs>(n));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            int ch = T[i][j] - 'a';
            G[ch][i].set(j);
        }
    }

    bs mask;
    for (int i = 0; i < m; i++)
    {
        mask.set(i);
    }
    vector<bs> R(n, mask);
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (P[i][j] == '?')
                continue;
            int ch = P[i][j] - 'a';
            for (int u = 0; u < n; u++)
            {
                int src = (u + i) % n;
                R[u] &= rotate_right(G[ch][src], j, m, mask);
            }
        }
    }

    for (auto x : R)
    {
        for (int i = 0; i < m; i++)
        {
            if (x.test(i))
            {
                cout << 1;
            }
            else
            {
                cout << 0;
            }
        }
        cout << "\n";
    }
}