#include <bits/stdc++.h>
using namespace std;

// enum ConstraintType
// {
//   FORCE_FALSE,
//   COMPLAINT,
//   INTERFERENCE
// };

// struct Constraint
// {
//   ConstraintType type;
//   int a, b;
// };

// struct SegTree
// {
//   int n;

//   vector<vector<Constraint>> tree;

//   SegTree(int n)
//   {
//     this->n = n;
//     tree.resize(4 * n);
//   }

//   void add(int node, int l, int r, int ql, int qr, Constraint c)
//   {
//     if (qr < l || ql > r) return;

//     if (ql <= l && r <= qr)
//     {
//       tree[node].push_back(c);
//       return;
//     }

//     int m = (l + r) / 2;

//     add(node * 2, l, m, ql, qr, c);
//     add(node * 2 + 1, m + 1, r, ql, qr, c);
//   }
// };

// // void dfs(int node, int l, int r)
// // {
// //   int checkpoint = snapshot();

// //   for (const auto& c : tree[node])
// //   {
// //     apply(c);
// //   }

// //   if (l == r)
// //   {
// //     if (valid()) answer = 1;
// //   }
// //   else
// //   {
// //     int mid = (l + r) >> 1;

// //     dfs(node * 2, l, mid);
// //     dfs(node * 2 + 1, mid + 1, r);
// //   }

// //   rollback(checkpoint);
// // }

// struct RollbackDSU
// {
//   vector<int> parent;
//   vector<int> sz;
//   vector<int> parity;

//   struct Change
//   {
//     int child;
//     int new_parent;
//     int old_parity;
//     int old_size;
//   };

//   struct Snapshot
//   {
//     int history_size;
//     int bad;
//   };

//   vector<Change> history;

//   int bad = 0;

//   RollbackDSU(int n)
//   {
//     parent.resize(n);
//     sz.assign(n, 1);
//     parity.assign(n, 0);
//     iota(parent.begin(), parent.end(), 0);
//   }

//   pair<int, int> find(int x)
//   {
//     if (parent[x] == x)
//     {
//       return {x, 0};
//     }

//     auto [r, p] = find(parent[x]);

//     return {r, p ^ parity[x]};
//   }

//   bool unite(int u, int v, int p)
//   {
//     auto [x, p1] = find(u);
//     auto [y, p2] = find(v);
//     if (x == y)
//     {
//       if ((p1 ^ p2) != p)
//       {
//         bad = true;
//         return false;
//       }
//       return true;
//     }
//     if (sz[x] < sz[y])
//     {
//       swap(x, y);
//       swap(p1, p2);
//     }

//     history.push_back({
//         y,
//         x,
//         parity[y],
//         sz[x],
//     });
//     parent[y] = x;
//     parity[y] = p1 ^ p2 ^ p;
//     sz[x] += sz[y];

//     return true;
//   }

//   Snapshot snapshot()
//   {
//     return {(int)history.size(), bad};
//   }

//   void rollback(Snapshot s)
//   {
//     while ((int)history.size() > s.history_size)
//     {
//       auto c = history.back();
//       history.pop_back();

//       parent[c.child] = c.child;

//       parity[c.child] = c.old_parity;

//       sz[c.new_parent] = c.old_size;
//     }

//     bad = s.bad;
//   }

//   bool valid()
//   {
//     return bad == 0;
//   }
// };

struct TwoSatSolver
{
  int n_vars;
  int n_vertices;
  vector<vector<int>> adj, adj_t;
  vector<bool> used;
  vector<int> order, comp;
  vector<bool> assignment;

  TwoSatSolver(int _n_vars)
      : n_vars(_n_vars),
        n_vertices(2 * n_vars),
        adj(n_vertices),
        adj_t(n_vertices),
        used(n_vertices),
        order(),
        comp(n_vertices, -1),
        assignment(n_vars)
  {
    order.reserve(n_vertices);
  }
  void dfs1(int v)
  {
    used[v] = true;
    for (int u : adj[v])
    {
      if (!used[u]) dfs1(u);
    }
    order.push_back(v);
  }

  void dfs2(int v, int cl)
  {
    comp[v] = cl;
    for (int u : adj_t[v])
    {
      if (comp[u] == -1) dfs2(u, cl);
    }
  }

  bool solve_2SAT()
  {
    order.clear();
    used.assign(n_vertices, false);
    for (int i = 0; i < n_vertices; ++i)
    {
      if (!used[i]) dfs1(i);
    }

    comp.assign(n_vertices, -1);
    for (int i = 0, j = 0; i < n_vertices; ++i)
    {
      int v = order[n_vertices - i - 1];
      if (comp[v] == -1) dfs2(v, j++);
    }

    assignment.assign(n_vars, false);
    for (int i = 0; i < n_vertices; i += 2)
    {
      if (comp[i] == comp[i + 1]) return false;
      assignment[i / 2] = comp[i] > comp[i + 1];
    }
    return true;
  }

  void add_disjunction(int a, bool na, int b, bool nb)
  {
    // na and nb signify whether a and b are to be negated
    a = 2 * a ^ na;
    b = 2 * b ^ nb;
    int neg_a = a ^ 1;
    int neg_b = b ^ 1;
    adj[neg_a].push_back(b);
    adj[neg_b].push_back(a);
    adj_t[b].push_back(neg_a);
    adj_t[a].push_back(neg_b);
  }
};

vector<pair<int, int>> complaint, interference;
vector<int> l, r;

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, p, M, m;
  cin >> n >> p >> M >> m;

  TwoSatSolver twoSat(p + M - 1);

  complaint.resize(n);

  for (int i = 0; i < n; i++)
  {
    cin >> complaint[i].first >> complaint[i].second;
    complaint[i].first--;
    complaint[i].second--;
    twoSat.add_disjunction(complaint[i].first, false, complaint[i].second, false);
  }

  l.resize(p), r.resize(p);
  for (int i = 0; i < p; i++)
  {
    cin >> l[i] >> r[i];
    if (l[i] != 1)
    {
      twoSat.add_disjunction(i, true, p + l[i] - 2, false);
    }
    if (r[i] != M)
    {
      twoSat.add_disjunction(i, true, p + r[i] - 1, true);
    }
  }

  for (int j = 1; j < M - 1; j++)
  {
    twoSat.add_disjunction(p + j, true, p + j - 1, false);
  }

  interference.resize(m);
  for (int i = 0; i < m; i++)
  {
    cin >> interference[i].first >> interference[i].second;
    interference[i].first--;
    interference[i].second--;
    twoSat.add_disjunction(interference[i].first, true, interference[i].second, true);
  }

  if (!twoSat.solve_2SAT())
  {
    cout << -1;
    return 0;
  }

  int f = 1;
  vector<int> ans;
  for (int j = 0; j < M - 1; j++)
  {
    if (twoSat.assignment[p + j]) f = j + 2;
  }

  for (int i = 0; i < p; i++)
  {
    if (twoSat.assignment[i])
    {
      ans.push_back(i + 1);
    }
  }
  cout << ans.size() << " " << f << "\n";
  for (int i : ans)
  {
    cout << i << " ";
  }
}