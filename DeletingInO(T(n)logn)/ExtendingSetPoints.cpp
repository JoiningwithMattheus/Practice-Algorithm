#include <bits/stdc++.h>
#include <unordered_set>
using namespace std;
const int n = 6e5 + 10;
const int maxn = 3e5 + 5;
long long curAns = 0;

vector<int> Xset(n, 0), Yset(n, 0);

struct dsu_save
{
    int u, v;
    int rnku;
    int cntX_u;
    int cntY_u;
    long long prevAns;
    dsu_save(int v_, int u_, int rnku_,
             int cntX_u, int cntY_u,
             long long prevA) : u(u_), v(v_), rnku(rnku_),
                                cntX_u(cntX_u), cntY_u(cntY_u), prevAns(prevA) {}
};

struct dsu_with_rollbacks
{
    vector<int> p, rnk;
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
    }

    int findset(int v)
    {
        return (v == p[v]) ? v : findset(p[v]);
    }

    bool unite(int u, int v)
    {
        int pu = findset(u);
        int pv = findset(v);
        if (pu == pv)
            return false;
        if (rnk[pv] > rnk[pu])
        {
            swap(pu, pv);
        }

        // SAVE BEFORE MODIFICATION
        op.push({pv, pu, rnk[pu], // take pv & pu (just the roots) to save!!!
                 Xset[pu], Yset[pu], curAns});

        curAns -= 1LL * Xset[pu] * Yset[pu] + 1LL * Xset[pv] * Yset[pv];
        Xset[pu] += Xset[pv];
        Yset[pu] += Yset[pv];
        curAns += Xset[pu] * 1LL * Yset[pu];
        if (rnk[pv] == rnk[pu])
            rnk[pu]++;
        p[pv] = pu;
        return true;
    }

    void rollbacks()
    {
        if (op.empty())
        {
            return;
        }
        auto x = op.top();
        op.pop();
        p[x.v] = x.v; // should be first
        Xset[x.u] = x.cntX_u;
        Yset[x.u] = x.cntY_u;
        curAns = x.prevAns;
        rnk[x.u] = x.rnku;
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

    explicit QueryTree(int T, int n) : T(T)
    {
        t.resize(4 * T + 10);
        dsu = dsu_with_rollbacks(n);
    }

    void add_to_tree(int v, int l, int r, int tl, int tr, query &q)
    {
        if (tl > tr)
        {
            return;
        }
        if (tl == l && tr == r)
        {
            t[v].push_back(q);
            return; // VERY IMPORTANT
        }
        int mid = (l + r) >> 1;
        add_to_tree(2 * v, l, mid, tl, min(mid, tr), q); // MIN NOT MAX
        add_to_tree(2 * v + 1, mid + 1, r, max(tl, mid + 1), tr, q);
    }

    void add_query(query &q, int l, int r)
    {
        add_to_tree(1, 0, T - 1, l, r, q);
    }

    void dfs(int v, int l, int r, vector<long long> &ans)
    {
        for (query &q : t[v])
        // Q SHOULD BE PASSED BY REFERENCE BECAUSE OF UNITED STATE CHANGE
        {
            q.united = dsu.unite(q.u, q.v);
        }
        if (l == r)
        {
            ans[l] = curAns;
        }
        else
        {
            int mid = (l + r) >> 1;
            dfs(2 * v, l, mid, ans);
            dfs(2 * v + 1, mid + 1, r, ans);
        }
        for (query &q : t[v])
        {
            if (q.united)
            {
                dsu.rollbacks();
            }
        }
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    QueryTree QT(T, n);
    map<pair<int, int>, int> st;
    for (int i = 0; i < T; i++)
    {
        int x, y;
        cin >> x >> y;
        y += maxn;
        Xset[x] = 1;
        Yset[y] = 1;
        auto p = make_pair(x, y);
        if (st.count(p))
        {
            query q = query(x, y);
            QT.add_query(q, st[p], i - 1);
            st.erase(p);
        }
        else
            st[p] = i;
    }
    for(auto x : st){
        query q = query(x.first.first, x.first.second);
        QT.add_query(q, x.second, T-1);
    }
    // for (auto &p : allE)
    // {
    //auto q = query(p.x, p.y);
    // while (!st[p].empty())
    // {
    //     if (st[p].size() == 1) // st[p]@@
    //     {
    //         QT.add_query(q, st[p].back(), T - 1);
    //         st[p].pop_back();
    //     }
    //     else
    //     {
    //         int l = st[p][0];
    //         st[p].erase(st[p].begin());
    //         int r = st[p][0];
    //         st[p].erase(st[p].begin());
    //         QT.add_query(q, l, r - 1);
    //     }// TWO CASES
    // }
    // auto &vec = st[p];
    // for (int i = 0; i + 1 < (int)vec.size(); i += 2)
    // {
    //     QT.add_query(q, vec[i], vec[i + 1] - 1);
    // }
    // if (vec.size() % 2)
    //     QT.add_query(q, vec.back(), T - 1);
    // }
    vector<long long> ans(T);
    QT.dfs(1, 0, T - 1, ans);
    for (int i = 0; i < T; i++)
    {
        cout << ans[i] << " ";
    }
}