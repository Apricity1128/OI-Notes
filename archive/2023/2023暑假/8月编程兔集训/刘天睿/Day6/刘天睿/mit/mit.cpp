#include <bits/stdc++.h>
using namespace std;
#define int long long
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
void fil(){
	freopen("mit.in","r",stdin);
	freopen("mit.out","w",stdout);
}
const int N=5e5+100;
int n,mod;
int ny[N];
int ksm(int a,int b){
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
void init(){
	ny[0]=1;
	for(int i=1;i<=n;i++) {
		ny[i]=ksm(i,mod-2)%mod;
	}
}

int ans1,ans2;
void dfs(int x,int ans,int maxx){
	if(x==0) {
		ans1=max(ans1,maxx);
		ans2=(ans2+ans)%mod;
	}
	for(int i=1;i<=x;i++) {
		dfs(x-i,(ans*(i*ny[x]%mod))%mod,maxx*i);
	}
}
signed main(){
//	n=3,mod=998244353;
	fil();
	n=read(),mod=read();	
	init();
	dfs(n,1,1);
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=i;j++) {
//			dp[i]=(dp[i]+dp[i-j]*ny[j]%mod)%mod;
//		}
//	}
	cout<<ans1%mod<<"\n"<<ans2%mod;
	return 0;
}

