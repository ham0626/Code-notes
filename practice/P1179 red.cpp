#include<bits/stdc++.h>
using namespace std;
int l,r;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>l>>r;
    int sum=0;
    for(int i=l;i<=r;i++){
        int t=i;
        while(t!=0){
            if(t%10==2) sum++;
            t=t/10;
        }
    }
    cout<<sum;
    return 0;
}