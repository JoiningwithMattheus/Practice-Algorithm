#include <bits/stdc++.h>
using namespace std;
int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  vector<string> grid(n);
  for (int i = 0; i < n; i++) cin >> grid[i];

  vector<vector<int>> comp(n, vector<int>(m, -1));
  vector<bool> forced;

  int dr[4] = {1, -1, 0, 0};
  int dc[4] = {0, 0, -1, 1};

  function<void(int, int, int)> DFS = [&](int r, int c, int id)
  {
    if (comp[r][c] != -1) return;
    comp[r][c] = id;
    if (r == 0 || r == n - 1 || c == 0 || c == m - 1) forced[id] = true;

    for (int k = 0; k < 4; k++)
    {
      int nr = dr[k] + r, nc = dc[k] + c;

      if (nc < 0 || nc >= m || nr < 0 || nr >= n) continue;
      if (grid[nr][nc] != grid[r][c]) continue;

      DFS(nr, nc, id);
    }
  };

  vector<char> color;
  int id = 0;
  for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
    {
      if (comp[i][j] == -1)
      {
        color.push_back(grid[i][j]);
        forced.push_back(false);
        DFS(i, j, id++);
      }
    }

  vector<vector<int>> g(id);

  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < m; j++)
    {
      int a = comp[i][j];

      if (i + 1 < n)
      {
        int b = comp[i + 1][j];
        if (a != b && !forced[a] && !forced[b])
        {
          if (color[a] == '0')
            g[a].push_back(b);
          else
            g[b].push_back(a);
        }
      }

      if (j + 1 < m)
      {
        int b = comp[i][j + 1];
        if (a != b && !forced[a] && !forced[b])
        {
          if (color[a] == '0')
            g[a].push_back(b);
          else
            g[b].push_back(a);
        }
      }
    }
  }

  vector<bool> used;
  vector<int> mt(id, -1);
  function<bool(int)> try_kuhn = [&](int v)
  {
    if (used[v]) return false;
    used[v] = true;
    for (int to : g[v])
    {
      if (mt[to] == -1 || try_kuhn(mt[to]))
      {
        mt[to] = v;
        return true;
      }
    }
    return false;
  };

  for (int i = 0; i < id; i++)
  {
    if (forced[i]) continue;
    if (color[i] != '0') continue;

    used.assign(id, false);
    try_kuhn(i);
  }

  int ans = 0;
  for (int i = 0; i < id; i++)
  {
    if (mt[i] != -1) ans++;
    if (forced[i]) ans++;
  }

  cout << ans;
}