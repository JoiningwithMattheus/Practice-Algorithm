#include <bits/stdc++.h>
using namespace std;
int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n, m;
        cin >> n >> m;
        int fav[m];
        int maxele = 0;
        int maxindex = 0;
        for (int i = 0; i < m; i++)
        {
            cin >> fav[i];
            if (fav[i] > maxele)
            {
                maxele = fav[i];
                maxindex = i;
            }
        }
        if (maxindex != (m - 1) || maxele < m)
            cout << 1 << "\n";
        else
            cout << n - maxele + 1 << "\n";
    }
}