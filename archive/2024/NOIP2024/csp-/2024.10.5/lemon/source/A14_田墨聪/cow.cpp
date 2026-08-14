#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
#define ll long long
#define il inline
#define N 500005
#define mod 1000000007
#define inv2 500000004
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') {f=-1;} c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
ll q;
ll x[N],y[N],plc[N];
namespace sub_bf {
	ll now[N];
	il __int128 Sum(__int128 l,__int128 r) {
		if(l>r) return 0;
		l%=mod,r%=mod;
		__int128 ans=(l+r)%mod*(((r-l+1)%mod+mod)%mod)%mod;
		ans=ans*inv2%mod;
		return ans;
	}
	il void solve() {
		for(int i=1;i<=q;i++) plc[i]=x[i];
		sort(x+1,x+q+1);
		ll siz=unique(x+1,x+q+1)-x-1;
		for(int i=1;i<=q;i++) plc[i]=lower_bound(x+1,x+siz+1,plc[i])-x;
		x[siz+1]=1e15;
		for(int p=1;p<=q;p++) {
			now[plc[p]]=y[p];
			ll lim=0,lft=0,rht=0;__int128 ans=0;
			for(int i=1;i<=siz+1;i++) {
				if(lim==0) {
					ans=(ans+Sum(x[lft],x[lft]+rht-1))%mod;
					lft=rht=0;
				}
				lim+=now[i],rht+=now[i];
				if(lim>0&&lft==0) lft=i;
				lim-=x[i+1]-x[i];
				lim=max(lim,0ll);
			}
			ll tmp=ans;
			printf("%lld\n",tmp);
		}
	}
}
int main() {
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
	q=read();
	for(int i=1;i<=q;i++) x[i]=read(),y[i]=read();
	if(q<=5000) sub_bf::solve();
	return 0;
}

