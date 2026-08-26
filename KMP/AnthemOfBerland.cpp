#include <bits/stdc++.h>
using namespace std;

vector<int> pref(const string& s)
{
  int n = s.size();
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

vector<int> KMP(const string& txt, const string& pat)
{
  int m = pat.size();
  auto pi = pref(pat);
  vector<int> pos;
  int j = 0;
  for (int i = 0; i < (int)txt.size(); i++)
  {
    while (j > 0 && txt[i] != pat[j]) j = pi[j - 1];
    if (txt[i] == pat[j]) j++;
    if (j == m)
    {
      pos.push_back(i - m + 1);
      j = pi[j - 1];
    }
  }
  return pos;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  string txt, pat;
  cin >> txt >> pat;
  int n = txt.size(), m = pat.size();
  vector<array<int, 26>> go(m);
  auto pi = pref(pat);
  for (int i = 0; i < 26; i++)
  {
    go[0][i] = (pat[0] - 'a' == i ? 1 : 0);  // pat[0]
  }
  for (int i = 1; i < m; i++)
  {
    for (int j = 0; j < 26; j++)
    {
      if (pat[i] - 'a' == j)
      {
        go[i][j] = i + 1;
      }
      else
      {
        go[i][j] = go[pi[i - 1]][j];
      }
    }
  }
  vector<vector<int>> dp(n + 1, vector<int>(m, -1e9));

  dp[0][0] = 0;

  int ans = 0;
  for (int i = 0; i < n; i++)
  {
    for (int st = 0; st < m; st++)
    {
      if (dp[i][st] < -1e8) continue;
      auto try_char = [&](char ch)
      {
        int c = ch - 'a';
        int nst = go[st][c];
        int add = 0;
        if (nst == m)
        {
          add = 1;
          nst = pi[m - 1];
        }
        dp[i + 1][nst] = max(dp[i][st] + add, dp[i + 1][nst]);
        ans = max(ans, dp[i + 1][nst]);
        // cout << dp[i + 1][nst] << " ";
      };
      if (txt[i] == '?')
      {
        for (char ch = 'a'; ch <= 'z'; ch++) try_char(ch);
      }
      else
      {
        try_char(txt[i]);
      }
    }
  }
  cout << ans;
}