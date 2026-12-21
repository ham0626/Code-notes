#include<bits/stdc++.h>
using namespace std;
int k;
double sum;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>k;
    for(int i=1;i<=1000005;i++){
        sum+=1*1.00/i;
        if(sum>k){
            cout<<i;
            return 0;
        }
    }
    return 0;
}