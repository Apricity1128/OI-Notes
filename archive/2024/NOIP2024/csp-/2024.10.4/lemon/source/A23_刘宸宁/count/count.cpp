#include<bits/stdc++.h>
#define fo(a,i,b) for(register ll i=a;i<=b;++i)
#define Fo(a,i,b) for(register ll i=a;i>=b;--i)
#define INF 0x3f3f3f3f3f3f3f3f
#define inf 0x3f3f3f3f
#define read(x) scanf("%d",&x)
#pragma GCC optimize(2)
typedef long long ll;
using namespace std;
const ll N=5e5+5;
ll n,m,f[1005][1005][2],k,t,mp[1005][1005];
const ll mod=1e9+7; 
inline ll qpow(ll a,ll b){return (!b?1:qpow(a*a%mod,b>>1)*((b&1)?a:1))%mod;}
inline void solve(){
	read(n),read(m);read(k);read(t);
	if(k==1){cout<<n*m-t<<endl;return;} 
	if(!t&&k==2){ll sum=n*m;printf("%lld\n",((sum%mod*(sum-1)%mod*qpow(2,mod-2)-(n-1)*m%mod-n*(m-1)%mod+mod)%mod));}
	printf("0\n");
}
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	ll tt;read(tt);while(tt--){solve();}
	return 0;
}
