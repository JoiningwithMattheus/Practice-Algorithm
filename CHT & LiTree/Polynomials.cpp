#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
const ll INFLL = 9e18;
const int maxn = 1e5 + 10;
struct Polynomial
{
    vector<ll> a;
    Polynomial()
    {
        a.resize(4, 0);
    }
    Polynomial(vector<ll> &_a) : a(_a)
    {
    }

    ll eval(ll x) const
    {
        ll res = 0;
        for (int i = 0; i < 4; i++)
        {
            res = res * x + a[i];
        }
        return res;
    }
    int degree() const
    {
        if (a[0])
            return 3;
        if (a[1])
            return 2;
        if (a[2])
            return 1;
        return 0;
    }
};

struct Node
{
    Polynomial po;
    unique_ptr<Node> left = nullptr, right = nullptr;
    bool has = false;
    Node() = default;
    // Node(Polynomial _po) : po(_po) {}
};

struct LiChao
{
    int L, R;
    LiChao(int l, int r) : L(l), R(r)
    {
    }

    void find_derivatives(const array<ld, 4> &hc, ld &rd1, ld &rd2, int &cnt)
    {
        ld A = 3 * hc[0];
        ld B = 2 * hc[1];
        ld C = hc[2];
        cnt = 0;
        if (A == 0)
        {
            if (B == 0)
            {
                return;
            }
            rd1 = -C / B;
            cnt = 1;
            return;
        }
        ld delta = B * B - 4 * A * C;
        if (delta < 0)
            return;
        ld s = sqrtl(delta);
        rd1 = (-B - s) / (2 * A);
        rd2 = (-B + s) / (2 * A);
        if (rd1 > rd2)
            swap(rd1, rd2);
        cnt = 2;
    }

    void comptute_ranges(const Polynomial &p, const Polynomial &f,
                         int l, int r, vector<pair<int, int>> &out)
    {
        array<ld, 4> hc;
        bool all0 = true;
        for (int i = 0; i < 4; i++)
        {
            hc[i] = p.a[i] - f.a[i];
            if (hc[i])
                all0 = false;
        }
        if (all0)
            return;

        out.clear();
        ld rd1, rd2;
        int cnt = 0;
        find_derivatives(hc, rd1, rd2, cnt);

        array<ld, 4> cuts_ld;
        int cuts_n = 0;
        cuts_ld[cuts_n++] = l;
        if (cnt >= 1 && rd1 > l && rd1 < r)
            cuts_ld[cuts_n++] = rd1;
        if (cnt >= 2 && rd2 > l && rd2 < r && rd2 != rd1)
            cuts_ld[cuts_n++] = rd2;
        cuts_ld[cuts_n++] = r;

        for (int i = 0; i + 1 < cuts_n; i++)
        {
            int L = ceil(cuts_ld[i]);
            int R = cuts_ld[i + 1];

            if (L < l)
                L = l;
            if (R > r)
                R = r;
            if (L > R)
                continue;

            ll vl = p.eval(L) - f.eval(L);
            ll vr = p.eval(R) - f.eval(R);

            if (vl < 0 && vr < 0)
            {
                out.emplace_back(L, R);
                continue;
            }

            if (vl >= 0 && vr >= 0)
                continue;

            if (vl >= 0)
            {
                int lo = L, hi = R;
                while (lo < hi)
                {
                    int mid = (lo + hi) >> 1;
                    ll vm = p.eval(mid) - f.eval(mid);
                    if (vm < 0)
                        hi = mid;
                    else
                        lo = mid + 1;
                }
                out.emplace_back(lo, R);
            }
            else
            {
                int lo = L, hi = R;
                while (lo < hi)
                {
                    int mid = (lo + hi + 1) >> 1;
                    ll vm = p.eval(mid) - f.eval(mid);
                    if (vm < 0)
                        lo = mid;
                    else
                        hi = mid - 1;
                }
                out.emplace_back(L, lo);
            }
        }

        if (out.empty())
            return;
        sort(out.begin(), out.end());
        int idx = 0;
        for (int j = 1; j < (int)out.size(); j++)
        {
            if (out[j].first <= (out[idx].second + 1))
                out[idx].second = max(out[idx].second, out[j].second);
            else
                out[++idx] = out[j];
        }
        out.resize(idx + 1);
    }

    void add_line(Polynomial p, int l, int r, unique_ptr<Node> &node)
    {
        if (!node)
        {
            node = make_unique<Node>();
        }

        if (!node->has)
        {
            node->po = p;
            node->has = true;
            return;
        }

        int m = (l + r) >> 1;
        bool lef = node->po.eval(l) > p.eval(l);
        bool mid = node->po.eval(m) > p.eval(m);

        if (mid)
        {
            swap(node->po, p);
        }

        if (l == r)
            return;

        if (p.degree() <= 1 && node->po.degree() <= 1)
        {
            if (lef != mid)
            {
                add_line(p, l, m, node->left);
            }
            else
            {
                add_line(p, m + 1, r, node->right);
            }
            return;
        }

        static vector<pair<int, int>> better;
        comptute_ranges(p, node->po, l, r, better);
        if (better.empty())
            return;
        for (auto &pr : better)
        {
            int L = pr.first, R = pr.second;
            if (R <= m)
            {
                add_line(p, l, m, node->left);
            }
            else if (L > m)
            {
                add_line(p, m + 1, r, node->right);
            }
            else
            {
                add_line(p, l, m, node->left);
                add_line(p, m + 1, r, node->right);
            }
        }
    }

    ll query(const unique_ptr<Node> &node, int l, int r, ll x)
    {
        if (!node)
        {
            return INFLL;
        }
        ll res = node->has ? node->po.eval(x) : INFLL;

        if (l == r)
            return res;

        int mid = (l + r) >> 1;
        if (x <= mid)
        {
            return min(res, query(node->left, l, mid, x));
        }
        else
        {
            return min(res, query(node->right, mid + 1, r, x));
        }
    }
};

int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        LiChao Tree(0, maxn);
        unique_ptr<Node> root = nullptr;
        cin >> n;
        vector<vector<ll>> a(n, vector<ll>(4));
        for (int i = 0; i < n; i++)
        {
            for (int j = 3; j >= 0; j--)
                cin >> a[i][j];
            Tree.add_line(a[i], 0, maxn, root);
        }
        int q;
        cin >> q;
        while (q--)
        {
            int x;
            cin >> x;
            cout << Tree.query(root, 0, maxn, x) << "\n";
        }
    }
}

// // LiChao_cubic.cpp
// #include <bits/stdc++.h>
// using namespace std;
// using ll = long long;
// const ll INFLL = LLONG_MAX / 4;
// const int MAXT = 100000; // domain for t (adjust if problem says otherwise)

// // ---------- Polynomial ----------
// struct Poly {
//     // c[0]=a3, c[1]=a2, c[2]=a1, c[3]=a0  (highest -> lowest)
//     array<ll,4> c;
//     Poly() { c = {0,0,0,0}; }
//     Poly(ll a3, ll a2, ll a1, ll a0) { c = {a3,a2,a1,a0}; }
//     // safe evaluation
//     ll eval(ll x) const {
//         __int128 v = 0;
//         for (int i = 0; i < 4; ++i) {
//             v = v * x + (__int128)c[i];
//         }
//         if (v > (__int128)LLONG_MAX/2) return LLONG_MAX/2;
//         if (v < (__int128)LLONG_MIN/2) return LLONG_MIN/2;
//         return (ll)v;
//     }
// };

// // ---------- LiChao Node Pool ----------
// struct LCNode {
//     Poly f;
//     bool has;
//     int lch, rch;
//     LCNode(): f(), has(false), lch(-1), rch(-1) {}
// };

// struct LiChao {
//     int L, R;
//     vector<LCNode> pool;
//     int root; // index in pool, -1 if empty

//     LiChao(int l=0, int r=MAXT): L(l), R(r), pool(), root(-1) {
//         pool.reserve(1<<18); // preallocate some space
//     }

//     int new_node() {
//         pool.emplace_back();
//         return (int)pool.size() - 1;
//     }

//     void insert_poly(const Poly &p) { insert(root, L, R, p); }

//     ll query_point(int x) const { return query(root, L, R, x); }

// private:
//     void insert(int &node, int l, int r, Poly p) {
//         if (node == -1) {
//             node = new_node();
//             pool[node].f = p;
//             pool[node].has = true;
//             return;
//         }
//         LCNode &nd = pool[node];
//         if (!nd.has) {
//             nd.f = p;
//             nd.has = true;
//             return;
//         }

//         int m = (l + r) >> 1;

//         // Keep whichever is better at m in nd.f. We are minimizing.
//         ll curM = nd.f.eval(m);
//         ll newM = p.eval(m);
//         if (newM < curM) {
//             swap(nd.f, p);
//         }

//         if (l == r) return;

//         // Decide where the loser might be better.
//         ll curL = nd.f.eval(l);
//         ll newL = p.eval(l);
//         ll curR = nd.f.eval(r);
//         ll newR = p.eval(r);

//         // if new polynomial better on left endpoint, recurse left; else if better on right, recurse right.
//         if (newL < curL) {
//             if (nd.lch == -1) nd.lch = new_node(), pool[nd.lch].has = false;
//             insert(nd.lch, l, m, p);
//         } else if (newR < curR) {
//             if (nd.rch == -1) nd.rch = new_node(), pool[nd.rch].has = false;
//             insert(nd.rch, m+1, r, p);
//         }
//         // else nowhere better on [l,r]
//     }

//     ll query(int node, int l, int r, int x) const {
//         if (node == -1) return INFLL;
//         const LCNode &nd = pool[node];
//         ll res = nd.has ? nd.f.eval(x) : INFLL;
//         if (l == r) return res;
//         int m = (l + r) >> 1;
//         if (x <= m) {
//             if (nd.lch == -1) return res;
//             return min(res, query(nd.lch, l, m, x));
//         } else {
//             if (nd.rch == -1) return res;
//             return min(res, query(nd.rch, m+1, r, x));
//         }
//     }
// };

// #ifndef DEBUG
// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     int T;
//     if (!(cin >> T)) return 0;
//     while (T--) {
//         int n;
//         cin >> n;
//         LiChao lc(0, MAXT);
//         for (int i = 0; i < n; ++i) {
//             // input order assumed: a0 a1 a2 a3  (constant -> cubic)
//             ll a0,a1,a2,a3;
//             cin >> a0 >> a1 >> a2 >> a3;
//             Poly p(a3,a2,a1,a0);
//             lc.insert_poly(p);
//         }
//         int q; cin >> q;
//         while (q--) {
//             int t; cin >> t;
//             if (t < 0) t = 0;
//             if (t > MAXT) t = MAXT;
//             cout << lc.query_point(t) << '\n';
//         }
//     }
//     return 0;
// }
// #endif

// // Debug harness (compile with -DDEBUG to enable)
// #ifdef DEBUG
// #include <random>
// int main() {
//     std::mt19937_64 rnd(1234567);
//     for (int attempt = 0; attempt < 20000; ++attempt) {
//         int n = (int)(rnd()%8) + 1;
//         int domain = (int)(rnd()%60) + 1; // domain [0..domain]
//         LiChao lc(0, domain);
//         vector<Poly> polys;
//         // coefficients range small to provoke crossings
//         for (int i = 0; i < n; ++i) {
//             ll a3 = (ll)(rnd()%11) - 5;
//             ll a2 = (ll)(rnd()%21) - 10;
//             ll a1 = (ll)(rnd()%21) - 10;
//             ll a0 = (ll)(rnd()%51) - 25;
//             Poly p(a3,a2,a1,a0);
//             polys.push_back(p);
//             lc.insert_poly(p);
//         }
//         for (int x = 0; x <= domain; ++x) {
//             // brute force
//             ll best = LLONG_MAX;
//             for (auto &p : polys) best = min(best, p.eval(x));
//             ll got = lc.query_point(x);
//             if (best != got) {
//                 cerr << "FOUND MISMATCH\n";
//                 cerr << "n="<<n<<" domain="<<domain<<"\n";
//                 for (int i = 0; i < n; ++i) {
//                     auto &c = polys[i].c;
//                     cerr << "poly " << i << ": a3="<<c[0]<<" a2="<<c[1]<<" a1="<<c[2]<<" a0="<<c[3]<<"\n";
//                 }
//                 cerr << "x="<<x<<" expected="<<best<<" got="<<got<<"\n";
//                 return 0;
//             }
//         }
//     }
//     cerr << "All tests passed\n";
//     return 0;
// }
// #endif
