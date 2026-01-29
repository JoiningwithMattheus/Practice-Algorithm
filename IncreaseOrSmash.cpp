#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        unordered_set<int> s;
        int temp;
        for(int i=0; i<n; i++){
            cin >> temp;
            s.emplace(temp);
        }
        if(n == 1) cout << 1 << "\n";
        else cout << 2*s.size() - 1 << "\n"; 
    }
}