#include <bits/stdc++.h>
using namespace std;

bool isPrime(int x)
{
  if (x < 2) return false;
  for (int i = 2; i * i <= x; i++)
  {
    if (x % i == 0) return false;
  }
  return true;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  long long ans = LLONG_MAX, k;
  cin >> k;

  if (k == 1)
  {
    cout << 1;
    return 0;
  }

  if (k % 2 == 1)
  {
    cout << 0;
    return 0;
  }

  vector<int> primes;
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

  //   for (int x : primes)
  //   {
  //     cout << x << " ";
  //   }

  std::function<void(long long, int, long long)> dfs = [&](long long rem, int i, long long curN)
  {
    if (rem == 1)
    {
      ans = min(ans, curN);
      return;  // return once found ans
    }

    if (curN > ans / (rem + 1)) return;

    for (int j = i; j < (int)primes.size(); j++)
    {
      long long val = primes[j] - 1;
      long long powp = primes[j];

      while (rem % val == 0)
      {
        dfs(rem / val, j + 1, curN * powp);
        val *= primes[j];
        powp *= primes[j];
      }
    }
  };

  dfs(k, 0, 1);

  if (ans == LLONG_MAX)
    cout << 0;
  else
    cout << ans;
}
