#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 1e16;

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  while (cin >> n && n != 0)
  {
    cin >> m;
    vector<vector<ll>> dist(n, vector<ll>(n, INF));
    for (int i = 0; i < n; i++)
    {
      dist[i][i] = 0;
    }

    vector<int> degree(n, 0);
    ll total = 0;

    for (int i = 0; i < m; i++)
    {
      int u, v;
      ll w;
      cin >> u >> v >> w;
      u--, v--;
      total += w;
      degree[u]++;
      degree[v]++;
      dist[u][v] = min(dist[u][v], w);
      dist[v][u] = min(dist[v][u], dist[u][v]);
    }

    for (int k = 0; k < n; k++)
    {
      for (int i = 0; i < n; i++)
      {
        if (dist[i][k] == INF) continue;
        for (int j = 0; j < n; j++)
        {
          if (dist[i][k] == INF || dist[k][j] == INF) continue;
          dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        }
      }
    }

    vector<int> odd;
    for (int i = 0; i < n; i++)
    {
      if (degree[i] % 2) odd.push_back(i);
    }

    int oddCnt = odd.size();

    if (oddCnt == 0)
    {
      cout << total << "\n";
      continue;
    }

    vector<ll> dp(1 << oddCnt, INF);
    dp[0] = 0;

    for (int mask = 1; mask < (1 << oddCnt); mask++)
    {
      if (__builtin_popcount((unsigned)mask) & 1) continue;

      int first = __builtin_ctz((unsigned)mask);
      int rest = mask ^ (1 << first);

      for (int j = first + 1; j < oddCnt; j++)
      {
        if ((rest & (1 << j)) == 0) continue;
        int nextMask = rest ^ (1 << j);
        dp[mask] = min(dp[mask], dp[nextMask] + dist[odd[first]][odd[j]]);
      }
    }
    cout << total + dp[(1 << oddCnt) - 1] << "\n";
  }
}
