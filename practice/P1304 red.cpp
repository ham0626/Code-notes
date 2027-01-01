#include<bits/stdc++.h>
using namespace std;
int n;
int cnt=3;
int pri[1300];
void pro(){
    pri[1]=2;
    pri[2]=3;
    for(int i=5;i<=10000;i++){
        int flag=0;
        for(int j=2;j*j<=i;j++){
            if(i%j==0){
                flag=1;
                break;
            }
        }
        if(flag==0) pri[cnt]=i,cnt++;
    }
    return;
}
bool ispri(int x){
    for(int i=1;i<cnt;i++){
        if(pri[i]==x) return true;
    }
    return false;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    pro();
    for(int i=4;i<=n;i+=2){
        cout<<i<<"=";
        for(int j=1;j<=i/2;j++){
            if(ispri(j)&&ispri(i-j)){
                cout<<j<<"+"<<i-j<<'\n';
                break;
            }
        }
    }
    return 0;
}