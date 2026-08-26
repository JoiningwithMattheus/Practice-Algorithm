#include <bits/stdc++.h>
using namespace std;

using ll = long long;

vector<int> smallPrimes;

void sieve(int lim)
{
  vector<bool> isComposite(lim + 1, false);

  for (int i = 2; i <= lim; i++)
  {
    if (!isComposite[i])
    {
      smallPrimes.push_back(i);

      if (1LL * i * i <= lim)
      {
        for (ll j = 1LL * i * i; j <= lim; j += i)
        {
          isComposite[j] = true;
        }
      }
    }
  }
}

bool isPrime(ll x)
{
  if (x < 2) return false;
  for (int p : smallPrimes)
  {
    if (1LL * p * p > x) break;
    if (x % p == 0) return x == p;
  }
  return true;
}

vector<int> primes;
ll ans;

void dfs(ll rem, int i, ll curN)
{
  if (rem == 1)
  {
    ans = min(ans, curN);
    return;
  }
  if (curN > ans / (rem + 1)) return;

  for (int j = i; j < (int)primes.size(); j++)
  {
    int p = primes[j];
    ll val = p - 1;
    ll powP = p;
    while (rem % val == 0)
    {
      dfs(rem / val, j + 1, curN * powP);  // j not i
      val *= p;
      powP *= p;
    }
  }
}

ll solve(ll k)
{
  if (k == 1) return 1;
  if (k % 2 == 1) return -1;

  primes.clear();
  ans = LLONG_MAX;

  for (int i = 1; i * i <= k; i++)
  {
    if (k % i == 0)
    {
      if (isPrime(i + 1)) primes.push_back(i + 1);
      if (isPrime(k / i + 1)) primes.push_back(k / i + 1);
    }
  }

  sort(primes.begin(), primes.end());
  primes.erase(unique(primes.begin(), primes.end()), primes.end());

  dfs(k, 0, 1);

  if (ans == LLONG_MAX) return -1;

  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int test;

  sieve(1e4 + 5);

  cin >> test;
  unordered_map<ll, ll> memo;
  memo.reserve(test * 2);

  while (test--)
  {
    ll k;
    cin >> k;

    if (!memo.count(k)) memo[k] = solve(k);

    cout << memo[k] << "\n";
  }
}