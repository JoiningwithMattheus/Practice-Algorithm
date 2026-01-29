#include <bits/stdc++.h>
using namespace std;

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<long long> blue(n + 1), red(n + 1);
        vector<long long> dpmax(n+1), dpmin(n+1);
        for (int i = 1; i <= n; i++)
        {
            cin >> blue[i];
        }
        for (int i = 1; i <= n; i++)
        {
            cin >> red[i];
        }
        dpmin[0] = 0;
        dpmax[0] = 0;
        for(int i=1; i<=n; i++){
            dpmin[i] = min(dpmin[i-1] - blue[i], red[i] - dpmax[i-1]);
            dpmax[i] = max(dpmax[i-1] - blue[i], red[i] - dpmin[i-1]);
        }
        cout << max(dpmin[n], dpmax[n]) << "\n";
    }
}
/*
1
7 3
1001000
*/
/*
1
3
4 -8 -1
-3 -7 0
1
5
-3 1 0 7 1
-5 3 -1 4 -5
*/