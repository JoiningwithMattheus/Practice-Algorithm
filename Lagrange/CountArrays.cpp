#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;

int n, m;
ll k;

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

ll Lagrange(vector<ll>& y, ll x)
{
  int d = y.size() - 1;
  if (x <= d) return y[x];

  vector<ll> fac(d + 1, 1), invfac(d + 1, 1);

  for (int i = 2; i <= d; i++)
  {
    fac[i] = fac[i - 1] * i % MOD;
  }

  invfac[d] = ModPow(fac[d], MOD - 2);

  for (int i = d - 1; i >= 1; i--)
  {
    invfac[i] = invfac[i + 1] * (i + 1) % MOD;
  }

  vector<ll> pref(d + 2, 1), suff(d + 2, 1);

  for (int i = 0; i <= d; i++) pref[i + 1] = pref[i] * (x - i + MOD) % MOD;
  for (int i = d; i > 0; i--) suff[i] = suff[i + 1] * (x - i + MOD) % MOD;

  ll ans = 0;

  for (int i = 0; i <= d; i++)
  {
    ll numerator = pref[i] * suff[i + 1] % MOD;
    ll denomenator = invfac[i] * invfac[d - i] % MOD;

    ll coef = numerator * denomenator % MOD;
    if ((d - i) & 1) coef = MOD - coef;
    ans = (ans + y[i] * coef % MOD + MOD) % MOD;
  }
  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int test;
  cin >> test;
  while (test--)
  {
    cin >> n >> m >> k;

    vector<ll> P(max(n, m) + 2, 1);
    for (int i = 1; i < (int)P.size(); i++)
    {
      P[i] = P[i - 1] * k % MOD;
    }

    vector<ll> G(n + m);
    G[0] = 0;
    for (int t = 1; t < (n + m); t++)
    {
      ll row = (ModPow(t, n) - ModPow(t - 1, n) + MOD) % MOD;
      ll col = (ModPow(t, m) - ModPow(t - 1, m) + MOD) % MOD;
      G[t] = (G[t - 1] + row * col % MOD) % MOD;
    }

    cout << Lagrange(G, k) << "\n";
  }
}