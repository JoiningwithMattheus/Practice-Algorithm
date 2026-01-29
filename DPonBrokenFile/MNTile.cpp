#include <bits/stdc++.h>
using namespace std;
int n, m;
int S;
using ll = long long;
typedef vector<vector<ll>> vv;
#define v(a, b) vector<vector<ll>> v(a, vector<ll>(int b, 0))
vv mul(const vv &a, const vv &b)
{
    v(S, S);
}
// using ll = long long;

// ll n = 5, m = 17;

// const int S = 32;

// vector<vector<ll>> T(S, vector<ll>(S));

// vector<vector<ll>> Multiplication(const vector<vector<ll>> &a, const vector<vector<ll>> &b)
// {
//     vector<vector<ll>> res(S, vector<ll>(S, 0));
//     for (int i = 0; i < S; i++)
//     {
//         for (int k = 0; k < S; k++)
//         {
//             if (a[i][k])
//                 for (int j = 0; j < S; j++)
//                     if (b[k][j])
//                         res[i][j] += a[i][k] * b[k][j];
//         }
//     }
//     return res;
// }

// // vector<vector<ll>> mat_pow(vector<vector<ll>> a, int exp)
// // {
// //     vector<vector<ll>> res(S, vector<ll>(S, 0));
// //     for (int i = 0; i < S; i++)
// //     {
// //         a[i][i] = 1;
// //     }
// //     while (exp)
// //     {
// //         if (exp & 1)
// //             res = Multiplication(res, a);
// //         a = Multiplication(a, a);
// //         exp >>= 1;
// //     }
// //     return res;
// // }

// void calc(int x, vector<vector<ll>> &M, ll mask = 0, ll next_mask = 0)
// {
//     if (x == n)
//     {
//         M[next_mask][mask] += 1;
//         return;
//     }
//     if (mask & (1LL << x))
//     {
//         calc(x + 1, M, mask, next_mask);
//     }
//     else
//     {
//         calc(x + 1, M, mask, next_mask | (1LL << x));
//         if (x + 1 < n && !(mask & (1LL << (x + 1))))
//             calc(x + 2, M, mask, next_mask);
//     }
// }
int main()
{
    int test;
    cin >> test;
    // for (long long mask = 0; mask < S; mask++)
    // {
    //     calc(0, T, mask, 0);
    // }
    // auto mat = Multiplication(T, T);
    // auto T2 = mat;
    // for (int i = 0; i < m * 2; i += 2)
    // {
    //     if (i % 2 == 0)
    //         cout << mat[0][0] << "\n";
    //     mat = Multiplication(mat, T2);
    // }
    while (test--)
    {
        cin >> n >> m;
        S = 1 << n;
    }
}