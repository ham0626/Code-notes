#include<bits/stdc++.h>
using namespace std;
long long n,k;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>k;
    long long sum=0;
    sum+=n;
    int u=n/k;
    int v=n%k;
    while(u!=0){
        sum+=u;
        int tmp=u;
        u=(v+u)/k;
        v=(v+tmp)%k;
    }
    cout<<sum;
    return 0;
}