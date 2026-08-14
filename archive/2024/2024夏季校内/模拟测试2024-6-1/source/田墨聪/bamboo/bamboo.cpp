#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
#define ll long long
#define il inline
#define N 105
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') {f=-1;} c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
ll n,m,h[N],s,ans=0;
il ll calc(ll x) {
	ll ans=m+1;
	for(int i=1;i<=n;i++) {
		ll p=(h[i]+x-1)/x;
		if(p==1) continue;
		ans=min(ans,(h[i]+p-2)/(p-1));
	}
	return ans;
}
int main() {
	freopen("bamboo.in","r",stdin);
	freopen("bamboo.out","w",stdout);
	n=read(),m=read();
	for(ll i=1;i<=n;i++) h[i]=read(),s+=h[i];
	m+=s;
	for(ll l=1,r=calc(l)-1;l<=m;l=r+1,r=calc(l)-1) {
		ll sum=0;
		for(int i=1;i<=n;i++) sum+=(h[i]+l-1)/l;
		if(r*sum<m) ans=max(ans,r);
		else {
			if(m/sum>=l) ans=max(ans,m/sum);
		}
	}
	printf("%lld\n",ans);
	return 0;
}

