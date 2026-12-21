#include<bits/stdc++.h>
using namespace std;
string s;
int m,lens;
//查找某一段不能除 只能乘
//溢出long long自动转余数
unsigned long long hashh[1000005];
unsigned long long pb[1000005];//预处理pow大小
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>s;
    lens=s.size();
    s=" "+s;
    for(int i=1;i<=lens;i++){
        hashh[i]=hashh[i-1]*131+s[i];
    }
    pb[0]=1;
    for(int i=1;i<=lens;i++){
        pb[i]=131*pb[i-1];
    }
    cin>>m;
    while(m--){
        int l1,r1,l2,r2;
        cin>>l1>>r1>>l2>>r2;
        unsigned long long ans1=hashh[r1]-pb[r1-l1+1]*hashh[l1-1];//要把l1包含进去
        unsigned long long ans2=hashh[r2]-pb[r2-l2+1]*hashh[l2-1];//要把l1包含进去
        if(ans1==ans2) cout<<"Yes"<<'\n';
        else cout<<"No"<<'\n';
    }
    return 0;
}