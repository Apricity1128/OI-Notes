#include<iostream>
#include<cstdio>
#include<cstring>
#include<cstdlib>
#include<ctime>
#include<algorithm>
#include<cmath>
#include<vector>
#include<map>
#include<queue>
#include<stack>
#include<string>
#define ll long long
#define bug cout<<"bug"<<"\n"
#define mk make_pair
#define fi first
#define se second
#define pii pair<ll,ll>
#define fo(i,a,b) for(ll i=a;i<=b;i++)
#define rfo(i,a,b) for(ll i=a;i>=b;i--)
#define ls (p<<1)
#define rs (p<<1|1)
using namespace std;
const ll maxn=1e6+100;
const ll inf=0x3f3f3f3f3f3f3f3f;
const double eps=1e-9;
const ll mod=1e9+7;
inline ll rd(){ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void fill(){
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
}
ll q;
map<ll,ll> mp;
ll power(ll a,ll b){
	ll sum=1;
	while(b){
		if(b&1) sum=sum*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return sum;
}
int main(){
	fill();
	q=rd(); 
	for(ll i=1,x,y;i<=q;i++){
		x=rd(),y=rd();
		mp[x]=y;
		ll sum=0,ans=0;
		for(map<ll,ll>::iterator it=mp.begin();it!=mp.end();it++){
			pair<ll,ll> t=*it;
			t.second+=sum;
			sum=0;
			map<ll,ll>::iterator iit=it;
			if((++iit)!=mp.end()){
				pair<ll,ll> tt=*iit;
				if((t.first+t.second-1)>=tt.first){
					sum=(t.second-(tt.first-t.first));
					ans+=(tt.first-t.first)*((tt.first+t.first)%mod-1)%mod*power(2,mod-2)%mod;
					ans%=mod;
			//	cout<<ans<<" "<<sum<<"\n"
					continue;
				}
			}
			ans+=t.second*((2*t.first%mod+t.second-1)%mod)%mod*power(2,mod-2)%mod;
			ans%=mod;
		//	cout<<ans<<" "<<sum<<"\n";
		}
		cout<<ans<<"\n";
	}
	return 0;
}

