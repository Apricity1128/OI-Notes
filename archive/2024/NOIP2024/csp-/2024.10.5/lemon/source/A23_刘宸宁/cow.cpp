#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define inf 0x3f3f3f3f
#define fo(a,i,b) for(ll i=a;i<=b;++i)
#define Fo(a,i,b) for(ll i=a;i>=b;--i)
#define read(x) scanf("%lld",&x)
#define wr(x) printf("%lld",x)
#define pr printf("\n")
#define pp printf(" ")
#define pii pair<ll,ll>
//#pragma GCC optimize(2)
typedef long long ll;
using namespace std;
const ll N=3e5+10;
ll q,x,y; 
struct Que{ll x,y;}Q[N];
const ll mod=1e9+7;
/*
*/
int main(){
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);	
	read(q);ll flag=1;
	fo(1,i,q) 
		read(Q[i].x),read(Q[i].y);
	set<ll> st;
	map<ll,ll> mp;
	fo(1,i,q){
		ll x=Q[i].x,y=Q[i].y;
		mp[x]=y;
		st.insert(x);
		set<ll> ::iterator it=st.begin();
		ll ans=0;
		while(it!=st.end()){
			ll sum=mp[*it],beg=*it;
			set<ll> ::iterator it1=st.lower_bound(beg+sum);
			while(it!=it1) it++,sum+=mp[*it];
//			wr(beg),pp,wr(sum),pr;
			ans+=(beg+beg+sum-1)*sum/2%mod;
//			if(it!=st.end()) it++;
		}
		wr(ans);pr;
	}
	return 0;
}

