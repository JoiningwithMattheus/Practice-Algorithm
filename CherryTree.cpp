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
        vector<vector<int>> adjList(n);
        for (int i = 0; i < (n - 1); i++)
        {
            int u, v;
            cin >> u >> v;
            u--, v--;
            adjList[u].push_back(v);
            adjList[v].push_back(u);
        }

        vector<int> order, parent(n, -1);
        stack<int> st;
        st.push(0);
        parent[0] = 0;
        while (!st.empty())
        {
            int u = st.top();
            st.pop();
            order.push_back(u);
            for (int v : adjList[u])
            {
                if (parent[v] == -1)
                {
                    parent[v] = u;
                    st.push(v);
                }
            }
        }

        reverse(order.begin(), order.end());
        vector<vector<bool>> dp(n, vector<bool>(3, false));

        for (int u : order)
        {
            if (adjList[u].size() == 1 && u != 0) // be careful with the root
            {
                dp[u][1] = true;
                continue;
            }
            vector<bool> dpson(3, false);
            dpson[0] = true;
            for (int v : adjList[u])
            {
                if (v == parent[u])
                    continue;
                vector<bool> NEW(3, false);
                for (int i = 0; i < 3; i++)
                {
                    if (!dp[v][i])
                        continue;
                    for (int j = 0; j < 3; j++)
                    {
                        if (!dpson[j])
                            continue;
                        NEW[(i + j) % 3] = true;
                    }
                }
                dpson = NEW;
            }
            dp[u][0] = dp[u][0] | dpson[0];
            dp[u][1] = dp[u][1] | dpson[1];
            dp[u][2] = dp[u][2] | dpson[2];

            dp[u][1] = true; // can shake at root
        }
        if (dp[0][0])
        {
            cout << "YES\n";
        }
        else
        {
            cout << "NO\n";
        }
    }
}