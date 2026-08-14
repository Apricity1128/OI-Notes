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
	freopen("data.in","r",stdin);
	freopen("std.out","w",stdout);
}
stack<int>st;
const int N=2e5+500,mod=1e9+7;
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int a[N],cnt[N],sum[N],g[N],f[N];
void work() {
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		cnt[i]=cnt[i-1];
		while(a[i]%2==0) {
			cnt[i]++;a[i]/=2;
		}
		sum[i]=sum[i-1]+a[i];
	}
	memset(f,0,sizeof f);
	for(int i=1;i<=n;i++) {
		for(int j=0;j<i;j++) f[i]=max(f[i],f[j]+sum[i-1]-sum[j]+ksm(2,cnt[i]-cnt[j])*a[i]);
		cout<<f[i]<<" ";
	}
	cout<<"\n";
}
signed main(){
	fil();
	int T=read();while(T--) work();
	return 0;
}

