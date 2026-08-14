#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h; 
}
const int N=5e5+5;
int n,a[N],b[N];
const int M=1e7+100;
int prime[M],p[M],sm[M],sum[M];
int main(){
	freopen("catgcd.in","r",stdin);
	freopen("catgcd.out","w",stdout);
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int gcd=a[1];
	for(int i=2;i<=n;i++) {
		gcd=__gcd(gcd,a[i]);
	}
	int mxb=0;
	for(int i=1;i<=n;i++) {
		int x=a[i]/gcd;
		b[i]=x;
		mxb=max(mxb,b[i]);
	}
	memset(p,1,sizeof p);
	p[2]=1;
	int cnt=0;
	for(int i=2;i<=mxb;i++) {
		if(p[i]) prime[++cnt]=i,sm[i]=i;
		for(int j=1;j<=cnt&&i*prime[j]<=mxb;j++) {
			p[i*prime[j]]=0;sm[i*prime[j]]=prime[j];
			if(i%prime[j]==0) {
				break;
			}
		}
	}
	for(int i=1;i<=n;i++){
		if(p[b[i]]) sum[b[i]]++;
		for(int j=1;prime[j]*prime[j]<=b[i]&&j<=cnt;j++){
			if(b[i]%prime[j]==0) {
				sum[prime[j]]++;
				sum[b[i]/prime[j]]++;
			}
		}
	}
	int ans=n+10;
	for(int i=1;i<=cnt;i++) {
		ans=min(ans,n-sum[prime[i]]);
	}
	
	if(ans>n) cout<<-1;
	else cout<<ans;
	return 0;
}
