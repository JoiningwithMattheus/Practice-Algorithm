#include <bits/stdc++.h>
using namespace std;

// vector<int> pref(const string& s)
// {
//   int n = s.size();
//   vector<int> pi(n, 0);
//   for (int i = 1; i < n; i++)
//   {
//     int j = pi[i - 1];
//     while (j > 0 && s[i] != s[j]) j = pi[j - 1];
//     if (s[i] == s[j]) j++;
//     pi[i] = j;
//   }
//   return pi;
// }

// vector<int> cnt_occurences(const string& txt, const string& pat)
// {
//   int m = pat.size();
//   auto pi = pref(pat);
//   vector<int> pos;
//   int j = 0;
//   for (int i = 0; i < (int)pat.size(); i++)
//   {
//     while (j > 0 && txt[i] != pat[j]) j = pi[j - 1];

//     if (txt[i] == pat[j]) j++;

//     if (j == (int)pat.size())
//     {
//       pos.push_back(i - pat.size() + 1);
//       j = pi[j - 1];
//     }
//   }
//   return pos;
// }

using ull = unsigned long long;
static const ull B1 = 911382323ull;
static const ull B2 = 972663749ull;
static const ull V1 = 97266353ull;
static const ull V2 = 911382323ull;

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int test;
  cin >> test;
  while (test--)
  {
    int N, M;
    cin >> N >> M;
    vector<string> mat(N);
    for (int i = 0; i < N; i++)
    {
      cin >> mat[i];
    }
    int X, Y;
    cin >> X >> Y;
    vector<string> pat(X);
    for (int i = 0; i < X; i++)
    {
      cin >> pat[i];
    }

    if (M < X || N < Y)
    {
      cout << 0 << "\n";
      continue;
    }

    vector<ull> powB1(M + 1, 1), powB2(M + 1, 1), powV1(N + 1, 1), powV2(N + 1, 1);

    for (int i = 1; i <= M; i++)
    {
      powB1[i] = powB1[i - 1] * B1;
      powB2[i] = powB2[i - 1] * B2;
    }

    for (int i = 1; i <= N; i++)
    {
      powV1[i] = powV1[i - 1] * V1;
      powV2[i] = powV2[i - 1] * V2;
    }

    vector<vector<ull>> pref1(N, vector<ull>(M + 1, 0));
    vector<vector<ull>> pref2(N, vector<ull>(M + 1, 0));

    for (int i = 0; i < N; i++)
    {
      for (int j = 0; j < M; j++)
      {
        ull val = mat[i][j] - 'a' + 1;
        pref1[i][j + 1] = pref1[i][j] * B1 + val;
        pref2[i][j + 1] = pref2[i][j] * B2 + val;
      }
    }

    vector<vector<ull>> Ppref1(X, vector<ull>(Y + 1, 0));
    vector<vector<ull>> Ppref2(X, vector<ull>(Y + 1, 0));

    for (int i = 0; i < X; i++)
    {
      for (int j = 0; j < Y; j++)
      {
        ull val = pat[i][j] - 'a' + 1;
        Ppref1[i][j + 1] = Ppref1[i][j] * B1 + val;
        Ppref2[i][j + 1] = Ppref2[i][j] * B2 + val;
      }
    }

    vector<ull> pRow1(X), pRow2(X);
    for (int i = 0; i < X; i++)
    {
      pRow1[i] = Ppref1[i][Y];
      pRow2[i] = Ppref2[i][Y];
    }

    ull pHash1 = 0, pHash2 = 0;

    for (int i = 0; i < X; i++)
    {
      pHash1 = pHash1 * V1 + pRow1[i];
      pHash2 = pHash2 * V2 + pRow2[i];
    }

    long long ans = 0;
    int H = N - X + 1, W = M - Y + 1;

    for (int c = 0; c < W; c++)
    {
      vector<ull> vPref1(N + 1, 0), vPref2(N + 1, 0);
      for (int r = 0; r < N; r++)
      {
        // hashing string with pre[r] - pre[l] * B[r-l]
        ull rowHash1 = pref1[r][c + Y] - pref1[r][c] * powB1[Y];
        ull rowHash2 = pref2[r][c + Y] - pref2[r][c] * powB2[Y];

        vPref1[r + 1] = vPref1[r] * V1 + rowHash1;
        vPref2[r + 1] = vPref2[r] * V2 + rowHash2;
      }
      for (int r = 0; r < H; r++)
      {
        ull curHash1 = vPref1[r + X] - vPref1[r] * powV1[X];
        ull curHash2 = vPref2[r + X] - vPref2[r] * powV2[X];

        if (curHash1 == pHash1 && curHash2 == pHash2) ans++;
      }
    }
    cout << ans << "\n";
  }
}