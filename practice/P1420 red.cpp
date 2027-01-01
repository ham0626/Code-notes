#include<bits/stdc++.h>
using namespace std;
int n;
int a[10005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int id=0,len=0,maxx=1;
    for(int i=1;i<=n;i++) cin>>a[i];
    id=a[1],len=1;
    for(int i=2;i<=n;i++){
        if(a[i]-id==1){
            len++,id=a[i];
            maxx=max(maxx,len);
        }
        else id=a[i],len=1;
    }
    cout<<maxx;
    return 0;
}