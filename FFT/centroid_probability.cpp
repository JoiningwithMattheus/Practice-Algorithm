#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
const int G = 3;
using ll = long long;

ll MODPOW(ll a, int e)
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

void ntt(vector<ll>& a, bool invert)
{
  int n = a.size();
  int lg = 1;
  while ((1 << lg) < n) lg++;
  vector<int> rev(n, 0);
  for (int i = 0; i < n; i++)
  {
    rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
    if (i < rev[i])
    {
      swap(a[i], a[rev[i]]);
    }
  }
  for (int len = 2; len <= n; len <<= 1)
  {
    ll wlen = MODPOW(G, (MOD - 1) / len);
    if (invert)
    {
      wlen = MODPOW(wlen, MOD - 2);
    }
    for (int i = 0; i < n; i += len)
    {
      int half = len / 2;
      ll w = 1;
      for (int j = i; j < (i + half); j++)
      {
        auto u = a[j];
        auto v = a[j + half] * w % MOD;
        a[j] = (u + v) % MOD;
        a[j + half] = (u - v + MOD) % MOD;
        w = w * wlen % MOD;
      }
    }
  }
  if (invert)
  {
    ll inv_n = MODPOW(n, MOD - 2);
    for (auto& x : a) x = x * inv_n % MOD;
  }
}

vector<ll> MUL(vector<ll>& a, vector<ll>& b)
{
  int n = a.size() + b.size() - 1;
  int sz = 1;
  while (sz < n) sz <<= 1;
  vector<ll> fa(sz, 0), fb(sz, 0);
  for (int i = 0; i < (int)a.size(); i++)
  {
    fa[i] = a[i];
  }
  for (int i = 0; i < (int)b.size(); i++)
  {
    fb[i] = b[i];
  }
  ntt(fa, false);
  ntt(fb, false);
  for (int i = 0; i < sz; i++)
  {
    fa[i] = (fa[i] * fb[i]) % MOD;
  }
  ntt(fa, true);
  fa.resize(n);
  return fa;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  int S = (n + 1) / 2;
  vector<ll> fact(n + 1, 1), inv(n + 1, 0), invfac(n + 1, 1);
  for (int i = 2; i <= n; i++)
  {
    fact[i] = fact[i - 1] * i % MOD;
  }
  inv[1] = 1;
  for (int i = 2; i <= n; i++)
  {
    inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
  }
  invfac[n] = MODPOW(fact[n], MOD - 2);
  for (int i = n - 1; i >= 1; i--)
  {
    invfac[i] = (i + 1) * invfac[i + 1] % MOD;
  }

  // P[k] * Q[m-k]

  int sz = 1;
  while (sz < (n << 1)) sz <<= 1;

  vector<ll> P(S - 1, 0), Q(S - 1, 0);

  for (int i = 0; i <= (S - 2); i++)
  {
    P[i] = fact[i];
    Q[i] = invfac[i];
  }
  reverse(Q.begin(), Q.end());

  auto C = MUL(P, Q);

  vector<ll> dp(n + 1, 0);
  dp[1] = fact[n - 1];
  for (int i = 2; i <= S; i++)
  {
    dp[i] = fact[n - i] * C[i + S - 4] % MOD * (i - 1) % MOD;
  }

  vector<ll> ans(n + 1, 0);

  ll suf = 0;
  for (int i = n; i >= 1; i--)
  {
    ans[i] = dp[i] - suf * inv[i] % MOD;
    ans[i] = (ans[i] + MOD) % MOD;
    suf = (suf + ans[i]) % MOD;
  }

  for (int i = 1; i <= n; i++)
  {
    cout << ans[i] << " ";
  }
}
