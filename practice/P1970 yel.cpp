#include<bits/stdc++.h>
using namespace std;
int n;
int hei[100005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int dow=0,sum=1;
    for(int i=1;i<=n;i++) cin>>hei[i];
    for(int i=2;i<=n;i++){
        if(hei[i]-hei[i-1]>0&&dow!=1){
            dow=1;
            sum++;
        }
        else if(hei[i]-hei[i-1]<0&&dow!=-1){
            dow=-1;
            sum++;
        }
    }
    cout<<sum;
    return 0;
}