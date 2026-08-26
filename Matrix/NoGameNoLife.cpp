#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int n, m;

int S;

long long binPow(long long a, int e)
{
  long long r = 1;
  while (e)
  {
    if (e & 1) r = r * a % MOD;
    a = a * a % MOD;
    e >>= 1;
  }
  return (r + MOD) % MOD;
}

int inv(int s)
{
  return binPow(s, MOD - 2);
}

void fwht(vector<int>& a)
{
  int len = 1;
  int nn = a.size();
  while (len < nn)
  {
    for (int i = 0; i < nn; i += 2 * len)
    {
      for (int j = 0; j < len; j++)
      {
        int u = a[i + j];
        int v = a[i + j + len];
        a[i + j] = (u + v) % MOD;
        a[i + j + len] = (u - v + MOD) % MOD;
      }
    }
    len <<= 1;
  }
}

void inverse_fwht(vector<int>& a)
{
  fwht(a);
  auto invS = inv(S);
  for (int i = 0; i < S; i++)
  {
    a[i] = 1LL * a[i] * invS % MOD;
  }
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> n >> m;
  vector<vector<int>> g(n);
  vector<int> indegree(n), topo;
  for (int i = 0; i < m; i++)
  {
    int x, y;
    cin >> x >> y;
    x--, y--;
    g[x].push_back(y);
    indegree[y]++;
  }

  queue<int> q;
  for (int i = 0; i < n; i++)
  {
    if (indegree[i] == 0) q.push(i);
  }

  while (!q.empty())
  {
    int u = q.front();
    q.pop();
    topo.push_back(u);

    for (int x : g[u])
    {
      indegree[x]--;
      if (indegree[x] == 0)
      {
        q.push(x);
      }
    }
  }

  vector<int> grundy(n), mark(n + 5, 0);

  int timer = 0;
  reverse(topo.begin(), topo.end());

  int maxG = 0;

  for (int u : topo)
  {
    timer++;

    for (int v : g[u])
    {
      mark[grundy[v]] = timer;
    }

    int mex = 0;
    while (mark[mex] == timer)
    {
      mex++;
    }
    grundy[u] = mex;
    maxG = max(grundy[u], maxG);
  }

  S = 1;
  while (S <= maxG)
  {
    S <<= 1;
  }

  vector<int> cnt(S, 0);

  for (int i = 0; i < n; i++)
  {
    cnt[grundy[i]]++;
  }

  vector<int> B(S, 1);
  B[0] = 0;

  fwht(cnt);
  fwht(B);

  vector<int> Fhat(S);
  for (int k = 0; k < S; k++)
  {
    int den = (n + 1 - cnt[k] + MOD) % MOD;
    Fhat[k] = 1LL * B[k] * inv(den) % MOD;
  }

  inverse_fwht(Fhat);

  cout << Fhat[0];
}
