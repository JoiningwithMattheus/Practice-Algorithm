#include <bits/stdc++.h>
using namespace std;
int n;
int a[101];
int dp[101][3];
int f(int i, int last){
    if(i == n) return 0;
    if(dp[i][last] != -1) return dp[i][last];
    int res = 1 + f(i+1, 0);
    if((a[i] == 1 || a[i] == 3) && last != 1){
        res = min(res, f(i+1, 1));
    } 
    if((a[i] == 2 || a[i] == 3) && last != 2){
        res = min(res, f(i+1, 2));
    }
    return dp[i][last] = res;
}
int main(){
    cin >> n;
    for(int i=0; i<n; i++){
        cin >> a[i];
    }
    memset(dp, -1, sizeof(dp));
    cout << f(0, 0);
}