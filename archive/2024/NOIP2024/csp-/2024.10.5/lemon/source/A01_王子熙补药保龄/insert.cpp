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
const ll maxn=5e6+100;
const ll inf=0x3f3f3f3f3f3f3f3f;
const double eps=1e-9;
const ll mod=1e9+7;
inline ll rd(){ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void fill(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
}
ll n,m,A;
ll a[maxn],g[maxn];
pair<ll,ll> q[maxn];
ll fr,be,ans,sum; 
int main(){
	fill();
	n=rd(),m=rd(),A=rd();
	for(ll i=1;i<=n;++i) a[i]=rd();
	a[n+1]=A;
	if(m==1){
		for(ll i=1;i<=n+1;i++) sum+=a[i];
		cout<<sum<<"\n";
		return 0;
	}
	fr=1,be=0;
	for(ll i=1;i<=n+1;++i){
		if(i<m){
			while(q[be].first<=a[i]&&be>=fr) be--;
			q[++be]=mk(a[i],i);
			continue;
		}
		while(q[fr].second<i-(m-1)&&fr<=be) fr++;
		while(q[be].first<=a[i]&&be>=fr) be--;
		q[++be]=mk(a[i],i);
		sum+=q[fr].first;
	}
	fr=1,be=0;
	for(ll i=1;i<=n+1;++i){
		if(i<m-1){
			while(q[be].first<=a[i]&&be>=fr) be--;
			q[++be]=mk(a[i],i);
			continue;
		}
		while(q[fr].second<i-(m-2)&&fr<=be) fr++;
		while(q[be].first<=a[i]&&be>=fr) be--;
		q[++be]=mk(a[i],i);
		g[i]=q[fr].first;
	}
	ans=sum;
	for(ll i=n;i>=1;--i){
		ll det=0;
		if(i+m<=n){
			det+=max(g[i+m-1],a[i]);
			det-=max(g[i+m-1],A);
		}
		if(i>=m){
			det-=max(g[i-1],a[i]);
			det+=max(g[i-1],A);
		}
		sum+=det;
		ans=max(ans,sum);
	//	cout<<i<<"  "<<sum<<"\n";
	}
	cout<<ans<<"\n";
	return 0;
}
