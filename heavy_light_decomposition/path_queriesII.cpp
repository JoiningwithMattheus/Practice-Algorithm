#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> t;

// void build(const vector<int>& a, int v, int tl, int tr)  // do not pass by values
// {
//   if (tl == tr)
//   {
//     t[v] = a[tl];
//   }
//   else
//   {
//     int tm = (tl + tr) / 2;
//     build(a, v * 2, tl, tm);
//     build(a, v * 2 + 1, tm + 1, tr);
//     t[v] = max(t[v * 2], t[2 * v + 1]);
//   }
// }

int sz;
void build(const vector<int>& a)
{
  sz = 1;
  while (sz < n) sz <<= 1;

  t.assign(2 * sz, 0);

  for (int i = 0; i < n; i++) t[sz + i] = a[i];

  for (int i = sz - 1; i >= 1; i--) t[i] = max(t[i * 2], t[i * 2 + 1]);
}

// void update(int v, int tl, int tr, int pos, int new_val)
// {
//   if (tl == tr)
//     t[v] = new_val;
//   else
//   {
//     int tm = (tl + tr) / 2;
//     if (pos <= tm)
//       update(v * 2, tl, tm, pos, new_val);
//     else
//       update(2 * v + 1, tm + 1, tr, pos, new_val);

//     t[v] = max(t[v * 2], t[v * 2 + 1]);
//   }
// }

void update(int p, int new_val)
{
  p += sz;
  t[p] = new_val;

  while (p > 1)
  {
    p >>= 1;
    t[p] = max(t[p * 2], t[p * 2 + 1]);
  }
}

// int segment_tree_query(int v, int tl, int tr, int l, int r)
// {
//   if (l > r) return 0;

//   if (l == tl && r == tr) return t[v];

//   int tm = (tl + tr) / 2;

//   return max(segment_tree_query(v * 2, tl, tm, l, min(r, tm)),
//              segment_tree_query(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
// }

int segment_tree_query(int l, int r)
{
  l += sz;
  r += sz;

  int res = 0;

  while (l <= r)
  {
    if (l & 1) res = max(res, t[l++]);

    if (!(r & 1)) res = max(res, t[r--]);

    l >>= 1;
    r >>= 1;
  }

  return res;
}

// int segment_tree_query(int a, int b)
// {
//   return segment_tree_query(1, 0, n - 1, a, b);
// }

vector<int> parent, depth, heavy, head, pos;
int cur_pos;

int dfs(int v, vector<vector<int>> const& adj)
{
  int sz = 1;

  int max_c_sz = 0;

  for (int c : adj[v])
  {
    if (c != parent[v])
    {
      parent[c] = v;
      depth[c] = depth[v] + 1;
      int c_sz = dfs(c, adj);
      sz += c_sz;  // the child itself already included

      if (c_sz > max_c_sz) max_c_sz = c_sz, heavy[v] = c;
    }
  }

  return sz;
}

void decompose(int v, int h, vector<vector<int>> const& adj)
{
  head[v] = h, pos[v] = cur_pos++;

  if (heavy[v] != -1) decompose(heavy[v], h, adj);

  for (int c : adj[v])
  {
    if (c != parent[v] && c != heavy[v])
    {
      decompose(c, c, adj);
    }
  }
}

void init(vector<vector<int>> const& adj)
{
  int sz = adj.size();
  parent = vector<int>(sz);
  depth = vector<int>(sz);
  heavy = vector<int>(sz, -1);
  head = vector<int>(sz);
  pos = vector<int>(sz);
  cur_pos = 0;

  dfs(0, adj);
  decompose(0, 0, adj);
}

int query(int a, int b)
{
  int res = 0;
  for (; head[a] != head[b]; b = parent[head[b]])
  {
    if (depth[head[a]] > depth[head[b]]) swap(a, b);

    res = max(res, segment_tree_query(pos[head[b]], pos[b]));
  }

  if (depth[a] > depth[b]) swap(a, b);
  res = max(res, segment_tree_query(pos[a], pos[b]));
  return res;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> n;
  int q;
  cin >> q;
  vector<int> val(n);
  for (auto& x : val) cin >> x;

  vector<vector<int>> adj(n);
  for (int i = 0; i < n - 1; i++)
  {
    int x, y;
    cin >> x >> y;
    x--, y--;
    adj[x].push_back(y);
    adj[y].push_back(x);
  }

  t.resize(4 * n + 10);

  init(adj);

  vector<int> base(n);

  for (int v = 0; v < n; v++)
  {
    base[pos[v]] = val[v];
  }

  //   build(base, 1, 0, n - 1);
  build(base);

  for (int i = 0; i < q; i++)
  {
    int ord;
    cin >> ord;
    int x, y;
    cin >> x >> y;
    if (ord == 1)
    {
      //   update(1, 0, n - 1, pos[x - 1], y);
      update(pos[x - 1], y);
    }
    else
    {
      cout << query(x - 1, y - 1) << " ";
    }
  }
}
