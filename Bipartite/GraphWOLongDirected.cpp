#include <bits/stdc++.h>
using namespace std;
int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;

  vector<pair<int, int>> ori;
  vector<vector<int>> g(n);
  for (int i = 0; i < m; i++)
  {
    int u, v;
    cin >> u >> v;
    u--, v--;
    ori.push_back({u, v});
    g[u].push_back(v);
    g[v].push_back(u);
  }

  vector<int> side(n, -1);
  bool is_bipartite = true;
  queue<int> q;
  for (int st = 0; st < n; st++)
  {
    if (side[st] == -1)
    {
      side[st] = 0;
      q.push(st);
      while (!q.empty())
      {
        int u = q.front();
        q.pop();
        for (int v : g[u])
        {
          if (side[v] == -1)
          {
            q.push(v);
            side[v] = side[u] ^ 1;
          }
          else
          {
            is_bipartite &= side[u] ^ side[v];
          }
        }
      }
    }
  }

  if (!is_bipartite)
  {
    cout << "NO";
  }
  else
  {
    cout << "YES\n";
    for (auto p : ori)
    {
      if (side[p.first] == 0 && side[p.second] == 1)
      {
        cout << 0;
      }
      else
      {
        cout << 1;
      }
    }
  }
}