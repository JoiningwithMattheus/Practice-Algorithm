// #include <bits/stdc++.h>
// using namespace std;

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     int T; cin >> T;
//     while (T--) {
//         int n, m;
//         cin >> n >> m;

//         vector<pair<int,int>> mathies(n), engineers(m);
//         int sumW_math = 0, sumW_eng = 0;

//         for (int i = 0; i < n; i++) {
//             cin >> mathies[i].first >> mathies[i].second;
//             sumW_math += mathies[i].first;
//         }
//         for (int i = 0; i < m; i++) {
//             cin >> engineers[i].first >> engineers[i].second;
//             sumW_eng += engineers[i].first;
//         }

//         // DP for mathies
//         vector<long long> dp_math(sumW_math + 1, LLONG_MIN/4);
//         dp_math[0] = 0;
//         for (auto [w, v] : mathies) {
//             for (int s = sumW_math - w; s >= 0; s--) {
//                 if (dp_math[s] != LLONG_MIN/4)
//                     dp_math[s + w] = max(dp_math[s + w], dp_math[s] + v);
//             }
//         }

//         // DP for engineers
//         vector<long long> dp_eng(sumW_eng + 1, LLONG_MIN/4);
//         dp_eng[0] = 0;
//         for (auto [w, v] : engineers) {
//             for (int s = sumW_eng - w; s >= 0; s--) {
//                 if (dp_eng[s] != LLONG_MIN/4)
//                     dp_eng[s + w] = max(dp_eng[s + w], dp_eng[s] + v);
//             }
//         }

//         // Find max value where sum of mathies = sum of engineers
//         long long ans = 0;
//         int maxS = min(sumW_math, sumW_eng);
//         for (int s = 0; s <= maxS; s++) {
//             if (dp_math[s] != LLONG_MIN/4 && dp_eng[s] != LLONG_MIN/4) {
//                 ans = max(ans, dp_math[s] + dp_eng[s]);
//             }
//         }

//         cout << ans << "\n";
//     }
// }
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    if (!(cin >> m >> n)) return 0;

    vector<pair<ll,ll>> prod(m), cons(n);
    for (int i = 0; i < m; ++i) cin >> prod[i].first >> prod[i].second;
    for (int i = 0; i < n; ++i) cin >> cons[i].first >> cons[i].second;

    // ---- prune producers (lower-left corners) ----
    // remove dominated: if (x1 <= x2 && y1 <= y2) remove (x2,y2)
    // sort by x asc, if equal x keep minimal y
    sort(prod.begin(), prod.end(), [](auto &a, auto &b){
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second; // keep smallest y for same x
    });
    vector<pair<ll,ll>> P;
    for (auto &pt : prod) {
        if (P.empty()) {
            P.push_back(pt);
        } else {
            // if current y >= last kept y, current is dominated by previous -> skip
            if (pt.second >= P.back().second) continue;
            P.push_back(pt);
        }
    }

    // ---- prune consumers (upper-right corners) ----
    // remove dominated: if (p1 >= p2 && q1 >= q2) remove (p2,q2)
    // We'll scan from large p to small p: sort by p desc, for equal p keep maximal q
    sort(cons.begin(), cons.end(), [](auto &a, auto &b){
        if (a.first != b.first) return a.first > b.first;
        return a.second > b.second; // keep largest q for same p
    });
    vector<pair<ll,ll>> tmp;
    for (auto &pt : cons) {
        if (tmp.empty()) {
            tmp.push_back(pt);
        } else {
            // if top has q >= current.q and top.p >= current.p, then top dominates current -> skip current
            if (tmp.back().second >= pt.second) continue;
            tmp.push_back(pt);
        }
    }
    // reverse to make p increasing and q decreasing
    vector<pair<ll,ll>> C(tmp.rbegin(), tmp.rend());

    if (P.empty() || C.empty()) {
        cout << 0 << '\n';
        return 0;
    }

    // profit function: (C[j].x - P[i].x) * (C[j].y - P[i].y) if valid, otherwise 0
    auto prof = [&](ll i, ll j)->ll {
        if (P[i].first >= C[j].first) return 0;
        if (P[i].second >= C[j].second) return 0;
        // use (C - P) to be explicit
        ll dx = C[j].first - P[i].first;
        ll dy = C[j].second - P[i].second;
        return dx * dy;
    };

    ll bestAns = 0;

    function<void(ll,ll,ll,ll)> dc = [&](ll l, ll r, ll optl, ll optr) {
        if (l > r) return;
        ll mid = (l + r) >> 1;
        ll bestInd = optl;
        ll bestVal = -1; // start below any valid area (areas are >= 0)
        for (ll j = optl; j <= optr; ++j) {
            ll cur = prof(mid, j);
            // choose rightmost j for ties -> use >=
            if (cur >= bestVal) {
                bestVal = cur;
                bestInd = j;
            }
        }
        if (bestVal > bestAns) bestAns = bestVal;
        if (l <= mid - 1) dc(l, mid - 1, optl, bestInd);
        if (mid + 1 <= r) dc(mid + 1, r, bestInd, optr);
    };

    dc(0, (ll)P.size() - 1, 0, (ll)C.size() - 1);
    cout << bestAns << '\n';
    return 0;
}
