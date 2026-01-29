#include <bits/stdc++.h>
using namespace std;

const int BASE = 1e9;
struct BigInt
{
    vector<long long> d;
    BigInt(long long v = 0)
    {
        *this = v;
    }

    BigInt &operator=(long long v)
    {
        d.clear();
        while (v > 0)
        {
            d.push_back(v % BASE);
            v /= BASE;
        }
        return *this;
    }

    BigInt &operator+=(const BigInt &a)
    {
        int carry = 0;
        int n = max(a.d.size(), d.size());
        if ((int)d.size() < n)
        {
            d.resize(n, 0);
        }
        for (int i = 0; i < n; i++)
        {
            d[i] = d[i] + (i < (int)a.d.size() ? a.d[i] : 0) + carry;
            carry = d[i] / BASE;
            d[i] %= BASE;
        }
        if (carry)
            d.push_back(carry);
        return *this;
    }

    friend BigInt operator+(BigInt &a, const BigInt &b)
    {
        a += b;
        return a;
    }

    friend BigInt operator*(const BigInt &a, const BigInt &b)
    {
        if (a.d.empty() || b.d.empty())
            return BigInt(0);
        BigInt res;
        res.d.assign(a.d.size() + b.d.size(), 0);
        for (int i = 0; i < (int)a.d.size(); i++)
        {
            long long carry = 0;
            for (int j = 0; j < (int)b.d.size() || carry; j++)
            {
                res.d[i + j] += a.d[i] * (j < (int)b.d.size() ? b.d[j] : 0) + carry; // still check j because carry can be the last
                carry = res.d[i + j] / BASE;
                res.d[i + j] = res.d[i + j] % BASE;
            }
        }
        while (!res.d.empty() && res.d.back() == 0)
            res.d.pop_back();
        return res;
    }

    // int calcCnt()
    // {
    //     int cnt = 0;
    //     vector<long long> tmp = d;
    //     int n = tmp.size();
    //     for (int i = 0; i < n; i++)
    //     {
    //         if (i < (n - 1))
    //         {
    //             cnt += 9;
    //             continue;
    //         }
    //         while (tmp[i] > 0)
    //         {
    //             tmp[i] /= 10;
    //             cnt++;
    //         }
    //     }
    //     return cnt;
    // }

    friend ostream &operator<<(ostream &os, const BigInt &a)
    {
        if (a.d.empty())
        {
            os << "0\n";
            return os;
        }
        os << a.d.back();
        for (int i = (int)a.d.size() - 2; i >= 0; i--)
        {
            os << setw(9) << setfill('0') << a.d[i];
        }
        return os;
    }
};

const int S = 16;

struct Matrix
{
    BigInt a[S][S];

    static Matrix identity()
    {
        Matrix m;
        for (int i = 0; i < S; i++)
        {
            m.a[i][i] = BigInt(1);
        }
        return m;
    }
};

Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix c;
    for (int i = 0; i < S; i++)
    {
        for (int k = 0; k < S; k++)
        {
            if (!a.a[i][k].d.empty())
                for (int j = 0; j < S; j++)
                    if (!b.a[k][j].d.empty())
                        c.a[i][j] += a.a[i][k] * b.a[k][j];
        }
    }
    return c;
}

Matrix mat_pow(Matrix c, long long exp)
{
    Matrix res = Matrix::identity();
    while (exp)
    {
        if (exp & 1)
            res = c * res;
        c = c * c;
        exp >>= 1;
    }
    return res;
}

void calc(int x, int mask, int next_mask, Matrix &T)
{
    if (x == 4)
    {
        T.a[next_mask][mask] += BigInt(1);
        return;
    }

    if (mask & (1 << x))
    {
        calc(x + 1, mask, next_mask, T);
    }
    else
    {
        calc(x + 1, mask, next_mask | (1 << x), T);
        if (x + 1 < 4 && !(mask & (1 << (x + 1))))
        {
            calc(x + 2, mask, next_mask, T);
        }
    }
}
int main()
{
    int n, m;
    cin >> n;

    for (int i = 1; i <= n; i++)
    {
        Matrix T;
        cin >> m;

        for (int mask = 0; mask < S; ++mask)
            calc(0, mask, 0, T);
        Matrix R = mat_pow(T, m);
        cout << i << " ";
        cout << R.a[0][0] << "\n";
    }
}

// #include <boost/multiprecision/cpp_int.hpp>
// #include <iostream>

// using boost::multiprecision::cpp_int;

// int main()
// {
//     cpp_int fact = 1;
//     for (int i = 1; i <= 100; ++i)
//         fact *= i;
//     std::cout << "100! = " << fact << '\n';
//     return 0;
// }
