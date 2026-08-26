#include <bits/stdc++.h>
using namespace std;

using ll = long long;
int k, n;
ll p;

ll ModPow(ll a, int e)
{
  ll r = 1;
  while (e)
  {
    if (e & 1) r = r * a % p;
    a = a * a % p;
    e >>= 1;
  }
  return r;
}

ll Lagrange(vector<ll>& y)
{
  int d = y.size() - 1;
  if (k <= d) return y[k];

  vector<ll> fac(d + 1, 1), invfac(d + 1, 1);
  for (int i = 0; i < d; i++)
  {
    fac[i + 1] = fac[i] * (i + 1) % p;
  }

  invfac[d] = ModPow(fac[d], p - 2);

  for (int i = d; i > 0; i--)
  {
    invfac[i - 1] = invfac[i] * i % p;
  }

  vector<ll> pref(d + 2, 1), suff(d + 2, 1);
  for (int i = 0; i <= d; i++)
  {
    pref[i + 1] = pref[i] * (k - i) % p;
  }

  for (int i = d; i > 0; i--)
  {
    suff[i] = suff[i + 1] * (k - i) % p;
  }

  ll ans = 0;

  for (int i = 0; i <= d; i++)
  {
    ll numerator = pref[i] * suff[i + 1] % p;
    ll denominator = invfac[i] * invfac[d - i] % p;

    ll coef = numerator * denominator % p;
    if ((d - i) & 1) coef = p - coef;
    ans = (ans + (coef * y[i] % p)) % p;
  }
  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> k >> n >> p;
  int D = 2 * n;
  vector<vector<ll>> f(D + 1, vector<ll>(n + 1, 0));
  //   for (int i = 0; i <= n; i++)
  //   {
  //     f[0][i] = 0;
  //   }
  for (int j = 0; j <= D; j++)
  {
    f[j][0] = 1;
  }

  for (int i = 1; i <= D; i++)
  {
    for (int j = 1; j <= n; j++)
    {
      f[i][j] = (f[i - 1][j] + i * f[i - 1][j - 1] % p) % p;
    }
  }

  vector<ll> y(D + 1);
  for (int i = 0; i <= D; i++)
  {
    y[i] = f[i][n];
  }

  auto ans = Lagrange(y);
  for (int i = 1; i <= n; i++)
  {
    ans = ans * i % p;
  }
  cout << ans;
}