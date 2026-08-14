#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
void fil(){
	freopen("time.in","r",stdin);
	freopen("time.out","w",stdout);
}
#define ll long long
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
ll f[N],k,n,t[N];
int vis[N];
const int mod=1440;
ll maxx,ans;
void dfs(ll x,ll sum1,ll sum2){
	if(x>maxx){
		maxx=x;
		ans=sum2%mod;
	}else if(x==maxx) {
		ans=min(ans%mod,sum2);
	}
	for(int i=1;i<=n;i++) {
		if(vis[i]) continue;
		if(sum1+t[i]>k) {
			continue;
		} 
		vis[i]=1;
		dfs(x+1,sum1+t[i],(sum2+sum1+t[i])%mod);
		vis[i]=0;
	}
	return ;
}
int main(){
	fil();
	k=read(),n=read();
	for(int i=1;i<=n;i++) t[i]=read();
	dfs(0,0,0);	
	cout<<maxx<<" "<<ans; 
	
	return 0;
}

