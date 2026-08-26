#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;
int n, m, k;

const int maxD = 2e3 + 10;
const int maxK = 1e3 + 10;

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<ll> inv(maxD, 1);
  for (int i = 2; i < maxD; i++)
  {
    inv[i] = MOD - MOD / i * inv[MOD % i] % MOD;
  }

  vector<vector<ll>> c(maxK, vector<ll>(maxK));
  c[0][0] = 1;
  for (int p = 1; p < maxK; p++)
  {
    for (int j = 1; j <= p; j++)
    {
      c[p][j] = 1LL * j * (c[p - 1][j] + c[p - 1][j - 1]) % MOD;  // plus, not -
    }
  }
  int test;
  cin >> test;
  while (test--)
  {
    cin >> m >> n >> k;
    vector<ll> C(m + k + 1, 1);
    ll N = n + m;
    for (int r = 1; r <= m + k; r++)
    {
      C[r] = C[r - 1] * ((N - r + 1) % MOD + MOD) % MOD * inv[r] % MOD;
    }

    ll ans = 0;
    for (int i = 0; i <= k; i++)
    {
      ans = (ans + c[k][i] * C[i + m] % MOD + MOD) % MOD;
    }

    cout << ans << "\n";
  }
}

/*
General Formula

The answer is:

f(m, n, k) = sum j = 0 to k:
             c[k][j] * C(n + m, m + j)
where:

c[k][j] = j! * StirlingSecondKind(k, j)
But you do not need to know Stirling numbers deeply. You can compute c[k][j] by DP.

Coefficient DP

Base:

c[0][0] = 1
Recurrence:

c[k][j] = j * (c[k - 1][j] + c[k - 1][j - 1])
Modulo 1e9 + 7.

Why this recurrence exists:

n^k = n * n^(k - 1)
and multiplying binomial-basis terms by n transforms coefficients in this pattern.

So precompute:

c[0][0] = 1;

for (int p = 1; p <= 1000; p++) {
    for (int j = 1; j <= p; j++) {
        c[p][j] = 1LL * j * (c[p - 1][j] + c[p - 1][j - 1]) % MOD;
    }
}
Per Query

For query (m, n, k):

answer = sum j = 0 to k:
         c[k][j] * C(n + m, m + j)
Since:

m <= 1000
k <= 1000
we only need binomial values with small bottom index:

m + j <= 2000
So each query can be done in about:

O(m + k)
after precomputing modular inverses.

Why This Is Better Than Normal DP

Naive DP would be:

dp[0][i] = i^k
dp[m][i] = dp[m][i - 1] + dp[m - 1][i]
But n <= 1e9, so we cannot build dp over n.

The trick is:

Do DP over the formula coefficients, not over n.*/
