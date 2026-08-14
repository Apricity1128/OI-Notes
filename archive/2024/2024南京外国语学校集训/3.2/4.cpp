#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=3e5+500,mod=1e9+7;
int a[N],dp[N];
void work() {
	int n=read();
	int k=read();
	int sum=0;
	for(int i=1;i<=n;i++) a[i]=dp[i]=0;

	for(int i=1;i<=n;i++) a[i]=read(),sum+=a[i],(sum=(sum+mod)%mod);//s[i]=s[i-1]+a[i];
	int ans=0;
	for(int i=1;i<=n;i++) {
		dp[i]=max(0ll,dp[i-1]+a[i]);//+a[i];
		ans=max(ans,dp[i]);
	}
	ans%=mod;
	sum%=mod;
	sum=(sum-ans+mod)%mod;
	for(int i=1;i<=k;i++) {
		ans*=2ll;
		ans%=mod;
	}
	cout<<(sum%mod+ans%mod+mod)%mod<<endl;
}
signed main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}

