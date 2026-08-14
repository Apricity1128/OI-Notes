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
	freopen("data.out","w",stdout);
}
const int N=1e7+5;
int mu[N],p[N],prime[N];
const int mod=998244353;
int calc(int l,int r) {
	int rr=sqrt(r),l2=sqrt(l-1);
	return (mu[rr]-mu[l2]+mod)%mod;
}
signed main(){
//	fil();
	int n=read(),m=read();
	if(n>m) swap(n,m);
	int s=sqrt(n+1),cnt=0;
	mu[1]=1;
	for(int i=2;i<=s;i++) {
		if(!p[i]) prime[++cnt]=i,mu[i]=-1;
		for(int j=1;j<=cnt&&prime[j]*i<=s;j++) {
			p[prime[j]*i]=1;
			mu[prime[j]*i]=-mu[i];
			if(i%prime[j]==0) {
				mu[i*prime[j]]=0;
				break;
			}
		}
	}
	for(int i=1;i<=s;i++) {
		mu[i]+=mu[i-1];
		mu[i]%=mod;
	}
	int ans=0;
	for(int l=1,r;l<=n;l=r+1) {
		r=min((n/(n/l)),m/(m/l));
		if(r>n) r=n;
		ans+=calc(l,r)%mod*(n/l)%mod*(m/l)%mod;
		ans%=mod;
	}
	cout<<ans%mod<<endl;	
	return 0;
}
