#include <bits/stdc++.h>
using namespace std;
const int M = 1e9 + 7;
long long powmod(long long a, long long b){
    long long r = 1 % M;
    while(b){
        if(b & 1) r = r * a % M;
        a = a * a % M;
        b >>= 1;
    }
    return r;
}

int main(){
    int n, k;
    cin >> n >> k;
    vector<long long> y(k+2);
    y[0] = 0;
    for(int i=1; i<=(k+1); i++){
        y[i] = (powmod(i, k) + y[i-1]) % M;
    }
    if(n <= k){
        cout << y[n];
        return 0;
    }
    vector<long long> inv(k+2), fac(k+2), invfac(k+2);
    inv[1] = 1;
    for(int i=2; i<=(k+1); i++){
        inv[i] = M - (M/i) * inv[M%i] % M;
    }
    fac[0] = 1;
    for(int i=1; i<=(k+1); i++){
        fac[i] = fac[i-1] * i % M;
    }
    invfac[0] = 1;
    for(int i=1; i<=(k+1); i++){
        invfac[i] = inv[i] * invfac[i-1] % M;
    }
    vector<long long> prefix(k+2), suffix(k+2);
    prefix[0] = 1;
    for(int i=1; i<=(k+1); i++){
        prefix[i] = (((n-i+1 + M) % M) * prefix[i-1]) % M;
    }
    suffix[k+1] = 1;
    for(int i=k; i>=0; i--){
        suffix[i] = (suffix[i+1] * ((n-i-1 + M) % M)) % M;
    }
    long long ans = 0;
    for(int i=0; i<=(k+1); i++){
        ans = (ans + (((((y[i] * (prefix[i] * suffix[i] % M) % M) % M) * invfac[i] % M) * invfac[k+1-i] % M) % M) * powmod(M-1, k+1-i) % M) % M;
    }
    cout << ans;
}

// fix the base for powmod when dealing with -1
// out of bounds in inv[n-i]
// cannot use the trick prefix total * inv[n-i] -> because if n, k (k = n-1) -> 0