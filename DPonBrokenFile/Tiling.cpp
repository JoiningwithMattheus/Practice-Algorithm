#include <bits/stdc++.h>
using namespace std;
struct Bigint
{
    int BASE = 1e9;
    vector<long long> d;
    Bigint(long long v = 0)
    {
        *this = v;
    }

    Bigint &operator=(long long v)
    {
        d.clear();
        while (v > 0)
        {
            d.push_back(v % BASE);
            v /= BASE;
        }
        return *this;
    }

    Bigint &operator+=(const Bigint &other)
    {
        int carry = 0;
        int n = max(other.d.size(), d.size());
        if ((int)d.size() < n)
            d.resize(n, 0);
        for (int i = 0; i < n; i++)
        {
            d[i] = carry + d[i] + (i < ((int)other.d.size()) ? other.d[i] : 0);
            carry = d[i] / BASE;
            d[i] = d[i] % BASE;
        }
        if (carry)
            d.push_back(carry);
        return *this;
    }

    friend Bigint operator+(Bigint a, const Bigint &b)
    {
        a += b;
        return a;
    }

    friend ostream &operator<<(ostream &os, const Bigint &a)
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
int main()
{
    int n;
    const int maxn = 251;
    vector<Bigint> T(maxn, Bigint(0));
    T[0] = Bigint(1);
    T[1] = Bigint(1);
    for (int i = 2; i <= maxn; i++)
    {
        T[i] += T[i - 1] + T[i - 2] + T[i - 2];
    }
    while (cin >> n)
    {
        cout << T[n] << "\n";
    }
}