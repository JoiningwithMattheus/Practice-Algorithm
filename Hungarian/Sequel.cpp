#include <bits/stdc++.h>
using namespace std;
const double INF = 1e18;
int main()
{
    while (1)
    {
        int n, m;
        cin >> n >> m;
        if (!n || !m)
        {
            break;
        }
        vector<double> u(n + 1), v(m + 1);
        vector<int> p(m + 1), way(m + 1);
        vector<vector<double>> M(n + 1, vector<double>(m + 1));
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= m; j++)
            {
                cin >> M[i][j];
            }
        }

        for (int i = 1; i <= n; i++)
        {
            p[0] = i;
            int j0 = 0;
            vector<double> minv(m + 1, INF);
            vector<bool> used(m + 1, false);
            do
            {
                used[j0] = true;
                int i0 = p[j0];
                double delta = INF;
                int j1;
                for (int j = 1; j <= m; j++)
                {
                    if (!used[j])
                    {
                        double cur = M[i0][j] - u[i0] - v[j];
                        if (cur < minv[j])
                        {
                            minv[j] = cur;
                            way[j] = j0;
                        }
                        if (minv[j] < delta)
                        {
                            delta = minv[j];
                            j1 = j;
                        }
                    }
                }
                for (int j = 0; j <= m; j++)
                {
                    if (used[j])
                    {
                        u[p[j]] += delta;
                        v[j] -= delta;
                    }
                    else
                    {
                        minv[j] -= delta;
                    }
                }
                j0 = j1;
            } while (p[j0] != 0);
            do
            {
                int j1 = way[j0];
                p[j0] = p[j1];
                j0 = j1;
            } while (j0);
        }
        vector<int> assign(m + 1);

        for (int i = 1; i <= m; i++)
        {
            assign[p[i]] = i;
        }

        double ans = 0;

        for (int i = 1; i <= n; i++)
        {
            ans += M[i][assign[i]];
        }
        ans /= n;
        cout << fixed << setprecision(2) << ans << "\n";
    }
}