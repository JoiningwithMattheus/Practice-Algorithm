#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MOD = 1e9 + 7;

vector<ll> a, b;

vector<ll> mul(const vector<ll>& p, const vector<ll>& q, int k)
{
  vector<ll> tmp(2 * k - 1, 0);
  for (int i = 0; i < k; i++)
  {
    if (p[i] == 0) continue;
    for (int j = 0; j < k; j++)
    {
      tmp[i + j] = (tmp[i + j] + p[i] * q[j]) % MOD;
    }
  }

  for (int deg = 2 * k - 2; deg >= k; deg--)
  {
    auto t = tmp[deg];
    if (t == 0) continue;
    tmp[deg] = 0;

    for (int j = 1; j <= k; j++)
    {
      tmp[deg - j] = (tmp[deg - j] + t * a[j - 1]) % MOD;
    }
  }

  tmp.resize(k);
  return tmp;
}

vector<ll> monomial_x(int k)
{
  vector<ll> r(k, 0);
  if (k == 1)
    r[0] = a[0];
  else
    r[1] = 1;
  return r;
}

vector<ll> get_rem(int e, vector<vector<ll>> pw, int k)
{
  vector<ll> res(k, 0);
  res[0] = 1;
  int bit = 0;
  while (e)
  {
    if (e & 1) res = mul(res, pw[bit], k);
    e >>= 1;
    bit++;
  }
  return res;
}

ll ModPow(ll x, int e)
{
  ll ans = 1;
  while (e > 0)
  {
    if (e & 1) ans = ans * x % MOD;
    x = x * x % MOD;
    e >>= 1;
  }
  return ans;
}

ll inverse(ll x)
{
  return ModPow(x, MOD - 2);
}

vector<ll> Gaussian(vector<vector<ll>> M, vector<ll> rhs, int k)
{
  for (int c = 0; c < k; c++)
  {
    int pivot = c;
    while (pivot < k && M[pivot][c] == 0) pivot++;  // avoid out-of-range
    swap(M[pivot], M[c]);                           // swap the row
    swap(rhs[pivot], rhs[c]);

    ll inv = inverse(M[c][c]);

    for (int j = c; j < k; j++)
    {
      M[c][j] = M[c][j] * inv % MOD;
    }
    rhs[c] = rhs[c] * inv % MOD;

    for (int r = 0; r < k; r++)
    {
      if (r == c) continue;
      ll factor = M[r][c];
      if (factor == 0) continue;
      for (int j = c; j < k; j++)
      {
        M[r][j] = (M[r][j] - factor * M[c][j]) % MOD;
        M[r][j] = (M[r][j] + MOD) % MOD;
      }
      rhs[r] = (rhs[r] - factor * rhs[c]) % MOD;
      rhs[r] = (rhs[r] + MOD) % MOD;
    }
  }
  return rhs;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int k;
  cin >> k;

  a.resize(k), b.resize(k);
  for (auto& x : a)
  {
    cin >> x;
  }
  for (auto& x : b)
  {
    cin >> x;
  }

  const int maxBit = 33;

  vector<vector<ll>> pw(maxBit);
  pw[0] = monomial_x(k);
  for (int i = 1; i < (int)pw.size(); i++)
  {
    pw[i] = mul(pw[i - 1], pw[i - 1], pw[i - 1].size());
  }

  auto target = get_rem(b[k - 1], pw, k);

  vector<vector<ll>> vec(k);
  for (int i = 0; i < k; i++)
  {
    vec[i] = get_rem(b[k - 1] - b[i], pw, k);
  }

  for (int i = 0; i < k; i++)
  {
    for (int j = i + 1; j < k; j++)
    {
      swap(vec[i][j], vec[j][i]);
    }
  }

  auto res = Gaussian(vec, target, k);
  for (auto x : res)
  {
    cout << x << " ";
  }
}