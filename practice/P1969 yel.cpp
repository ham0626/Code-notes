#include<bits/stdc++.h>
using namespace std;
int n;
int hei[100005],diff[100005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>hei[i];
        diff[i]=hei[i]-hei[i-1];
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        if(diff[i]>0) ans+=diff[i];
    }
    cout<<ans;
    return 0;
}