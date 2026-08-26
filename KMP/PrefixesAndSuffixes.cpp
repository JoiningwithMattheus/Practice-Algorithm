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
  string s;
  cin >> s;
  int n = s.size();
  vector<pair<int, int>> ans;
  auto pi = pref(s);
  vector<int> cnt(n + 1);

  for (int i = 0; i < n; i++)
  {
    cnt[pi[i]]++;
  }

  for (int i = n; i > 0; i--)
  {
    cnt[pi[i - 1]] += cnt[i];
  }

  int len = n;
  while (len > 0)
  {
    ans.push_back({len, cnt[len]});
    len = pi[len - 1];
  }

  cout << ans.size() << "\n";
  for (int i = (int)ans.size() - 1; i >= 0; i--)
  {
    cout << ans[i].first << " " << ans[i].second + 1 << "\n";
  }
}