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

    friend Bigint operator-(Bigint a, Bigint b) // a is always bigger than b
    {
        int n = a.d.size();
        for (int i = n - 1; i >= 0; i--)
        {
            a.d[i] = a.d[i] - (i < ((int)b.d.size()) ? b.d[i] : 0);
        }
        return a;
    }

    friend Bigint operator*(Bigint a, const long long k)
    {
        int carry = 0;
        for (int i = 0; i < (int)a.d.size(); i++)
        {
            a.d[i] = a.d[i] * k + carry;
            carry = a.d[i] / a.BASE;
            a.d[i] %= a.BASE;
        }
        if (carry)
            a.d.push_back(carry);
        return a;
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
            os << "0";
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
    const int maxn = 30;
    vector<Bigint> T(maxn + 1, Bigint(0));
    T[0] = Bigint(1);
    T[1] = Bigint(0);
    T[2] = Bigint(3);
    T[3] = Bigint(0);
    for (int i = 4; i <= maxn; i++)
    {
        T[i] = (T[i - 2] * 4) - (T[i - 4]);
    }
    while (cin >> n)
    {
        if (n == -1)
            break;
        cout << T[n] << "\n";
    }
}