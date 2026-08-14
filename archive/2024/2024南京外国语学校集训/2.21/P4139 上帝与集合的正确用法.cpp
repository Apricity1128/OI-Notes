#include <bits/stdc++.h>
#define ll long long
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
const int N=1e7+505;
int p[N],prime[N],phi[N];
ll ksm(ll a,ll b,ll c){
	if(b==0) return 1ll%c;
	if(b==1) return a%c;
	ll s=ksm(a,b/2,c);
	s=s*s%c;
	if(b%2) s=s*a%c;
	return s;
} 
ll solve(int mod) {
	if(mod==1) return 1;
	return ksm(2,solve(phi[mod])+phi[mod],mod);
}
signed main(){
	//fil();
	int m=1e7,cnt=0;
	p[1]=1;
	phi[1]=0;
	for(int i=2;i<=m;i++) {
		if(!p[i]) prime[++cnt]=i,phi[i]=i-1;
		for(int j=1;j<=cnt&&i*prime[j]<=m;j++) {
			p[i*prime[j]]=1;
			if(i%prime[j]==0) {
				phi[i*prime[j]]=phi[i]*prime[j];
				break;
			}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
	}
	cout<<phi[20]<<endl;
	int T=read();
	for(int i=1;i<=T;i++) {
		ll p=read();
		cout<<solve(p)<<endl;
	}
	return 0;
}

