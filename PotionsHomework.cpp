#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    const int M = 1e4+7;
    vector<long long> A(n);
    for(int i=0; i<n; i++){
        cin >> A[i];
    }
    sort(A.begin(), A.end());
    long long ans = 0;
    for(int i=0; i<n/2; i++){
        ans = (ans + (A[i] * A[n-i-1] * 2 % M)) % M;
    }
    if(n & 1){
        ans  = (ans + (A[n/2] * A[n/2] % M)) % M;
    }
    cout << ans;
}