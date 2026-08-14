#include<bits/stdc++.h>

using namespace std;
using E=long long;
const E inf=1e16;

template<class A,class B>
bool chkmax(A &t,B x){
  return t<x?t=x,1:0;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("force.out","w",stdout);
}
int main(){
fil();
  int n,C,K;
  cin>>n>>C>>K;
  vector<int> v(n+1),w(n+1),ord(n+1);
  for(int i=1; i<=n; i++){
    cin>>v[i]>>w[i];
    ord[i]=i;
  }
  sort(ord.begin()+1,ord.end(),[&](int x,int y){ return v[x]<v[y]; });
  auto tmpv=v,tmpw=w;
  for(int i=1; i<=n; i++){
    tmpv[i]=v[ord[i]];
    tmpw[i]=w[ord[i]];
  }
  v=tmpv;
  w=tmpw;
  vector<vector<E>> dp(C+1,vector<E>(K*2+5,-inf) );
  auto bk=dp,nxt=dp;
  int dlt=K;
  dp[0][0+dlt]=0;
  for(int t=0; t<n; t++){
    nxt=bk;
    for(int i=C; i>=0; i--){
      for(int j=0; j>=0; j--){
        for(int k=-K; k<=K; k++){
          chkmax(nxt[i][k+dlt],dp[i][k+dlt]);
          if(i+v[t+1]<=C) chkmax(nxt[i+v[t+1]][k+dlt],dp[i][k+dlt]+w[t+1]);
          if(k!=-K) chkmax(nxt[i][k-1+dlt],dp[i][k+dlt]+w[t+1]);
          if(i+v[t+1]<=C&&j<K&&k<K) chkmax(nxt[i+v[t+1]][k+1+dlt],dp[i][k+dlt]);
        }
      }
    }
    swap(dp,nxt);
  }
  E ans=-inf;
  for(int i=0; i<=C; i++){
      chkmax(ans,dp[i][0+dlt]);
  }
  cout<<ans;

  return 0;
}
/*
3 5 1
8 7
3 3
2 4

*/
