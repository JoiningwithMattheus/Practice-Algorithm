#include <bits/stdc++.h>
using namespace std;

vector<int> dfs(vector<int> path, unordered_map<int, vector<int>> adj, int start)
{
    stack<int> st;
    vector<int> it(path.size()), visited(path.size());
    st.push(start);
    vector<int> ans;
    ans.push_back(start);
    visited[start] = 1;
    while (!st.empty())
    {
        int u = st.top();
        if (it[u] < (int)adj[u].size())
        {
            int v = adj[u][it[u]++];
            if (visited[v])
                continue;

            visited[v] = 1;
            ans.push_back(v);
            st.push(v);
            path[v] = -path[v];
        }
        else{
            st.pop();
            if(st.empty()) break;
            int p = st.top();

            ans.push_back(p);
            path[p] = -path[p];

            if(path[u] == -1){
                ans.push_back(u);
                path[u] = 1;
                ans.push_back(p);
                path[p] = -path[p];
            }
        }
    }
    if(path[start] == -1){
        int c = adj[start][0];
        ans.push_back(c);
        path[c] = -path[c];
        ans.push_back(start);
        path[start] = -path[start];
        ans.push_back(c);
        path[c] = -path[c];
    }
    return ans;
}

int main()
{
    int n;
    cin >> n;
    vector<int> path(n + 1);
    int count = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> path[i];
        if (path[i] == -1)
            count++;
    }
    if (count == 0)
    {
        cout << 1;
        return 0;
    }
    unordered_map<int, vector<int>> adj;
    for (int i = 0; i < (n - 1); i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    auto ans = dfs(path, adj, 1);
    for (size_t i = 0; i < ans.size(); i++)
    {
        cout << ans[i] << " ";
    }
}
