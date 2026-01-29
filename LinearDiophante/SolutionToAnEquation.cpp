#include <bits/stdc++.h>
using namespace std;

long long gcd(long long a, long long b, long long &x, long long &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long g = gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - a / b * y1;
    return g;
}

void shift_solution(long long &x, long long &y, long long a, long long b, int cnt)
{
    x += b * cnt;
    y -= a * cnt;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        long long a, b, c, x1, x2, y1, y2;
        cin >> a >> b >> c >> x1 >> x2 >> y1 >> y2;
        long long x, y;
        long long g = gcd(a, b, x, y);
        c = -c;
        if (c % g)
        {
            cout << 0;
            continue;
        }
        a /= g;
        b /= g;
        x *= c / g;
        y *= c / g;
        if (a < 0)
            x = -x;
        if (b < 0)
            y = -y;

        int signA = a > 0 ? 1 : -1;
        int signB = b > 0 ? 1 : -1; // the sign must be +- 1

        shift_solution(x, y, a, b, (x1 - x) / b);
        // x = x0 + k*b/g;
        // take minx = x -> (minx - x)/b
        if (x < x1)
        {
            shift_solution(x, y, a, b, signB);
        }
        if (x > x2)
        {
            cout << 0 << "\n";
            continue;
        }
        long long lx1 = x;

        shift_solution(x, y, a, b, (x2 - x) / b);
        if (x > x2)
            shift_solution(x, y, a, b, -signB);
        long long rx1 = x;

        shift_solution(x, y, a, b, -(y1 - y) / a);
        // because y = y0 - k*a/g
        if (y < y1)
        {
            shift_solution(x, y, a, b, -signA); // this is also part of the formulae above
        }
        if (y > y2)
        {
            cout << 0 << "\n";
            continue;
        }
        long long lx2 = x;

        shift_solution(x, y, a, b, -(y2 - y) / a);
        if (y > y2)
        {
            shift_solution(x, y, a, b, signA);
        }
        long long rx2 = x;

        if (lx2 > rx2)
            swap(lx2, rx2);
        if (min(rx2, rx1) < max(lx2, lx1))
        {
            cout << 0 << "\n";
            continue;
        }
        cout << (min(rx2, rx1) - max(lx2, lx1)) / abs(b) + 1 << "\n";
    }
}