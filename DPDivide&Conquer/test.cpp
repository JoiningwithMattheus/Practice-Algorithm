#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>; // {price,day}

static inline ll profit_pair(const pll &prod, const pll &cons) {
    ll p = prod.first, d = prod.second;
    ll q = cons.first, e = cons.second;
    if (q <= p || e <= d) return 0;
    return (q - p) * (e - d);
}

// prune producers: sort by price asc, tie day asc; keep only those with strictly smaller day
vector<pll> prune_producers(vector<pll> prod) {
    sort(prod.begin(), prod.end(), [](const pll &a, const pll &b){
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;
    });
    vector<pll> P;
    P.reserve(prod.size());
    for (auto &pr : prod) {
        if (P.empty() || pr.second < P.back().second)
            P.push_back(pr);
    }
    return P;
}

// prune consumers: sort by price desc, tie day desc; keep only those with strictly larger day, then reverse
vector<pll> prune_consumers(vector<pll> cons) {
    sort(cons.begin(), cons.end(), [](const pll &a, const pll &b){
        if (a.first != b.first) return a.first > b.first;
        return a.second > b.second;
    });
    vector<pll> tmp;
    tmp.reserve(cons.size());
    for (auto &co : cons) {
        if (tmp.empty() || co.second > tmp.back().second)
            tmp.push_back(co);
    }
    reverse(tmp.begin(), tmp.end()); // now price asc, day desc
    return tmp;
}

// Iteratively remove producers/consumers that cannot match any element from the other side
void mutual_filter(vector<pll> &P, vector<pll> &C) {
    if (P.empty() || C.empty()) return;
    bool changed = true;
    while (changed) {
        changed = false;
        // Filter P: keep p only if there exists c with c.price > p.price and c.day > p.day
        vector<pll> newP; newP.reserve(P.size());
        for (auto &p : P) {
            // find first consumer with price > p.price
            auto it = upper_bound(C.begin(), C.end(), p.first,
                [](const ll val, const pll &c){ return val < c.first; });
            // upper_bound using lambda: find first c with c.first > p.first
            if (it != C.end() && it->second > p.second) newP.push_back(p);
        }
        if (newP.size() != P.size()) { P.swap(newP); changed = true; }
        // Filter C: keep c only if there exists p with p.price < c.price and p.day < c.day
        vector<pll> newC; newC.reserve(C.size());
        for (auto &c : C) {
            // find first producer with price >= c.price
            auto it = lower_bound(P.begin(), P.end(), c.first,
                [](const pll &p, const ll val){ return p.first < val; });
            if (it != P.begin()) {
                // among producers with price < c.price, the one with smallest day is at it-1 (because days decrease with price)
                auto prev = it - 1;
                if (prev->second < c.second) newC.push_back(c);
            }
        }
        if (newC.size() != C.size()) { C.swap(newC); changed = true; }
    }
}

// D&C monotone optimization with rightmost tie-break
ll solve_dnc(const vector<pll> &P, const vector<pll> &C) {
    if (P.empty() || C.empty()) return 0;
    int n = (int)P.size(), m = (int)C.size();
    ll best = 0;
    auto profit = [&](int i, int j)->ll { return profit_pair(P[i], C[j]); };
    function<void(int,int,int,int)> dc = [&](int l, int r, int optL, int optR) {
        if (l > r) return;
        int mid = (l + r) >> 1;
        int bestJ = optL;
        ll bestVal = -1;
        for (int j = optL; j <= optR; ++j) {
            ll v = profit(mid, j);
            // RIGHTMOST tie-break (update on >=)
            if (v >= bestVal) { bestVal = v; bestJ = j; }
        }
        if (bestVal > best) best = bestVal;
        if (l <= mid - 1) dc(l, mid - 1, optL, bestJ);
        if (mid + 1 <= r) dc(mid + 1, r, bestJ, optR);
    };
    dc(0, n - 1, 0, m - 1);
    return best;
}

// brute force for verification
ll solve_bruteforce(const vector<pll> &prod, const vector<pll> &cons) {
    ll best = 0;
    for (auto &p : prod) for (auto &c : cons) best = max(best, profit_pair(p,c));
    return best;
}

string vec_to_str(const vector<pll> &v) {
    string s;
    for (auto &p : v) s += "(" + to_string(p.first) + "," + to_string(p.second) + ") ";
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // // stress harness
    // std::mt19937_64 rng((uint64_t)chrono::high_resolution_clock::now().time_since_epoch().count());
    // const int NUM_TESTS = 2000;
    // for (int test = 1; test <= NUM_TESTS; ++test) {
    //     int m = std::uniform_int_distribution<int>(1,12)(rng);
    //     int n = std::uniform_int_distribution<int>(1,12)(rng);
    //     vector<pll> prod(m), cons(n);
    //     for (int i = 0; i < m; ++i) {
    //         prod[i].first = std::uniform_int_distribution<int>(1,20)(rng);
    //         prod[i].second = std::uniform_int_distribution<int>(1,20)(rng);
    //     }
    //     for (int j = 0; j < n; ++j) {
    //         cons[j].first = std::uniform_int_distribution<int>(1,20)(rng);
    //         cons[j].second = std::uniform_int_distribution<int>(1,20)(rng);
    //     }

    //     ll brute = solve_bruteforce(prod, cons);

    //     auto P = prune_producers(prod);
    //     auto C = prune_consumers(cons);
    //     mutual_filter(P, C);
    //     ll dnc = solve_dnc(P, C);

    //     if (brute != dnc) {
    //         cerr << "Mismatch on test #" << test << "\n";
    //         cerr << "Original producers (price,day): " << vec_to_str(prod) << "\n";
    //         cerr << "Original consumers (price,day): " << vec_to_str(cons) << "\n";
    //         cerr << "Pruned P: " << vec_to_str(P) << "\n";
    //         cerr << "Pruned C: " << vec_to_str(C) << "\n";
    //         cerr << "Brute answer: " << brute << "\n";
    //         cerr << "D&C answer:   " << dnc << "\n";
    //         return 0;
    //     }
    //     if (test % 200 == 0) cerr << "Passed " << test << " tests\n";
    // }
    // cerr << "All " << NUM_TESTS << " random tests passed.\n";
    // return 0;
}
