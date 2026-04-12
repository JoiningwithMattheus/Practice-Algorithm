#include <bits/stdc++.h>
using namespace std;

vector<int> pref(const string& s)
{
  int n = s.length();
  vector<int> pi(n, 0);
  for (int i = 1; i < n; i++)
  {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j])
    {
      j = pi[j - 1];
    }
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}

int countOccurentKMP(const string& txt, const string& pat)
{
  string s = pat + "$" + txt;
  vector<int> pi = pref(s);
  int m = pat.length();
  int cnt = 0;
  for (int i = m + 1; i < (int)s.size(); i++)
  {
    if (pi[i] == m) cnt++;
  }
  return cnt;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int test;
  cin >> test;
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  while (test--)
  {
    string a, w, s;
    getline(cin, a);
    getline(cin, w);
    getline(cin, s);
    unordered_map<char, int> pos;
    for (int i = 0; i < (int)a.size(); i++)
    {
      pos[a[i]] = i;
    }
    vector<int> ans;
    for (int i = 0; i < (int)a.length(); i++)
    {
      string pat = w;
      for (int j = 0; j < (int)w.length(); j++)
      {
        pat[j] = a[(pos[w[j]] + i) % (int)a.length()];
      }
      if (countOccurentKMP(s, pat) == 1) ans.push_back(i);
    }
    if (ans.empty())
      cout << "no solution\n";
    else if (ans.size() == 1)
      cout << "unique: " << ans[0] << "\n";
    else
    {
      cout << "ambiguous: ";
      for (int i = 0; i < (int)ans.size() - 1; i++)
      {
        cout << ans[i] << " ";
      }
      cout << ans.back() << "\n";
    }
  }
}