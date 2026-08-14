#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=3e5+5;
const int mod=1e9+7;
int q;
map<ll,ll> mp,nn;
ll ans=0;
struct node{
	ll x,y;
}a[N];
ll ksm(ll x,ll p){
	ll aa=1;
	while(p){
		if(p&1){
			aa=(aa*x)%mod;
		}
		x=(x*x)%mod;
		p>>=1;
	}
	return aa;
}
int main(){
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
	scanf("%d",&q);
	int fl=0,fl2=0;
	for(int i=1;i<=q;i++){
		scanf("%lld%lld",&a[i].x,&a[i].y);
		if(a[i].x!=a[i-1].x) fl=1; 
		if(a[i].y>10) fl2=1;
	}
	if(fl==0){
		for(int i=1;i<=q;i++){
			ll x=a[i].x,y=a[i].y;
			ans+=(x+x+y-1)%mod*y%mod*ksm(2,mod-2)%mod;
			printf("%lld\n",ans);
		}
	}else {
		ll ans=0;
	/*	for(int i=1;i<=q;i++){
			ll x=a[i].x,y=a[i].y;
			nn[x]=y;
			ll o=y,j,kk=0,u=11111;
			for(j=x;j<=x+y-1||u!=0;j++){
				if(mp[j]==0) ans=(ans+mp[j])%mod;
				mp[j]+=y;
				u=max(mp[j],y)-1;
				y--;
			}
			kk=j;
			while(mp[kk]&&!nn[kk]){
				ans=(ans-kk+mod)%mod;
				kk++;
			}
			printf("%lld\n",ans);
		}*/ 
		for(int i=1;i<=q;i++){
			ll x=a[i].x,y=a[i].y;
			ll u=0;
			ll p=y;
			int fl=1;
		//	cout<<i<<" "<<x<<" "<<y<<endl;
			for(int j=x;j<=x+y-1||u;j++){
			//	cout<<j<<" "<<u<<endl;
				if(mp[j]==0&&fl) {
					ans=(ans+j)%mod;
					mp[j]=p;
					p--;
				}else if(fl){
					u=mp[j]+p-1;
					fl=0;
					mp[j]=u;
				}else{
					if(mp[j]==0) ans+=j; 
					mp[j]=u-1;
					u--;
				}
			}
			printf("%lld\n",ans);
		} 
	}
	return 0;
}
