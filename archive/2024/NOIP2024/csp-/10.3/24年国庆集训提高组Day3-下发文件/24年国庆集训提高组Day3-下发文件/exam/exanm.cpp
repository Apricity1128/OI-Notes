#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
//	freopen("3.in","r",stdin);
//	freopen("data.out","w",stdout);
}
const int mod=1e9+7,N=1e6+5;
int tot[N],sum[N];
vector<int>v[N];
int ksm(int a,int b) {
	if(b==0) return 1;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
signed main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		tot[i]=read();
		for(int j=1;j<=tot[i];j++) {
			int x=read();v[i].push_back(x);
			sum[x]++;
		}
	}

	int ans=0;
	for(int i=1;i<=n;i++) {
		for(int x:v[i]) {
			ans=(ans+ksm(n*tot[i]%mod*n%mod,mod-2)%mod*sum[x]%mod)%mod;
		}
	}
	cout<<ans<<endl;
	return 0;
}

