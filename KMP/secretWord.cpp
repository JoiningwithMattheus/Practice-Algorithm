//--- Z ---
#include <bits/stdc++.h>
using namespace std;
vector<int> z_function(const string& s)
{
  int n = s.size();
  vector<int> z(n, 0);
  int l = 0, r = 0;
  for (int i = 1; i < n; i++)
  {
    if (i <= r)
    {
      z[i] = min(r - i + 1, z[i - l]);
    }
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
    if (i + z[i] - 1 > r)
    {
      l = i;
      r = i + z[i] - 1;
    }
  }
  return z;
}
int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int test;
  cin >> test;
  while (test--)
  {
    string s;
    cin >> s;
    string r = s;
    reverse(r.begin(), r.end());
    int n = s.size();
    string txt = s + "#" + r;
    auto z = z_function(txt);
    int best = 0;
    for (int i = n + 1; i < (int)z.size(); i++)
    {
      best = max(best, z[i]);
    }

    for (int i = best - 1; i >= 0; i--)
    {
      cout << s[i];
    }
    cout << "\n";
  }
}

// -- KMP --
// #include <bits/stdc++.h>
// using namespace std;
// int main()
// {
//   ios::sync_with_stdio(false);
//   cin.tie(nullptr);
//   int test;
//   cin >> test;
//   while (test--)
//   {
//     string s;
//     cin >> s;
//     string r = s;
//     reverse(r.begin(), r.end());
//     int n = s.size();
//     vector<int> pi(n, 0);
//     for (int i = 1; i < n; i++)
//     {
//       int j = pi[i - 1];
//       while (j > 0 && s[i] != s[j])
//       {
//         j = pi[j - 1];
//       }
//       if (s[i] == s[j]) j++;
//       pi[i] = j;
//     }
//     int j = 0;
//     int best = 0;
//     for (char c : r)
//     {
//       while (j > 0 && s[j] != c) j = pi[j - 1];
//       if (s[j] == c) j++;
//       best = max(best, j);
//     }

//     auto res = s.substr(0, best);
//     reverse(res.begin(), res.end());

//     cout << res << "\n";
//   }
// }