#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;
const int G = 3;

ll ModPow(ll a, ll e)
{
  ll r = 1;
  while (e)
  {
    if (e & 1) r = r * a % MOD;
    a = a * a % MOD;
    e >>= 1;
  }
  return r;
}

struct nttPlan
{
  int n = 0, lg = 0;
  vector<int> rev;
  vector<int> root;
  vector<int> iroot;

  nttPlan()
  {
  }
  nttPlan(int n_)
  {
    init(n_);
  }

  void init(int n_)
  {
    n = n_;
    int lg = 1;
    while ((1 << lg) < n)
    {
      lg++;
    }

    rev.assign(n, 0);

    for (int i = 0; i < n; i++)
    {
      rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
    }

    root.assign(lg + 1, 0);
    iroot.assign(lg + 1, 0);
    for (int stage = 1, len = 2; len <= n; stage++, len <<= 1)
    {
      int w = ModPow(G, (MOD - 1) / len);
      root[stage] = w;
      iroot[stage] = ModPow(w, MOD - 2);
    }
  }
};

void ntt(int* a, const nttPlan& plan, bool invert)
{
  int n = plan.n;

  for (int i = 0; i < n; i++)
    if (i < plan.rev[i])
    {
      swap(a[i], a[plan.rev[i]]);
    }

  for (int stage = 1, len = 2; len <= n; stage++, len <<= 1)
  {
    ll wlen = invert ? plan.iroot[stage] : plan.root[stage];
    int half = len / 2;
    for (int i = 0; i < n; i += len)
    {
      ll w = 1;
      for (int j = 0; j < half; j++)
      {
        ll u = a[j + i];
        ll v = a[i + j + half] * w % MOD;
        a[i + j] = (u + v) % MOD;
        a[i + j + half] = (u - v + MOD) % MOD;
        w = w * wlen % MOD;
      }
    }
  }

  if (invert)
  {
    ll inv_n = ModPow(n, MOD - 2);
    for (int i = 0; i < n; i++)
    {
      a[i] = a[i] * inv_n % MOD;
    }
  }
}
int Rdim, Cdim;
nttPlan planR, planC;
int s, k;

vector<int> transbuf;

void ntt2d_forward(vector<int>& a)
{
  // transform
  for (int i = 0; i < Rdim; i++)
  {
    ntt(a.data() + 1LL * i * Cdim, planC, false);
  }

  transbuf.resize(Rdim * Cdim);
  // transpose
  for (int i = 0; i < Rdim; i++)
  {
    int base = i * Cdim;
    for (int j = 0; j < Cdim; j++)
    {
      transbuf[j * Rdim + i] = a[base + j];
    }
  }

  for (int i = 0; i < Cdim; i++)
  {
    ntt(transbuf.data() + 1LL * i * Rdim, planR, false);
  }

  a.swap(transbuf);
}

void ntt2d_inverse(vector<int>& a)
{
  for (int i = 0; i < Cdim; i++)
  {
    ntt(a.data() + 1LL * i * Rdim, planR, true);
  }

  transbuf.resize(Rdim * Cdim);
  for (int i = 0; i < Cdim; i++)
  {
    int base = i * Rdim;
    for (int j = 0; j < Rdim; j++)
    {
      transbuf[j * Cdim + i] = a[base + j];
    }
  }

  for (int i = 0; i < Rdim; i++)
  {
    ntt(transbuf.data() + i * Cdim, planC, true);
  }

  a.swap(transbuf);
}

vector<int> MUL2D(vector<int> a, vector<int> b)
{
  ntt2d_forward(a);
  ntt2d_forward(b);

  for (int i = 0; i < (int)a.size(); i++)
  {
    a[i] = 1LL * a[i] * b[i] % MOD;
  }

  ntt2d_inverse(a);

  // remember to resize
  for (int i = 0; i < Rdim; i++)
  {
    for (int j = 0; j < Cdim; j++)
    {
      if (i > s || j > k) a[i * Cdim + j] = 0;
    }
  }

  return a;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n >> s >> k;
  vector<ll> fact(k + 1, 1), inv(k + 1);
  for (int i = 2; i <= k; i++)
  {
    fact[i] = fact[i - 1] * i % MOD;
  }
  inv[1] = 1;
  for (int i = 2; i <= k; i++)
  {
    inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
  }
  vector<pair<int, ll>> items(n);
  for (int i = 0; i < n; i++)
  {
    cin >> items[i].first >> items[i].second;
  }
  Rdim = 1, Cdim = 1;
  while (Rdim < (2 * (s + 1))) Rdim <<= 1;
  while (Cdim < (2 * (k + 1))) Cdim <<= 1;

  planR.init(Rdim);
  planC.init(Cdim);

  vector<int> DP(Rdim * Cdim, 0);
  DP[0] = 1;

  const int X = 8;
  for (int i = 0; i < n; i += X)  // advance by X for j
  {
    int j = min(n, i + X);
    vector<pair<int, ll>> block(items.begin() + i, items.begin() + j);  // begin

    vector<int> B(Rdim * Cdim);
    int m = block.size();
    int total_mask = 1 << m;
    vector<int> subCost(total_mask, 0);
    vector<int> subValue(total_mask, 0);
    // for (int mask = 0; mask < total_mask; mask++)
    // {
    //   int lb = mask & -mask;
    //   int bit = __builtin_ctz(lb);
    //   int pm = mask ^ lb;
    //   subCost[mask] = subCost[pm] + block[bit].first;
    //   subValue[mask] = (subValue[pm] + block[bit].second) % MOD;
    // }

    subCost[0] = 0;
    subValue[0] = 0;
    for (int mask = 1; mask < total_mask; mask++)
    {
      int lb = mask & -mask;
      int bit = __builtin_ctz(lb);
      //__builtin_ctz can crash or be undefined for mask == 0, handle it seperately
      int pm = mask ^ lb;
      subCost[mask] = subCost[pm] + block[bit].first;
      subValue[mask] = (subValue[pm] + block[bit].second) % MOD;
    }

    for (int mask = 0; mask < total_mask; mask++)
    {
      int cost = subCost[mask];
      if (cost > s) continue;
      int sumV = subValue[mask];
      int base = cost * Cdim;

      B[base] = (B[base] + 1) % MOD;
      ll cur = 1;
      for (int deg = 1; deg <= k; deg++)
      {
        cur = cur * sumV % MOD * inv[deg] % MOD;
        B[base + deg] = (B[base + deg] + cur) % MOD;
      }
    }
    DP = MUL2D(std::move(DP), std::move(B));
  }

  ll ans = 0;
  for (int i = 1; i <= s; i++)
  {
    ans = (ans + DP[i * Cdim + k]) % MOD;
  }
  ans = ans * fact[k] % MOD;
  cout << ans;
  // vector<vector<ll>> P(s + 1, vector<ll>(k + 1));
  // P[0][0] = 1;
  // for (int _ = 0; _ < n; _++)
  // {
  //   int w;
  //   ll v;
  //   cin >> w >> v;
  //   vector<ll> E(k + 1);
  //   E[0] = 1;
  //   for (int i = 1; i <= k; i++)
  //   {
  //     E[i] = E[i - 1] * v % MOD * inv[i] % MOD;
  //   }

  //   for (int i = s - w; i >= 0; i--)
  //   {
  //     auto T = MUL(P[i], E);
  //     T.resize(k + 1);
  //     for (int j = 0; j <= k; j++)
  //     {
  //       P[i + w][j] = (P[i + w][j] + T[j]) % MOD;
  //     }
  //   }
  // }

  // ll ans = 0;
  // for (int i = 0; i <= s; i++)
  // {
  //   ans = (ans + P[i][k]) % MOD;
  // }
  // ans = ans * fact[k] % MOD;
  // cout << ans;
}