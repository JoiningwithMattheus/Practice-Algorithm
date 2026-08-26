#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int phi(int n)
{
  int result = n;
  for (int i = 2; i * i <= n; i++)
  {
    if (n % i == 0)
    {
      while (n % i == 0) n /= i;
      result -= result / i;
    }
  }

  if (n > 1) result -= result / n;

  return result;
}

ll binPow(ll a, int e, int m)
{
  ll r = 1;
  while (e)
  {
    if (e & 1) r = r * a % m;
    a = a * a % m;
    e >>= 1;
  }
  return r;
}

bool big(ll k, ll limit)
{
  if (limit <= 1) return true;

  if (k == 1) return 1 >= limit;
  if (k == 2) return 2 >= limit;
  if (k == 3) return 9 >= limit;
  if (k == 4) return 262144 >= limit;
  return true;
}

ll solve(ll n, ll m)
{
  if (m == 1) return 0;
  if (n == 1) return 1;

  ll ph = phi(m);
  ll e = solve(n - 1, ph);

  if (big(n - 1, ph)) e += ph;

  return binPow(n, e, m);
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;

  cout << solve(n, m);
}