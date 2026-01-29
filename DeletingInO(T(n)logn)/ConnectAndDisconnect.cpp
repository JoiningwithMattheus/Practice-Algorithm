#include <bits/stdc++.h>
using namespace std;

struct dsu_save
{
    int u, ru;
    int v, rv;
    dsu_save() {}
    dsu_save(int _u, int rank_u, int _v, int rank_v) : u(_u), ru(rank_u), v(_v), rv(rank_v)
    {
    }
};

struct dsu_with_rollbacks
{
    vector<int> p, rnk;
    int comps;
    stack<dsu_save> op;

    dsu_with_rollbacks() {}

    dsu_with_rollbacks(int n)
    {
        p.resize(n);
        rnk.resize(n, 0);
        for (int i = 0; i < n; i++)
        {
            p[i] = i;
        }
        comps = n;
    }

    int find_set(int v)
    {
        return (v == p[v]) ? v : find_set(p[v]);
    }

    bool unite(int u, int v)
    {
        u = find_set(u);
        v = find_set(v);

        if (u == v)
            return false;

        comps--;
        if (rnk[v] > rnk[u])
            swap(u, v);

        op.push({u, rnk[u], v, rnk[v]});
        p[v] = u;
        if (rnk[u] == rnk[v])
        {
            rnk[u]++;
        }
        return true;
    }

    void rollback()
    {
        if (op.empty())
            return;

        dsu_save x = op.top();
        op.pop();
        comps++;
        p[x.v] = x.v;
        rnk[x.v] = x.rv;
        p[x.u] = x.u;
        rnk[x.u] = x.ru;
    }
};

struct query
{
    int u, v;
    bool united;
    query(int u_, int v_) : u(u_), v(v_) {}
};

struct QueryTree
{
    vector<vector<query>> t;
    dsu_with_rollbacks dsu;
    int T;

    QueryTree() {}

    QueryTree(int _T, int n) : T(_T)
    {
        dsu = dsu_with_rollbacks(n);
        t.resize(4 * T + 4);
    }

    void add_to_tree(int v, int l, int r, int ul, int ur, query q)
    {
        if (ul > ur)
            return;
        if (l == ul && r == ur)
        {
            t[v].push_back(q);
            return;
        }
        int mid = (l + r) >> 1;
        add_to_tree(2 * v, l, mid, ul, min(mid, ur), q);
        add_to_tree(2 * v + 1, mid + 1, r, max(ul, mid+1), ur, q);
    }

    void add_query(query q, int l, int r)
    {
        add_to_tree(1, 0, T - 1, l, r, q);
    }

    void dfs(int v, int l, int r, vector<int> &ans)
    {
        for (query &q : t[v])
        {
            q.united = dsu.unite(q.u, q.v);
        }
        if (l == r)
        {
            ans[l] = dsu.comps;
        }
        else
        {
            int mid = (l + r) >> 1;
            dfs(2 * v, l, mid, ans);
            dfs(2 * v + 1, mid + 1, r, ans);
        }
        for(query q: t[v]){
            if(q.united){
                dsu.rollback();
            }
        }
    }
};

struct storage
{
    int u, v;
    storage(int u_, int v_) : u(u_), v(v_) {}
    bool operator==(const storage &st) const
    {
        return st.u == u && st.v == v;
    }
};
struct storageHash
{
    size_t operator()(const storage &st) const
    {
        return hash<long long>()((static_cast<long long>(st.u) << 16) ^ static_cast<long long>(st.v));
    };
};

int main()
{
    int n, m;
    ifstream input("connect.in");
    ofstream output("connect.out");
    if(!input.is_open()){
        cerr << "Cannot open the files";
    }
    input >> n >> m;
    if(m == 0) return 0; // handle case m = 0
    QueryTree QT(m, n);
    unordered_map<storage, vector<pair<int, int>>, storageHash> st;
    vector<int> ind;
    unordered_set<storage, storageHash> edges;
    vector<int> ans(m);
    for (int i = 0; i < m; i++)
    {
        char c;
        input >> c;
        int u, v;
        if (c == '+')
        {
            input >> u >> v;
            u--, v--; // match index
            if(v > u) swap(u, v); // so that mapping is correct
            st[{u, v}].push_back({i, m-1});// not m
            edges.insert({u, v});
        }
        else if (c == '-')
        {
            input >> u >> v;
            u--, v--;
            if(v > u) swap(u, v);
            st[{u, v}].back().second = i-1; // the previous one
        }
        else
        {
            ind.push_back(i);
        }
    }
    for (auto [u, v] : edges)
    {
        for (auto [l, r] : st[storage(u, v)])
        {
             QT.add_query(query(u, v), l, r);
        }
    }
    QT.dfs(1, 0, m - 1, ans);
    for (int id : ind)
    {
        output << ans[id] << "\n";
    }
}