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
        int n, m;
        cin >> n >> m;
        string s;
        cin >> s;
        unordered_set<int> B;
        int temp;
        vector<int> result;
        for (int i = 0; i < m; i++)
        {
            cin >> temp;
            result.push_back(temp);
            B.insert(temp);
        }
        size_t current = 1;
        for (int i = 0; i < n; i++)
        {
            //    cout << current << " ";
            if (i >= 1 && s[i - 1] == 'B')
            {
                do
                {
                    current++;
                } while (B.count(current));
            }
            if (s[i] == 'B')
            {
                do
                {
                    current++;
                } while (B.count(current));
            }
            else if (s[i] == 'A')
            {
                current++;
            }
            if (!B.count(current))
            {
                B.insert(current);
                result.push_back(current);
            }
        }
        sort(result.begin(), result.end());
        cout << result.size() << "\n";
        for (size_t i = 0; i < (result.size() - 1); i++)
        {
            cout << result[i] << " ";
        }
        cout << result.back() << "\n";
    }
}
/*
1
5 2
ABABB
1 7
*/