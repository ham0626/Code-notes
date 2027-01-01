#include<bits/stdc++.h>
using namespace std;
int n;
int a[105],com[105];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int id=0,len=0,maxx=1;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=n;i++){
        for(int j=1;j<i;j++){
            if(a[j]<a[i]) com[i]++;
        }
    }
    for(int i=1;i<=n;i++) cout<<com[i]<<" ";
    return 0;
}