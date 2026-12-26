#include<bits/stdc++.h>
using namespace std;
int n,m;
struct Node{
    int id,gra;
}att[5005];
void mergesort(Node att[],int l,int r){
    if(l==r) return;//到底了
    Node tmp[5005];
    int i=l,j=(l+r)/2+1;//左指针 右指针
    int mid=(l+r)/2;
    int top=l;//tmp的指针
    mergesort(att,l,mid);//往下走
    mergesort(att,j,r);
    while(i<=mid&&j<=r){
        if(att[i].gra<att[j].gra) tmp[top++]=att[i++];
        else if(att[i].gra==att[j].gra){
            if(att[i].id>att[j].id) tmp[top++]=att[i++];
            else tmp[top++]=att[j++];
        }
        else tmp[top++]=att[j++];
    }
    while(i<=mid) tmp[top++]=att[i++];
    while(j<=r) tmp[top++]=att[j++];//装的都是排好序的
    for(int k=l;k<=r;k++) att[k]=tmp[k];
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>att[i].id>>att[i].gra;
    mergesort(att,1,n);
    int k=(int)(m*1.5);
    cout<<att[n-k+1].gra<<" ";
    int num=0;
    for(int i=n;i>=1;i--){
        if(att[i].gra>=att[n-k+1].gra) num++;
    }
    cout<<num<<'\n';
    for(int i=n;i>=n-num+1;i--){
        cout<<att[i].id<<" "<<att[i].gra<<'\n';
    }
    return 0;
}