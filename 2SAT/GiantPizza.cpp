#include <bits/stdc++.h>
using namespace std;

struct TwoSat
{
  int n;
  vector<vector<int>> g, gr;
  vector<int> comp, order;
  vector<bool> used;
  vector<bool> assignment;

  TwoSat(int n) : n(n), g(2 * n), gr(2 * n), comp(2 * n), used(2 * n)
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

  void forbid(int i, int a, int j, int b)
  {
    int A = node(i, a);
    int B = node(j, b);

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
      if (comp[to] == -1)
      {
        dfs2(to, c);
      }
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

    int c = 0;
    for (int i = 2 * n - 1; i >= 0; i--)
    {
      int v = order[i];
      if (comp[v] == -1) dfs2(v, c++);
    }

    assignment.resize(n);
    for (int i = 0; i < n; i++)
    {
      if (comp[node(i, 0)] == comp[node(i, 1)]) return false;
      assignment[i] = comp[node(i, 0)] > comp[node(i, 1)];
    }

    return true;
  }
};

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  TwoSat ts(m);
  for (int i = 0; i < n; i++)
  {
    char s1, s2;
    int num1, num2;
    cin >> s1 >> num1 >> s2 >> num2;
    num1--;
    num2--;
    if (s1 == '+' && s2 == '+')
      ts.forbid(num1, 0, num2, 0);
    else if (s1 == '+' && s2 == '-')
      ts.forbid(num1, 0, num2, 1);
    else if (s1 == '-' && s2 == '-')
      ts.forbid(num1, 1, num2, 1);
    else
      ts.forbid(num1, 1, num2, 0);
  }

  if (!ts.satisfiable())
  {
    cout << "IMPOSSIBLE";
    return 0;
  }

  for (int i = 0; i < m; i++)
  {
    if (ts.assignment[i])
    {
      cout << "- ";
    }
    else
    {
      cout << "+ ";
    }
  }
}