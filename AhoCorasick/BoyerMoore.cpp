#include <bits/stdc++.h>
using namespace std;

void preprocessGoodSuffix(string pat, int *shift, int *bpos)
{
    int m = pat.size();
    int i = m, j = m + 1;
    bpos[i] = j;
    while (i > 0)
    {
        while (j <= m && pat[i - 1] != pat[j - 1])
        {
            if (shift[j] == 0)
            {
                shift[j] = j - i;
            }
            j = bpos[j];
        }
        i--, j--;
        bpos[i] = j;
    }
}

void preprocessCase2(int m, int *shift, int *bpos)
{
    int j = bpos[0];
    for (int i = 0; i <= m; i++)
    {
        if (shift[i] == 0)
        {
            shift[i] = j;
        }
        if (i == j)
            j = bpos[i];
    }
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        string s;
        cin >> s;
        int q;
        cin >> q;
        while (q--)
        {
            string pat;
            cin >> pat;
            int m = pat.size();
            int shift[m + 1];
            int bpos[m + 1];
            fill(shift, shift + m + 1, 0);
            preprocessGoodSuffix(pat, shift, bpos);
            preprocessCase2(m, shift, bpos);
            int i = 0;
            bool found = false;
            while ((i <= (s.size() - m)) && !found)
            {
                int j = m - 1;
                while (j >= 0 && s[i + j] == pat[j])
                    j--;
                if (j < 0)
                {
                    found = true;
                    break;
                }
                else
                {
                    i += shift[j + 1];
                }
            }
            if (!found)
                cout << "n\n";
            else
                cout << "y\n";
        }
    }
}