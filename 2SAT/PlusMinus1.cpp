#include <bits/stdc++.h>
using namespace std;

struct TwoSat
{
  int n;
  vector<vector<int>> g, gr;
  vector<int> order, comp;
  vector<bool> used, assignment;

  TwoSat(int n) : n(n), g(2 * n), gr(2 * n), comp(2 * n), used(2 * n), assignment(n)
  {
  }

  int node(int var, int val)
  {
    return 2 * var + val;
  }

  int opposite(int v)
  {
    return v ^ 1;
  }

  void add_implication(int u, int v)
  {
    g[u].push_back(v);
    gr[v].push_back(u);
  }

  void forbid(int a, int i, int b, int j)
  {
    int A = node(a, i);
    int B = node(b, j);

    add_implication(A, opposite(B));
    add_implication(B, opposite(A));
  }

  void dfs1(int v)
  {
    used[v] = true;
    for (int to : g[v])
    {
      if (!used[to]) dfs1(to);
    }
    order.push_back(v);
  }

  void dfs2(int v, int c)
  {
    comp[v] = c;
    for (int to : gr[v])
    {
      if (comp[to] == -1) dfs2(to, c);
    }
  }

  bool satisfiable()
  {
    order.clear();
    fill(used.begin(), used.end(), false);
    for (int i = 0; i < 2 * n; i++)
    {
      if (!used[i]) dfs1(i);
    }
    fill(comp.begin(), comp.end(), -1);

    int c = 1;
    for (int i = 2 * n - 1; i >= 0; i--)
    {
      int v = order[i];
      if (comp[v] == -1) dfs2(v, c++);
    }

    assignment.resize(n);

    for (int i = 0; i < n; i++)
    {
      if (comp[node(i, 0)] == comp[node(i, 1)]) return false;
      assignment[i] = comp[node(i, 0)] < comp[node(i, 1)];
    }
    return true;
  }
};

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--)
  {
    int n;
    cin >> n;
    vector<vector<int>> grid(3, vector<int>(n));
    TwoSat ts(n);
    for (int i = 0; i < 3; i++)
    {
      for (int j = 0; j < n; j++)
      {
        cin >> grid[i][j];
      }
    }

    for (int i = 0; i < n; i++)
    {
      int x = grid[0][i];
      int y = grid[1][i];
      int z = grid[2][i];
      int vx = abs(x) - 1;
      int vy = abs(y) - 1;
      int vz = abs(z) - 1;
      int sx = x > 0, sy = y > 0, sz = z > 0;
      ts.forbid(vx, 1 - sx, vy, 1 - sy);
      ts.forbid(vy, 1 - sy, vz, 1 - sz);
      ts.forbid(vz, 1 - sz, vx, 1 - sx);
    }

    cout << (ts.satisfiable() ? "YES\n" : "NO\n");
  }
}