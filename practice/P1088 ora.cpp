#include<bits/stdc++.h>
using namespace std;
int n,m;
int num[10005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=m;
    for(int i=1;i<=n;i++) cin>>num[i];
    for(int i=1;i<=m;i++)
        next_permutation(num+1,num+n+1);
    for(int i=1;i<=n;i++) cout<<num[i]<<" ";
    return 0;
}