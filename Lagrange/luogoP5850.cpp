#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;
using poly = vector<ll>;
int k, m;
const int G = 3;

poly fac, invfac, inv, S;

ll binPow(ll a, int e)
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

void ntt(poly& a, bool invert)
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
    ll wlen = binPow(G, (MOD - 1) / len);
    if (invert)
    {
      wlen = binPow(wlen, MOD - 2);
    }
    for (int i = 0; i < n; i += len)
    {
      ll w = 1;
      int half = len / 2;
      for (int j = i; j < (i + half); j++)
      {
        auto u = a[j];
        auto v = a[j + half] * w % MOD;
        a[j] = (u + v) % MOD;
        a[j + half] = (u - v + MOD) % MOD;
        w = wlen * w % MOD;
      }
    }
  }

  if (invert)
  {
    auto n_inv = binPow(n, MOD - 2);
    for (auto& x : a)
    {
      x = x * n_inv % MOD;
    }
  }
}

poly MUL(poly& a, poly& b)
{
  int n = a.size() + b.size() - 1;
  int sz = 1;
  while (sz < n) sz <<= 1;  // only sz < n
  poly fa(sz, 0), fb(sz, 0);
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
    fa[i] = fa[i] * fb[i] % MOD;
  }

  ntt(fa, true);
  fa.resize(n);
  return fa;
}

poly poly_inv(poly a, int n)
{
  poly b(1);
  b[0] = binPow(a[0], MOD - 2);

  int len = 1;

  while (len < n)
  {
    int newLen = min(2 * len, n);

    poly A_cut(newLen);
    for (int i = 0; i < newLen && i < (int)a.size(); i++)
    {
      A_cut[i] = a[i];
    }

    poly AB = MUL(A_cut, b);

    AB.resize(newLen);

    for (int i = 0; i < newLen; i++)
    {
      AB[i] = (MOD - AB[i]) % MOD;
    }

    AB[0] = (AB[0] + 2) % MOD;

    b = MUL(b, AB);
    b.resize(newLen);
    len = newLen;
  }

  return b;
}

void build()
{
  fac.assign(m + 2, 1);
  invfac.assign(m + 2, 1);
  inv.assign(m + 1, 1);
  for (int i = 0; i <= m; i++)
  {
    fac[i + 1] = fac[i] * (i + 1) % MOD;
  }

  invfac[m + 1] = binPow(fac[m + 1], MOD - 2);

  for (int i = m + 1; i > 0; i--)
  {
    invfac[i - 1] = (invfac[i] * i) % MOD;
  }

  for (int i = 2; i <= m; i++)
  {
    inv[i] = MOD - MOD / i * inv[MOD % i] % MOD;
  }
}

poly Derivative(poly A)
{
  int n = A.size();
  poly B(max(0, n - 1));
  for (int i = 1; i < n; i++)
  {
    B[i - 1] = A[i] * i % MOD;
  }
  return B;
}

poly Integral(poly A)
{
  int n = A.size();
  poly B(n + 1);
  B[0] = 0;
  for (int i = 0; i < n; i++)
  {
    B[i + 1] = A[i] * inv[i + 1] % MOD;
  }
  return B;
}

poly poly_log(poly A, int n)
{
  A.resize(n);
  poly dA = Derivative(A);
  poly invA = poly_inv(A, n);

  auto C = MUL(dA, invA);
  C.resize(n - 1);

  auto res = Integral(C);
  res.resize(n);
  return res;
}

poly poly_exp(poly& a, int n)
{
  poly B(1, 1);
  int len = 1;

  while (len < n)
  {
    int newLen = min(2 * len, n);
    poly A_cut(newLen);
    for (int i = 0; i < newLen && i < (int)a.size(); i++)
    {
      A_cut[i] = a[i];
    }
    auto logB = poly_log(B, newLen);

    poly C(newLen);
    for (int i = 0; i < newLen; i++)
    {
      C[i] = (A_cut[i] - logB[i] + MOD) % MOD;
    }

    C[0] = (C[0] + 1) % MOD;

    B = MUL(B, C);
    B.resize(newLen);

    len = newLen;
  }
  return B;
}

void Build_S_r()
{
  poly A(m + 1, 0), B(m + 1, 1);
  for (int t = 0; t <= m; t++)
  {
    A[t] = (binPow(k + 1, t + 1) - 1 + MOD) % MOD;
    A[t] = (A[t] * invfac[t + 1] % MOD);
    B[t] = invfac[t + 1];
  }

  auto invB = poly_inv(B, m + 1);
  S = MUL(A, invB);
  S.resize(m + 1);
  for (int i = 1; i <= m; i++)
  {
    S[i] = S[i] * fac[i] % MOD;
  }
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> k >> m;
  build();
  Build_S_r();

  poly logP(m + 1, 0);

  for (int r = 1; r <= m; r++)
  {
    logP[r] = S[r] * inv[r] % MOD;
    if (r % 2 == 0)
    {
      logP[r] = (MOD - logP[r]);
    }
  }

  auto P = poly_exp(logP, m + 1);
  for (int i = 1; i <= m; i++)
  {
    cout << P[i] * fac[i] % MOD << "\n";
  }
}
