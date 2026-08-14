#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar(); 
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("prime.in","r",stdin);
	freopen("prime.out","w",stdout);
}
const int N=1e7+100;
int prime[N],sum[N];
bool p[N],fav[N];
signed main(){
	fil();
	int n=1e7+5,cnt=0;
	p[1]=1;
	fav[1]=1;
	for(int i=2;i<=n;i++) {
		if(!p[i]) prime[++cnt]=i;
		for(int j=1;j<=cnt&&i*prime[j]<=n;j++) {
			p[i*prime[j]]=1;
			if(p[i]) fav[i*prime[j]]=1;
		}
	}
	for(int i=1;i<=n;i++) {
		sum[i]=sum[i-1]+(fav[i]==0);
	}
	int Q=read();
	while(Q--){
		int l=read(),r=read();
		printf("%lld\n",sum[r]-sum[l-1]);
	}
	return 0;
}
