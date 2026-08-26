#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1e9 + 7;

int n;

int count_cycles(vector<int> pi)
{
  vector<int> visited(n, false);
  int cnt = 0;
  for (int i = 0; i < n; i++)
  {
    if (!visited[i])
    {
      cnt++;
      auto v = i;
      while (!visited[v])
      {
        visited[v] = true;  // v not it
        v = pi[v]-1;
      }
    }
  }
  return cnt;
}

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

ll inverse(ll x)
{
  return ModPow(x, MOD - 2);
}

void trim(vector<ll>& a)
{
  while (!a.empty() && a.back() == 0) a.pop_back();
  if (a.empty()) a.push_back(0);
  return;
}

vector<ll> poly_mod(vector<ll>& A, vector<ll>& B)
{
  auto R = A;
  auto invLead = inverse(B.back());

  while (R.size() >= B.size())
  {
    auto shift = R.size() - B.size();
    auto coef = R.back() * invLead % MOD;

    for (int i = 0; i < (int)B.size(); i++)
    {
      R[i + shift] = (R[i + shift] - coef * B[i]) % MOD;
      R[i + shift] = (R[i + shift] + MOD) % MOD;
    }
    trim(R);
  }
  return R;
}

ll resultant(vector<ll>& A, vector<ll>& B)
{
  trim(A);
  trim(B);
  ll ans = 1;
  while (true)
  {
    trim(A);
    trim(B);

    if (B.size() == 1)
    {
      if (B[0] == 0)
        return 0;
      else
      {
        return ans * ModPow(B[0], A.size() - 1) % MOD;
      }
    }

    auto R = poly_mod(A, B);
    if (R.back() == 0 && (int)R.size() == 1) return 0;

    int da = A.size() - 1;
    int db = B.size() - 1;
    int dr = R.size() - 1;

    if (da * db % 2 == 1)
    {
      ans = (MOD - ans) % MOD;
    }

    ans = ans * ModPow(B.back(), da - dr) % MOD;
    A = B;
    B = R;
  }
}

int permutation_sign(const vector<int>& q)
{
  int parity = 0;

  for (int i = 0; i < (int)q.size(); i++)
  {
    for (int j = i + 1; j < (int)q.size(); j++)
    {
      if (q[i] > q[j])
      {
        parity ^= 1;
      }
    }
  }
  return parity ? MOD - 1 : 1;
}

ll solve(vector<ll>& a, vector<int>& pi)
{
  auto c = count_cycles(pi);
  if (c > 1) return 0;

  vector<int> inv(n, 0);
  for (int i = 0; i < n; i++)
  {
    inv[pi[i] - 1] = i;
  }

  vector<int> q(n, 0);
  q[0] = 0;
  for (int i = 1; i < n; i++)
  {
    q[i] = inv[q[i - 1]];
  }

  vector<ll> b(n, 0);
  for (int t = 0; t < n; t++)
  {
    b[t] = a[q[t]] % MOD;
  }

  vector<ll> xn_minus_1(n + 1, 0);
  xn_minus_1[0] = MOD - 1;
  xn_minus_1[n] = 1;

  ll ans = resultant(xn_minus_1, b);
  ans = ans * permutation_sign(q) % MOD;

  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n;
  vector<ll> a(n);
  vector<int> pi(n);
  for (auto& x : a)
  {
    cin >> x;
  }
  for (auto& x : pi)
  {
    cin >> x;
  }
  cout << solve(a, pi);
}