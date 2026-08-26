#include <bits/stdc++.h>
using namespace std;

using ll = long long;
ll MOD = 1234567891;
const int maxk = 325;

ll ModPow(ll a, int e)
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

vector<ll> fac(maxk + 1, 1), invfac(maxk + 1, 1);

void Precompute()
{
  for (int i = 2; i <= maxk; i++)
  {
    fac[i] = fac[i - 1] * i % MOD;
  }

  invfac[maxk] = ModPow(fac[maxk], MOD - 2);
  for (int i = maxk; i > 0; i--)
  {
    invfac[i - 1] = invfac[i] * i % MOD;
  }
}

ll Lagrange(vector<ll>& y, ll x)
{
  int d = y.size() - 1;
  if (x <= d) return y[x];
  x = x % MOD;

  vector<ll> pref(d + 2, 1), suff(d + 2, 1);
  for (int i = 0; i <= d; i++)
  {
    pref[i + 1] = pref[i] * (x - i) % MOD;
  }
  for (int i = d; i > 0; i--)
  {
    suff[i] = suff[i + 1] * (x - i) % MOD;
  }

  ll ans = 0;

  for (int i = 0; i <= d; i++)
  {
    ll nominator = pref[i] * suff[i + 1] % MOD;
    ll denominator = invfac[i] * invfac[d - i] % MOD;

    ll coef = nominator * denominator % MOD;
    if ((d - i) & 1) coef = MOD - coef;
    ans = (ans + coef * y[i] % MOD) % MOD;
  }
  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  vector<vector<ll>> g(maxk + 1);

  for (int k = 0; k <= maxk; k++)
  {
    g[k].assign(k + 3, 0);
    ll f = 0;
    g[k][0] = 0;
    for (int i = 0; i <= k + 1; i++)
    {
      f = (f + ModPow(i + 1, k)) % MOD;
      g[k][i + 1] = (g[k][i] + f) % MOD;
    }
  }

  Precompute();

  int test;
  cin >> test;
  while (test--)
  {
    ll n;
    int k;
    cin >> n >> k;

    cout << (Lagrange(g[k], n) + MOD) % MOD << "\n";
  }
}