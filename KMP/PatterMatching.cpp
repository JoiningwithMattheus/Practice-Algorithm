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

vector<int> cnt_kmp(const string& txt, const string& pat)
{
  int m = pat.length();
  auto pi = pref(pat);
  int j = 0;
  vector<int> pos;
  for (int i = 0; i < (int)txt.length(); i++)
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
  int test;
  cin >> test;
  while (test--)
  {
    string txt, pat;
    cin >> txt >> pat;
    if (pat.size() > txt.size())
    {
      cout << "Not Found\n\n";
      continue;
    }
    auto pos = cnt_kmp(txt, pat);
    if (pos.size() == 0)
      cout << "Not Found\n\n";
    else
    {
      cout << pos.size() << "\n";
      for (auto x : pos)
      {
        cout << x + 1 << " ";
      }
      cout << "\n\n";
    }
  }
}