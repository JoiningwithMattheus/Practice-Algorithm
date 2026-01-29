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
    y = x1 - y1 * (a / b); // pay attention to the brackets
    //cout << x << " " << y << "\n";
    return g;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long x, y, a, b;
    cin >> a >> b;
    if(a == 0){
        if(2 % b){
            cout << -1;
        }else{
            cout << 2/b << " " << 0;
        }
        return 0;
    }else if(b == 0){
        if(2 % a){
            cout << -1;
        }else{
            cout << 0 << " " << 2/a;
        }
        return 0;
    }
    long long g = gcd(a, b, x, y);
    //cout << x << y << "\n";
    if (2 % g)
    {
        cout << -1;
        return 0;
    }
    x = x * (2 / g);
    y = -y * (2 / g);
    cout << y << " " << x;
}
