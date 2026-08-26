#include <bits/stdc++.h>
using namespace std;
int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  vector<vector<int>> g(n);
  for (int i = 0; i < m; i++)
  {
    int u, v;
    cin >> u >> v;
    u--, v--;
    g[u].push_back(v);
    g[v].push_back(u);
  }

  vector<int> side(n, -1);
  bool is_bipartite = true;
  queue<int> q;
  for (int i = 0; i < n; i++)
  {
    if (side[i] == -1)
    {
      side[i] = 0;
      q.push(i);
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
    cout << "IMPOSSIBLE";
  }
  else
  {
    for (int i = 0; i < n; i++)
    {
      if (side[i] == 0)
        cout << 1 << " ";
      else
        cout << 2 << " ";
    }
  }
}