#include <bits/stdc++.h>
using namespace std;

vector<int> pref(const string& s)
{
  int n = static_cast<int>(s.length());
  vector<int> pi(n, 0);
  for (int i = 1; i < n; i++)
  {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  string s;
  while (cin >> s && s != "*")
  {
    int n = s.length();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int len = 1; len <= n; len++)
    {
      for (int l = 0; (l + len - 1) < n; l++)
      {
        int r = l + len - 1;
        dp[l][r] = len;
        for (int mid = l; mid < r; mid++) dp[l][r] = min(dp[l][r], dp[l][mid] + dp[mid + 1][r]);
        string cur = s.substr(l, len);
        auto pi = pref(cur);
        int m = pi.size();
        int period = m - pi[m - 1];
        if (m % period == 0 && period < len) dp[l][r] = min(dp[l][r], dp[l][l + period - 1]);
      }
    }
    cout << dp[0][n - 1] << "\n";
  }
}
