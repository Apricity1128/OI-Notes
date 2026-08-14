#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int mod=20101009;
int calc(int x) {
	return ((1+x)*x/2)%mod;
}
const int N=1e7+500;
int p[N],prime[N],mu[N],s[N]; 
int smu[N];
int f(int n,int m) {
	if(n>m) swap(n,m);
	int ans=0;
	for(int l=1,r;l<=n;l=r+1) {
		r=min(min(n,n/(n/l)),m/(m/l));
		ans+=((smu[r]-smu[l-1]+mod)%mod)*calc(n/l)%mod*calc(m/l)%mod;
		ans%=mod;
	}
	return ans;
}
signed main(){
//	fil();
	int n=read(),m=read();
	int M=max(n,m),cnt=0;
	mu[1]=1;
	for(int i=2;i<=M;i++) {
		if(!p[i]) prime[++cnt]=i,mu[i]=-1;
		for(int j=1;j<=cnt&&i*prime[j]<=M;j++) {
			p[prime[j]*i]=1;
			if(i%prime[j]==0) {
				mu[i*prime[j]]=0;
				break;
			}
			mu[i*prime[j]]=-mu[i];
		}
	}
	for(int i=1;i<=M;i++) mu[i]=(mu[i]*(i*i%mod)+mod)%mod,smu[i]=smu[i-1]+mu[i],smu[i]%=mod;
	if(n>m) swap(n,m);
	int ans=0;
	for(int l=1,r;l<=n;l=r+1) {
		r=min(min(n,n/(n/l)),m/(m/l));
		ans+=f(n/l,m/l)*(calc(r)-calc(l-1)+mod)%mod%mod;
		ans%=mod;
	}
	cout<<ans<<endl;
	return 0;
}

