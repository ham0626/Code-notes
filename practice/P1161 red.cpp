#include<bits/stdc++.h>
using namespace std;
int n;
int op[2000005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    while(n--){
        double a;
        int t;
        cin>>a>>t;
        for(int i=1;i<=t;i++){
            int id=(int)floor(i*a);
            op[id]^=1;
        }
    }
    for(int i=1;i<=2000000;i++){
        if(op[i]==1){
            cout<<i;
            return 0;
        }
    }
    return 0;
}