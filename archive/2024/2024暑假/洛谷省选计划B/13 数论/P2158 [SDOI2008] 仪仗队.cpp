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
const int N=1e5+500;
int p[N],prime[N],phi[N]; 
signed main(){
//	fil();
	int n=read(),cnt=0;
	phi[1]=1;
	for(int i=2;i<=n;i++) {
		if(!p[i]) prime[++cnt]=i,phi[i]=i-1;
		for(int j=1;j<=cnt&&i*prime[j]<=n;j++) {
			p[prime[j]*i]=1;
			if(i%prime[j]==0) {
				phi[i*prime[j]]=phi[i]*prime[j];
				break;
			}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
	}
	if(n==1) {
		cout<<0<<endl;
		return 0;
	}
	int ans=3;
	for(int i=2;i<=n-1;i++) {
//		cout<<phi[i]<<endl;
		ans+=phi[i]*2;
	}
	cout<<ans<<endl;
	return 0;
}

