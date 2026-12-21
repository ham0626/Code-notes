#include<bits/stdc++.h>
using namespace std;
int n,k;
long long num[1000005],maxx[1000005],minn[1000005];
deque<int> qmax,qmin;
//下标进队
//从队尾开始看 所有小于等于我的都pop出去直到比我大的 然后我从队尾进队
//然后查询最大的时候我就看队头的值 如果下标小于i-k+1 那就pop掉看下一个
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>num[i];
    for(int i=1;i<=n;i++){
        while(!qmax.empty()&&num[qmax.back()]<=num[i]){//防止空队列
            int u=qmax.back();//最后一个元素
            if(num[u]<=num[i]) qmax.pop_back();//删队尾
            else{
                qmax.push_back(i);
                break;
            }
        }
        qmax.push_back(i);
        while(!qmax.empty()){
            int u=qmax.front();//最后一个元素
            if(u<i-k+1) qmax.pop_front();//删队头
            else{
                maxx[i]=num[u];
                break;
            }
        }
        while(!qmin.empty()&&num[qmin.back()]>=num[i]){//值从小到大
            int u=qmin.back();//最后一个元素
            if(num[u]>=num[i]) qmin.pop_back();//删队尾
            else{
                qmin.push_back(i);
                break;
            }
        }
        qmin.push_back(i);
        while(!qmin.empty()){
            int u=qmin.front();//最后一个元素
            if(u<i-k+1) qmin.pop_front();//删队头
            else{
                minn[i]=num[u];
                break;
            }
        }
    }
    for(int i=k;i<=n;i++) cout<<minn[i]<<" ";
    cout<<'\n';
    for(int i=k;i<=n;i++) cout<<maxx[i]<<" ";
    return 0;
}