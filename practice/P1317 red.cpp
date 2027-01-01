#include<bits/stdc++.h>
using namespace std;
int n;
int hei[10005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int dow=0,ans=0;//0平地 1上升 -1下降
    for(int i=1;i<=n;i++) cin>>hei[i];
    for(int i=2;i<=n;i++){
        if(hei[i]-hei[i-1]<0) dow=-1;
        else if(hei[i]>hei[i-1]&&dow==-1) dow=1,ans++;
    }
    cout<<ans;
    return 0;
}