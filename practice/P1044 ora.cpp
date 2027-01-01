#include<bits/stdc++.h>
using namespace std;
int n;
long long sta[20];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    sta[0]=1;
    sta[1]=1;
    sta[2]=2;
    if(n<=2){
        cout<<sta[n];
        return 0;
    }
    for(int i=3;i<=n;i++){
        for(int j=1;j<=i;j++)
        sta[i]+=sta[j-1]*sta[i-j];
    }
    cout<<sta[n];
    return 0;
}