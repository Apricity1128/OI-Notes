#include <bits/stdc++.h>
#define ll long long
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
int calc(int n,int k) {
	int ans=0;
	for(int l=1,r;l<=n;l=r+1) {
		r=min(n/(n/l),n);
		ans+=(n/l)*(r-l+1);
	}
	return ans;
}
const int N=1e5+5;
int p[N],prime[N],mu[N],f[N],s[N]; 
int smu[N];
int main(){
//	fil();
	int m=5e4+5,cnt=0;
	mu[1]=1;
	for(int i=2;i<=m;i++) {
		if(!p[i]) prime[++cnt]=i,mu[i]=-1;
		for(int j=1;j<=cnt&&i*prime[j]<=m;j++) {
			p[prime[j]*i]=1;
			if(i%prime[j]==0) {
				mu[i*prime[j]]=0;
				break;
			}
			mu[i*prime[j]]=-mu[i];
		}
	}
	for(int i=1;i<=m;i++) smu[i]=smu[i-1]+mu[i];
	for(int i=1;i<=m;i++) f[i]=calc(i,i);
	int T=read();
	while(T--) {
		int n=read(),m=read();
		if(n>m) swap(n,m);
		int ans=0;
		for(int l=1,r;l<=n;l=r+1) {
			r=min(min(m/(m/l),n/(n/l)),n);
			ans+=(smu[r]-smu[l-1])*f[n/l]*f[m/l];
		}
		cout<<ans<<"\n";
	}
	return 0;
}

