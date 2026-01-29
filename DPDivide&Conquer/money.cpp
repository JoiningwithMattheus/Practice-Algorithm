#include <algorithm>
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    cin >> m >> n;
    vector<pair<long long, ll>> prod(m), cons(n);
    for (int i = 0; i < m; i++)
    {
        cin >> prod[i].first >> prod[i].second;
    }
    sort(prod.begin(), prod.end(),
         [](const pair<ll, ll> &a, const pair<ll, ll> &b)
         {
             if (a.second != b.second)
                 return a.second < b.second;
             return a.first < b.first;
         });
    for (int i = 0; i < n; i++)
    {
        cin >> cons[i].first >> cons[i].second;
    }
    sort(cons.begin(), cons.end(),
         [](const pair<ll, ll> &a, const pair<ll, ll> &b)
         {
        if (a.second != b.second)
            return a.second < b.second;
        return a.first > b.first; });
    // sort both based on the day to assure the monotonicity
    vector<pair<ll, ll>> P, C;
    for (auto &pr : prod)
    {
        if (P.empty() || (pr.first < P.back().first)) // if not while
            P.push_back(pr);
    }
    for (auto &co : cons)
    {
        while (!C.empty() && (C.back().first <= co.first)) // && not ||
        {
            C.pop_back();
        }
        C.push_back(co);
    }

    // for (auto p : P)
    // {
    //     cout << p.first << " " << p.second << "\n";
    // }
    // for (auto c : C)
    // {
    //     cout << c.first << " " << c.second << "\n";
    // }

    auto mutual_filter = [&]()
    {
        bool changed = true;
        while (changed)
        {
            changed = false;
            vector<pair<ll, ll>> newP;
            for (auto &pr : P)
            {
                auto it = upper_bound(C.begin(), C.end(), pr.second,
                                      [](const ll val, const pair<ll, ll> &c) // call for upperbound, need to comp(val, ele)
                                      { return val < c.second; });
                if (it != C.end() && it->first > pr.first)
                    newP.push_back(pr);
            }
            if (P.size() != newP.size())
            {
                changed = true;
                swap(P, newP);
            }
            vector<pair<ll, ll>> newC;
            for (auto &co : C)
            {
                auto it = lower_bound(P.begin(), P.end(), co.second, [](const pair<ll, ll> &p, const ll val)
                                      { return p.second < val; });
                // if it == begin, skip!!!
                if (it != P.begin())
                {
                    auto prev = it - 1;
                    if (prev->first < co.first)
                        newC.push_back(co);
                }
            }
            if (C.size() != newC.size())
            {
                changed = true;
                swap(C, newC);
            }
        }
    };

    mutual_filter();
    // if the later prod have both higher days and prices, skip them
    // if the later later cons have higher days and higher prices, pop back the previous ones

    auto prof = [&](ll i, ll j) -> ll
    {
        if (P[i].first >= C[j].first)
            return 0;
        if (P[i].second >= C[j].second)
            return 0;
        return (P[i].first - C[j].first) * (P[i].second - C[j].second);
    };

    // for (auto p : P)
    // {
    //     cout << p.first << " " << p.second << "\n";
    // }
    // for (auto c : C)
    // {
    //     cout << c.first << " " << c.second << "\n";
    // }
    ll bestAns = 0;
    // vector<ll> dp_before, dp_cur;
    function<void(ll, ll, ll, ll)> dc = [&](ll l, ll r, ll optl, ll optr)
    {
        if (l > r)
            return;
        ll mid = (l + r) >> 1;
        ll bestInd = optl;
        ll bestVal = 0;
        for (ll i = optl; i <= optr; i++) // mid, and optr are in different arrays
        {
            if (bestVal <= prof(mid, i))
            {
                bestVal = prof(mid, i);
                bestInd = i;
                // cout << "bestAns " << bestAns << " of " << mid << " and " << i << "\n";
            }
        }
        bestAns = max(bestVal, bestAns);
        dc(l, mid - 1, optl, bestInd);
        dc(mid + 1, r, bestInd, optr);
    };
    if (P.empty() || C.empty())
    {
        cout << 0 << "\n";
        return 0; // return non-zero is error for RTE
    }
    // cout << "prof " << " 3 1 " << prof(3, 1);
    dc(0, P.size() - 1, 0, C.size() - 1);
    cout << bestAns;
}

// #include <bits/stdc++.h>
// using namespace std;
// using ll = long long;
// using pll = pair<ll, ll>; // {price, day}

// // canonical profit: consumer q,e vs producer p,d => (q-p)*(e-d) if q>p and e>d
// static inline ll profit_pair(const pll &prod, const pll &cons)
// {
//     ll p = prod.first, d = prod.second;
//     ll q = cons.first, e = cons.second;
//     if (q <= p || e <= d)
//         return 0;
//     return (q - p) * (e - d);
// }
// // prune producers: input pairs (price, day)
// // sort by day asc, tie price asc; keep only those with price < last.price
// vector<pll> prune_producers(vector<pll> prod)
// {
//     sort(prod.begin(), prod.end(), [](const pll &a, const pll &b)
//          {
//              if (a.second != b.second)
//                  return a.second < b.second; // day asc
//              return a.first < b.first;       // price asc
//          });
//     vector<pll> P;
//     P.reserve(prod.size());
//     for (auto &pr : prod)
//     {
//         if (P.empty() || pr.first < P.back().first)
//             P.push_back(pr);
//     }
//     return P;
// }

// // prune consumers: sort by end day asc, tie price desc; while last.price <= current.price pop
// vector<pll> prune_consumers(vector<pll> cons)
// {
//     sort(cons.begin(), cons.end(), [](const pll &a, const pll &b)
//          {
//              if (a.second != b.second)
//                  return a.second < b.second; // day asc
//              return a.first > b.first;       // price desc
//          });
//     vector<pll> C;
//     C.reserve(cons.size());
//     for (auto &co : cons)
//     {
//         while (!C.empty() && co.first >= C.back().first)
//             C.pop_back();
//         C.push_back(co);
//     }
//     return C;
// }

// // Divide-and-conquer monotone-opt implementation
// ll solve_dnc(const vector<pll> &P, const vector<pll> &C)
// {
//     if (P.empty() || C.empty())
//         return 0;
//     int n = (int)P.size();
//     int m = (int)C.size();
//     ll best = 0;
//     // profit function using arrays
//     auto profit = [&](int i, int j) -> ll
//     {
//         return profit_pair(P[i], C[j]);
//     };
//     function<void(int, int, int, int)> dc = [&](int l, int r, int optL, int optR)
//     {
//         if (l > r)
//             return;
//         int mid = (l + r) >> 1;
//         int bestJ = optL;
//         ll bestVal = -1;
//         // scan interval [optL..optR], choose rightmost j in tie -> update when val>bestVal or (val==bestVal && j>bestJ)
//         for (int j = optL; j <= optR; ++j)
//         {
//             ll v = profit(mid, j);
//             if (v > bestVal || (v == bestVal && j > bestJ))
//             {
//                 bestVal = v;
//                 bestJ = j;
//             }
//         }
//         if (bestVal > best)
//             best = bestVal;
//         if (l <= mid - 1)
//             dc(l, mid - 1, optL, bestJ);
//         if (mid + 1 <= r)
//             dc(mid + 1, r, bestJ, optR);
//     };
//     dc(0, n - 1, 0, m - 1);
//     return best;
// }

// // brute force solver for verification
// ll solve_bruteforce(const vector<pll> &prod_orig, const vector<pll> &cons_orig)
// {
//     ll best = 0;
//     int n = (int)prod_orig.size();
//     int m = (int)cons_orig.size();
//     for (int i = 0; i < n; ++i)
//         for (int j = 0; j < m; ++j)
//         {
//             ll v = profit_pair(prod_orig[i], cons_orig[j]);
//             if (v > best)
//                 best = v;
//         }
//     return best;
// }

// // helper to print vector<pll>
// string vec_to_str(const vector<pll> &v)
// {
//     string s;
//     for (auto &p : v)
//     {
//         s += "(" + to_string(p.first) + "," + to_string(p.second) + ") ";
//     }
//     return s;
// }

// int main(int argc, char **argv)
// {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     // If no args -> run randomized stress tests. If input is provided, solve single instance.
//     // if (cin.peek() != EOF)
//     // {
//     //     // read single instance from stdin and output D&C answer (production mode)
//     //     int m, n;
//     //     if (!(cin >> m >> n))
//     //         return 0;
//     //     vector<pll> prod(m), cons(n);
//     //     for (int i = 0; i < m; ++i)
//     //         cin >> prod[i].first >> prod[i].second;
//     //     for (int j = 0; j < n; ++j)
//     //         cin >> cons[j].first >> cons[j].second;
//     //     auto P = prune_producers(prod);
//     //     auto C = prune_consumers(cons);
//     //     cout << solve_dnc(P, C) << '\n';
//     //     return 0;
//     // }

//     // Otherwise (interactive invocation without input redirection) run stress tests:
//     const int NUM_TESTS = 2000;
//     std::mt19937_64 rng((uint64_t)chrono::high_resolution_clock::now().time_since_epoch().count());
//     for (int test = 1; test <= NUM_TESTS; ++test)
//     {
//         // random sizes small enough for brute force
//         int m = std::uniform_int_distribution<int>(1, 12)(rng);
//         int n = std::uniform_int_distribution<int>(1, 12)(rng);

//         // generate random prices and days in range [0..20]
//         vector<pll> prod(m), cons(n);
//         for (int i = 0; i < m; ++i)
//         {
//             ll p = std::uniform_int_distribution<int>(1, 20)(rng);
//             ll d = std::uniform_int_distribution<int>(1, 20)(rng);
//             prod[i] = {p, d};
//         }
//         for (int j = 0; j < n; ++j)
//         {
//             ll q = std::uniform_int_distribution<int>(1, 20)(rng);
//             ll e = std::uniform_int_distribution<int>(1, 20)(rng);
//             cons[j] = {q, e};
//         }

//         // compute brute-force result on original sets
//         ll brute = solve_bruteforce(prod, cons);

//         // prune and run D&C
//         auto P = prune_producers(prod);
//         auto C = prune_consumers(cons);
//         ll dnc = solve_dnc(P, C);

//         if (brute != dnc)
//         {
//             cerr << "Mismatch on test #" << test << "\n";
//             cerr << "Original producers (price,day): " << vec_to_str(prod) << "\n";
//             cerr << "Original consumers (price,day): " << vec_to_str(cons) << "\n";
//             cerr << "Pruned P: " << vec_to_str(P) << "\n";
//             cerr << "Pruned C: " << vec_to_str(C) << "\n";
//             cerr << "Brute answer: " << brute << "\n";
//             cerr << "D&C answer:   " << dnc << "\n";
//             // print the specific best pair from brute force for debugging
//             ll best = -1;
//             int bi = -1, bj = -1;
//             for (int i = 0; i < (int)prod.size(); ++i)
//                 for (int j = 0; j < (int)cons.size(); ++j)
//                 {
//                     ll v = profit_pair(prod[i], cons[j]);
//                     if (v > best)
//                     {
//                         best = v;
//                         bi = i;
//                         bj = j;
//                     }
//                 }
//             if (best >= 0)
//                 cerr << "Brute best pair: prod[" << bi << "]=" << prod[bi].first << "," << prod[bi].second
//                      << "  cons[" << bj << "]=" << cons[bj].first << "," << cons[bj].second << "\n";
//             return 0;
//         }

//         if (test % 200 == 0)
//             cerr << "Passed " << test << " tests\n";
//     }
//     cerr << "All " << NUM_TESTS << " random tests passed.\n";
//     return 0;
// }
