#include<bits/stdc++.h>
using namespace std;
int a,b,c;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>a>>b>>c;
    int minn=min({a,b,c});
    int maxx=max({a,b,c});
    int d=gcd(minn,maxx);
    cout<<minn/d<<"/"<<maxx/d;
    return 0;
}