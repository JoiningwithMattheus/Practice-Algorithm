// stress_compare.cpp
// Compile: g++ -O2 -std=c++17 stress_compare.cpp -o stress_compare
// Run: ./stress_compare

// #include <bits/stdc++.h>
// using namespace std;
// using ll = long long;
// const ll INFLL = (ll)9e18;

// struct Line { ll m,b; Line(ll _m=0,ll _b=INFLL):m(_m),b(_b){}
//     long long eval(long long x) const {
//         __int128 t = (__int128)m * x + (__int128)b;
//         if (t > INFLL) return INFLL;
//         if (t < -INFLL) return -INFLL;
//         return (long long)t;
//     }
// };

// struct Node {
//     Line line;
//     unique_ptr<Node> left=nullptr, right=nullptr;
//     bool has=false;
// };

// struct LiChao {
//     const vector<ll>* xs = nullptr;
//     LiChao() = default;
//     LiChao(const vector<ll>& v): xs(&v) {}
//     void add_line(Line nw, int l, int r, unique_ptr<Node>& node) {
//         if (!node) node = make_unique<Node>();
//         if (!node->has) { node->line = nw; node->has = true; return; }
//         int m = (l + r) >> 1;
//         ll xL = (*xs)[l], xM = (*xs)[m], xR = (*xs)[r];
//         Line lo = node->line, hi = nw;
//         if (lo.eval(xM) > hi.eval(xM)) swap(lo, hi);
//         node->line = lo;
//         if (l == r) return;
//         if (hi.eval(xL) < lo.eval(xL)) add_line(hi, l, m, node->left);
//         else if (hi.eval(xR) < lo.eval(xR)) add_line(hi, m+1, r, node->right);
//     }
//     long long query(const unique_ptr<Node>& node, int l, int r, int idx) const {
//         if (!node) return INFLL;
//         ll x = (*xs)[idx];
//         ll res = node->has ? node->line.eval(x) : INFLL;
//         if (l == r) return res;
//         int mid = (l + r) >> 1;
//         if (idx <= mid) return min(res, node->left ? query(node->left, l, mid, idx) : INFLL);
//         else return min(res, node->right ? query(node->right, mid+1, r, idx) : INFLL);
//     }
//     void merge(const unique_ptr<Node>& src, unique_ptr<Node>& dst, int l, int r) {
//         if (!src) return;
//         if (src->has) add_line(src->line, l, r, dst);
//         if (l == r) return;
//         int mid = (l + r) >> 1;
//         if (src->left) merge(src->left, dst, l, mid);
//         if (src->right) merge(src->right, dst, mid+1, r);
//     }
// };

// // ---------- brute solver ----------
// vector<ll> brute_solve(int n, const vector<ll>& a, const vector<ll>& b, const vector<vector<int>>& adj) {
//     vector<int> parent(n, -1), order;
//     // build parent + postorder
//     vector<int> st; st.push_back(0); parent[0] = -1;
//     while (!st.empty()) {
//         int u = st.back(); st.pop_back();
//         order.push_back(u);
//         for (int v: adj[u]) if (v != parent[u]) { parent[v] = u; st.push_back(v); }
//     }
//     reverse(order.begin(), order.end());
//     // gather subtree nodes for each u
//     vector<vector<int>> subtree(n);
//     for (int u = 0; u < n; ++u) {
//         vector<int> s;
//         function<void(int,int)> dfs = [&](int x,int p){
//             s.push_back(x);
//             for (int w: adj[x]) if (w!=p) dfs(w,x);
//         };
//         dfs(u, parent[u]);
//         subtree[u] = s;
//     }
//     vector<ll> dp(n,0);
//     for (int u: order) {
//         ll best = INFLL;
//         for (int j: subtree[u]) {
//             if (j==u) continue;
//             best = min(best, a[u]*b[j] + dp[j]);
//         }
//         dp[u] = (best==INFLL?0:best);
//     }
//     return dp;
// }

// // ---------- your LiChao+small-to-large solver (taken from your code) ----------
// vector<ll> lichao_solve(int n, const vector<ll>& a, const vector<ll>& b, const vector<vector<int>>& adj) {
//     // build parent + postorder via recursion (safe small n)
//     vector<int> parent(n,-1), order;
//     function<void(int,int)> dfs = [&](int u,int p){
//         parent[u]=p;
//         for (int v: adj[u]) if (v!=p) dfs(v,u);
//         order.push_back(u);
//     };
//     dfs(0,-1);
//     // compute heavy
//     vector<int> heavy(n,-1), sz(n,0);
//     for (int u: order) {
//         sz[u] = 1; int best=-1;
//         for (int v: adj[u]) if (v!=parent[u]) { sz[u]+=sz[v]; if (best==-1||sz[v]>sz[best]) best=v; }
//         heavy[u]=best;
//     }
//     vector<ll> xs = a;
//     sort(xs.begin(), xs.end());
//     xs.erase(unique(xs.begin(), xs.end()), xs.end());
//     int X = xs.size();
//     LiChao tree(xs);
//     auto ind = [&](ll val){ return int(lower_bound(xs.begin(), xs.end(), val)-xs.begin()); };
//     vector<unique_ptr<Node>> root(n);
//     vector<ll> dp(n,0);
//     for (int u: order) {
//         if (heavy[u] == -1) {
//             dp[u] = 0;
//             tree.add_line(Line(b[u], dp[u]), 0, X-1, root[u]);
//             continue;
//         }
//         root[u] = std::move(root[heavy[u]]);
//         for (int v: adj[u]) {
//             if (v==parent[u] || v == heavy[u]) continue;
//             if (root[v]) { tree.merge(root[v], root[u], 0, X-1); root[v].reset(); }
//         }
//         int id = ind(a[u]);
//         ll best = tree.query(root[u], 0, X-1, id);
//         dp[u] = (best==INFLL?0:best);
//         tree.add_line(Line(b[u], dp[u]), 0, X-1, root[u]);
//     }
//     return dp;
// }

// // ---------- random generator ----------
// std::mt19937_64 rng(123456);

// vector<pair<int,int>> random_tree_edges(int n) {
//     // random tree via parent linking
//     vector<int> perm(n); iota(perm.begin(), perm.end(), 0);
//     shuffle(perm.begin()+1, perm.end(), rng);
//     vector<pair<int,int>> edges;
//     for (int i=1;i<n;i++) {
//         int j = rng() % i;
//         edges.emplace_back(perm[i], perm[j]);
//     }
//     // convert to 1..n if needed
//     for (auto &e: edges) {
//         if (rng()%2) swap(e.first, e.second);
//     }
//     return edges;
// }

// int main(){
//     const int TRIALS = 5000;
//     const int MAXN = 25; // small so brute is cheap
//     for (int t=0;t<TRIALS;t++){
//         int n = uniform_int_distribution<int>(2, MAXN)(rng);
//         vector<ll> a(n), b(n);
//         for (int i=0;i<n;i++){
//             a[i] = uniform_int_distribution<int>(-1000,1000)(rng);
//             b[i] = uniform_int_distribution<int>(-1000,1000)(rng);
//         }
//         // random shape choice
//         vector<pair<int,int>> edges;
//         int shape = uniform_int_distribution<int>(0,3)(rng);
//         if (shape==0) {
//             // chain
//             for (int i=0;i<n-1;i++) edges.emplace_back(i,i+1);
//         } else if (shape==1) {
//             // star
//             int c = uniform_int_distribution<int>(0,n-1)(rng);
//             for (int i=0;i<n;i++) if (i!=c) edges.emplace_back(c,i);
//         } else {
//             edges = random_tree_edges(n);
//         }
//         vector<vector<int>> adj(n);
//         for (auto &e: edges) {
//             int u=e.first, v=e.second;
//             adj[u].push_back(v);
//             adj[v].push_back(u);
//         }

//         auto dpb = brute_solve(n,a,b,adj);
//         auto dpl = lichao_solve(n,a,b,adj);
//         if (dpb != dpl) {
//             cerr<<"Mismatch found on trial "<<t<<" n="<<n<<"\n";
//             // print input
//             cout<<n<<"\n";
//             for (int i=0;i<n;i++){ if(i) cout<<" "; cout<<a[i]; } cout<<"\n";
//             for (int i=0;i<n;i++){ if(i) cout<<" "; cout<<b[i]; } cout<<"\n";
//             for (auto &e: edges) cout<<e.first+1<<" "<<e.second+1<<"\n";
//             // print outputs
//             cerr<<"brute: ";
//             for (int i=0;i<n;i++) cerr<<dpb[i]<<" "; cerr<<"\n";
//             cerr<<"lct  : ";
//             for (int i=0;i<n;i++) cerr<<dpl[i]<<" "; cerr<<"\n";
//             return 0;
//         }
//     }
//     cerr<<"No mismatches after "<<TRIALS<<" trials\n";
//     return 0;
// }

// #include <bits/stdc++.h>
// using namespace std;
// using ll = long long;
// int main()
// {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int n;
//     cin >> n;
//     vector<int> a(n), b(n);
//     for (int i = 0; i < n; i++)
//     {
//         cin >> a[i];
//     }
//     for (int i = 0; i < n; i++)
//     {
//         cin >> b[i];
//     }
//     vector<vector<int>> adj(n);
//     for (int i = 0; i < (n - 1); i++)
//     {
//         int u, v;
//         cin >> u >> v;
//         u--, v--;
//         adj[u].push_back(v);
//         adj[v].push_back(u);
//     }
//     vector<int> st;
//     st.reserve(n);
//     st.push_back(0);
//     vector<int> order;
//     order.reserve(n);
//     vector<int> parent(n, -1);
//     while (!st.empty())
//     {
//         int u = st.back();
//         st.pop_back();
//         order.push_back(u);
//         for (int v : adj[u])
//         {
//             if (v == parent[u])
//                 continue;
//             st.push_back(v);
//             parent[v] = u;
//         }
//     }
//     reverse(order.begin(), order.end());

//     // for (int i : order)
//     // {
//     //     cout << i;
//     // }

//     vector<vector<int>> subtree(n);
//     for (int u : order)
//     {
//         vector<int> s;
//         function<void(int, int)> dfs = [&](int u, int p)
//         {
//             s.push_back(u);
//             for (int v : adj[u])
//             {
//                 if (v != p)
//                 {
//                     dfs(v, u);
//                 }
//             }
//         };
//         dfs(u, parent[u]);
//         subtree[u] = s;
//     }

//     vector<ll> dp(n, 0);
//     const ll INFLL = 9e18;

//     for (int u : order)
//     {
//         ll best = INFLL;
//         for (int v : subtree[u])
//         {
//             if (v != u)
//             {
//                 best = min(best, 1LL * a[u] * b[v] + dp[v]);
//             }
//         }
//         if (best == INFLL)
//         {
//             dp[u] = 0;
//         }
//         else
//         {
//             dp[u] = best;
//         }
//     }

//     for (int i = 0; i < n; i++)
//     {
//         cout << dp[i] << " ";
//     }
// }

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ULL = unsigned long long;
const ll INFLL = 9e18;

struct Line
{
    ll m, b;
    Line(ll _m = 0, ll _b = INFLL) : m(_m), b(_b) {}
    long long eval(long long x) const
    {
        // __int128 t = (__int128)m * x + (__int128)b;
        // if (t > INFLL)
        //     return INFLL;
        // if (t < -INFLL)
        //     return -INFLL;
        // return (long long)t;
        return m * x + b;
    }
};

struct Node
{
    Line line;
    unique_ptr<Node> left = nullptr;
    unique_ptr<Node> right = nullptr;
    bool has = false;
    Node() = default;
};

struct LiChao
{
    const vector<ll> *xs_;
    LiChao() = default;
    explicit LiChao(const vector<ll> &xs)
    {
        xs_ = &xs;
    }

    void add_line(Line nw, int l, int r, unique_ptr<Node> &node)
    {
        if (!node)
        {
            node = make_unique<Node>();
        }
        if (!node->has)
        {
            node->line = nw;
            node->has = true;
            return;
        }
        int m = (l + r) >> 1;
        ll xM = (*xs_)[m], xL = (*xs_)[l];
        bool left = node->line.eval(xL) > nw.eval(xL);
        bool mid = node->line.eval(xM) > nw.eval(xM);
        if (mid)
        {
            swap(node->line, nw);
        }
        if (l == r)
            return;
        if (left != mid)
        {
            add_line(nw, l, m, node->left);
        }
        else
        {
            add_line(nw, m + 1, r, node->right);
        }
    }

    ll query(const unique_ptr<Node> &node, int l, int r, int idx) const noexcept
    {
        if (!node)
            return INFLL;
        const ll x = (*xs_)[idx];
        ll res = node->has ? node->line.eval(x) : INFLL;
        if (l == r)
            return res;
        int mid = (l + r) >> 1;
        if (idx <= mid)
        {
            return min(res, query(node->left, l, mid, idx));
        }
        else
        {
            return min(res, query(node->right, mid + 1, r, idx));
        }
    }

    void collect_lines_from_node(const unique_ptr<Node> &node, vector<pair<ll, ll>> &out)
    {
        if (!node)
            return;
        if (node->has)
            out.emplace_back(node->line.m, node->line.b);
        collect_lines_from_node(node->left, out);
        collect_lines_from_node(node->right, out);
    }

    void merge(const unique_ptr<Node> &src, unique_ptr<Node> &dst, int l, int r)
    {
        if (!src)
            return;
        vector<pair<ll, ll>> line;
        collect_lines_from_node(src, line);
        sort(line.begin(), line.end(), [](const pair<ll, ll> a, const pair<ll, ll> b)
             {
            if(a.first != b.first) return a.first < b.first;
            return a.second < b.second; });
        for (auto &pr : line)
        {
            add_line(Line(pr.first, pr.second), l, r, dst);
        }
        // if (src->has)
        //     add_line(src->line, l, r, dst);
        // if (l == r)
        //     return;
        // int mid = (l + r) >> 1;
        // if (src->left)
        //     merge(src->left, dst, l, mid);
        // if (src->right)
        //     merge(src->right, dst, mid + 1, r);
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<ll> a(n), b(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> b[i];
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < (n - 1); i++)
    {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> order;
    order.reserve(n); // reserve not size assigning in the beginning
    vector<int> parent(n, -1);

    function<void(int, int)> dfs = [&](int u, int p)
    {
        parent[u] = p;
        for (int v : adj[u])
        {
            if (v == p)
                continue;
            dfs(v, u);
        }
        order.push_back(u);
    };
    dfs(0, -1);

    // reverse(order.begin(), order.end());

    vector<int> heavy(n, -1);
    vector<int> sz(n, 0);
    for (auto u : order)
    {
        sz[u] = 1;
        int best = -1; // best = -1;
        for (auto v : adj[u])
        {
            if (v == parent[u])
                continue;
            sz[u] += sz[v];
            if (best == -1 || sz[v] > sz[best])
            {
                best = v;
            }
        }
        heavy[u] = best;
    }

    vector<ll> xs = a;
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int X = xs.size();
    LiChao Tree(xs);

    auto ind = [&](ll val)
    {
        return (int)(lower_bound(xs.begin(), xs.end(), val) - xs.begin());
    };

    vector<unique_ptr<Node>> root(n);
    vector<ll> dp(n);

    for (int u : order)
    {
        if (heavy[u] == -1)
        {
            dp[u] = 0;
            // root[u].reset();
            Tree.add_line(Line(b[u], dp[u]), 0, X - 1, root[u]);
            continue;
        }

        root[u] = std::move(root[heavy[u]]);

        for (int v : adj[u])
        {
            if (v == parent[u] || v == heavy[u])
                continue;
            if (root[v])
            {
                Tree.merge(root[v], root[u], 0, X - 1);
                root[v].reset();
            }
        }

        int id = ind(a[u]);
        ll best = Tree.query(root[u], 0, X - 1, id);
        dp[u] = (best == INFLL ? 0 : best);

        Tree.add_line(Line(b[u], dp[u]), 0, X - 1, root[u]);
    }

    for (int i = 0; i < n; i++)
    {
        cout << dp[i] << " ";
    }
}