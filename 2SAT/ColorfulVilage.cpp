#include <bits/stdc++.h>
using namespace std;

struct TwoSat
{
  int n;
  vector<vector<int>> g, gr;
  vector<int> comp, order;
  vector<bool> used, assignment;

  TwoSat(int n) : n(n), g(2 * n), gr(2 * n), comp(2 * n), used(2 * n), assignment(n)
  {
  }

  int node(int var, int val)
  {
    return 2 * var + val;
  }

  int opposite(int c)
  {
    return c ^ 1;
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
    int N = 2 * n;
    vector<int> color(N);
    vector<array<int, 2>> pos(n);
    for (int i = 0; i < N; i++)
    {
      cin >> color[i];
      color[i]--;  //(pos is max n)
      int c = color[i];
      if (pos[c][0] == 0)
        pos[c][0] = i + 1;
      else
        pos[c][1] = i + 1;
    }

    vector<vector<int>> tree(N);
    for (int i = 0; i < N - 1; i++)
    {
      int x, y;
      cin >> x >> y;
      x--, y--;
      tree[x].push_back(y);
      tree[y].push_back(x);
    }

    vector<int> value(N);

    for (int c = 0; c < n; c++)
    {
      int a = pos[c][0] - 1;
      int b = pos[c][1] - 1;

      value[a] = 1;
      value[b] = 0;
    }

    bool found = false;

    vector<int> ans;

    for (int rootTry = 0; rootTry < 2 && !found; rootTry++)
    {
      int root = pos[0][rootTry] - 1;
      TwoSat ts(n);

      vector<int> parent(N, -1);

      stack<int> st;
      st.push(root);
      parent[root] = root;

      while (!st.empty())
      {
        int r = st.top();
        st.pop();

        for (int to : tree[r])
        {
          if (parent[to] != -1) continue;

          parent[to] = r;
          st.push(to);
        }
      }

      int rc = color[root];
      int rv = value[root];

      ts.forbid(rc, 1 - rv, rc, 1 - rv);

      for (int v = 0; v < N; v++)
      {
        if (v == root) continue;

        int p = parent[v];

        int cv = color[v];
        int vv = value[v];

        int cp = color[p];
        int vp = value[p];

        ts.forbid(cv, vv, cp, 1 - vp);
      }

      if (!ts.satisfiable()) continue;

      ans.clear();
      for (int i = 0; i < n; i++)
      {
        if (ts.assignment[i])
          ans.push_back(pos[i][0]);
        else
          ans.push_back(pos[i][1]);
      }

      found = true;
    }

    if (!found)
    {
      cout << -1;
    }
    else
      for (int i = 0; i < n; i++)
      {
        cout << ans[i] << " ";
      }
    cout << "\n";
  }
}
