#include <bits/stdc++.h>
using namespace std;

int gcd(int a, int b, int &x, int &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int g = gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - a / b * y1;
    return g;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b, c, x0, y0;
    cin >> a >> b >> c;
    int g = gcd(a, b, x0, y0);
    if (c % g)
    {
        cout << "No";
        return 0;
    }
    x0 *= c / g;
    y0 *= c / g;
    long long t1 = ceil(-(double)x0 / (b / g));
    //cout << t1 << "\n";
    x0 += t1 * b / g;
    y0 -= t1 * a / g;
    //cout << x0 << " " << y0 << "\n";
    if (y0 < 0)
    {
        long long t2 = ceil((double)(-y0) / (a / g));
        x0 -= t2 * b / g;
        y0 += t2 * a / g;
    //    cout << x0 << " " << y0;
    }
    if (x0 >= 0 && y0 >= 0)
    {
        cout << "Yes";
    }
    else
        cout << "No";
    // //Brute-force
    // int rem;
    // for(int x = 0; x*a <= c; x++){
    //     rem = c - x*a;
    //     if(rem % b == 0){
    //         cout << "Yes";
    //         return 0;
    //     }
    // }
    // cout << "No";
}