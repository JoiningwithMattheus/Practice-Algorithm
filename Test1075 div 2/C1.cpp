#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<int> p(n + 1, 0);
        vector<char> used(n + 1, 0);

        p[n] = 1;
        used[1] = 1;

        for (int i = 2; i <= n - 1; ++i)
        {
            int val = i ^ 1;
            p[i] = val;
            used[val] = 1;
        }

        int rem = -1;
        for (int v = 1; v <= n; ++v)
            if (!used[v])
            {
                rem = v;
                break;
            }
        p[1] = rem;

        for (int i = 1; i <= n; ++i)
        {
            if (i > 1)
                cout << ' ';
            cout << p[i];
        }
        cout << '\n';
    }
    return 0;
}
