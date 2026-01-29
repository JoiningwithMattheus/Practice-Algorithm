#include <bits/stdc++.h>
using namespace std;

double binpow(double a, int n)
{
    double res = 1;
    while (n)
    {
        if (n & 1)
            res = a * res;
        a = a * a;
        n >>= 1;
    }
    return res;
}

void fwht(vector<double> &a)
{
    int n = a.size();
    for (int len = 1; len < n; len <<= 1)
    {
        for (int i = 0; i < n; i += len * 2)
        {
            for (int j = 0; j < len; j++)
            {
                double u = a[i + j];
                double v = a[i + j + len];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, X;
    cin >> N >> X;
    int S = 1 << (int)ceil(log2(X + 1));
    vector<double> P(S, 0);
    for (int i = 0; i <= X; i++)
    {
        cin >> P[i];
    }
    fwht(P);
    auto B = P;
    for (int i = 0; i < S; i++)
    {
        B[i] = binpow(abs(P[i]), N);
        if (P[i] < 0 && N % 2)
        {
            B[i] *= -1;
        }
    }
    fwht(B);
    cout << 1 - B[0] / S;
}