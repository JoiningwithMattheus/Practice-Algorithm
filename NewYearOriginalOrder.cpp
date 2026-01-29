#include <bits/stdc++.h>
using namespace std;
const int M = 1e9+7;
vector<int> pre(10);
long long sumMod(string s){
    s.erase(remove(s.begin(), s.end(), '0'), s.end());
    sort(s.begin(), s.end());
    long long sum = 0;
    int dec = 1;
    for(size_t i=s.size()-1; i>=0; i--){
        int x = (s[i] - '0')*dec%M;
        sum = (sum + x) % M;
        dec = dec * 10 % M;
    }
    return sum;
}
long long handleDigit(int d, int i){
    for(int i=0; i<)
}
int main(){
    string x;
    cin >> x;
    reverse(x.begin(), x.end());
    int n = x.length();
    //handling the reverse
    long long ans = sumMod(x);
    //build dp 
    pre[0] = 0;
    for(int i=1; i<=9; i++){
        pre[i] += pre[i-1]; 
    }
    int dec = 1;
    for(int i=1; i<n; i++){
        int d = x[i] - '0';
        ans = ans + (45 * dec % M) + ;
        dec = dec * 10 % M;
    }
}