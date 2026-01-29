#include <bits/stdc++.h>
using namespace std;
int main()
{
    int test;
    cin >> test;
    vector<pair<int, int>> box, place;
    while (test--)
    {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= m; j++)
            {
                char c;
                cin >> c;
                if (c == 'B')
                {
                    box.push_back({i, j});
                }
                else if (c == 'X')
                {
                    place.push_back({i, j});
                }
            }
        }
    }
}