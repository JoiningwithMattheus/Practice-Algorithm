#include <bits/stdc++.h>
using namespace std;

vector<int> pref(const string& s)
{
  int n = s.length();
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
  auto pi = pref(pat);
  int m = pat.size();
  int j = 0;
  vector<int> pos;
  for (int i = 0; i < (int)txt.size(); i++)
  {
    while (j > 0 && pat[j] != txt[i]) j = pi[j - 1];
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
  int n;
  while (cin >> n)
  {
    string txt, pat;
    cin >> pat >> txt;
    if (txt.size() < pat.size())
    {
      cout << "\n";
      continue;
    }
    auto pos = KMP(txt, pat);
    if (!pos.empty())
      for (auto x : pos)
      {
        cout << x << "\n";
      }
    cout << "\n";
  }
}