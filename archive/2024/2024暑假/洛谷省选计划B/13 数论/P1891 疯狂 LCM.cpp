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
const int N=1e7+500;
int p[N],prime[N],phi[N],f[N],s[N]; 
signed main(){
//	fil();
	int T=read(),cnt=0;
	phi[1]=1;
	int m=1e6+500;
	for(int i=2;i<=m;i++) {
		if(!p[i]) prime[++cnt]=i,phi[i]=i-1;
		for(int j=1;j<=cnt&&i*prime[j]<=m;j++) {
			p[prime[j]*i]=1;
			if(i%prime[j]==0) {
				phi[i*prime[j]]=phi[i]*prime[j];
				break;
			}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
	}
	for(int i=1;i<=m;i++) {
		for(int j=1;i*j<=m;j++) {
			f[i*j]+=j*phi[j];
		}
	}
//	for(int i=1;i<=m;i++) {
//		for(int j=1;i*j<=m;j++) s[i*j]+=f[j];
//	}
	while(T--) {
		int n=read();
		printf("%lld\n",(1+f[n])*n/2);
	}
	return 0;
}

