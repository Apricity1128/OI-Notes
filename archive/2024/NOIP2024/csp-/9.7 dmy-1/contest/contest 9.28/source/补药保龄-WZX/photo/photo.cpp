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
#define fi first
#define se second
#define pii pair<ll,ll>
#define fo(i,a,b) for(ll i=a;i<=b;i++)
#define rfo(i,a,b) for(ll i=a;i>=b;i--)
#define ls (p<<1)
#define rs (p<<1|1)
using namespace std;
const ll maxn=5e5+100;
const ll inf=0x3f3f3f3f3f3f3f3f;
const double eps=1e-9;
const ll mod=1e9+7;
inline ll rd(){ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void fill(){
	freopen("photo.in","r",stdin);
	freopen("photo.out","w",stdout);
}
ll n,m,k;
ll a[maxn],pos[maxn],top,sum[maxn]; 
ll ans[maxn],tong[maxn];
vector<ll> ver[maxn];
int main(){
	fill(); 
	n=rd(),m=rd(),k=rd();
	for(ll i=1;i<=n;i++) a[i]=rd();
	ll t=1,fl=0;
	while(1){
		if(t==1&&fl) break;
		fl++;
		pos[t]=1;
		pos[t+n]=1;
		t+=k;
		if(t>n) t-=n;
	}
	for(ll i=1;i<=m;i++) ans[i]+=fl;
	for(ll i=1;i<=2*n;i++) sum[i]=sum[i-1]+pos[i];
	for(ll i=1;i<=n;i++) ver[a[i]].push_back(i);
	for(ll i=1;i<=m;i++){
		if(ver[i].size()==0){ans[i]=0;continue;}
		if(ver[i].size()==1){ans[i]+=(sum[ver[i][0]]-sum[ver[i][0]+n-k]);continue;}
		for(ll j=0;j<ver[i].size()-1;j++){
			ll s=ver[i][j],t=ver[i][j+1];
			if(t-s<=k) continue;
			ans[i]-=(sum[t-k]-sum[s]);
		}
		ll s=ver[i][0],t=ver[i][ver[i].size()-1];
		s+=n;
		if(s-t<=k) continue;
		ans[i]-=(sum[s-k]-sum[t]);
	}
//	cout<<ver[1].size()<<"   "<<sum[ver[1][0]]<<"   "<<sum[ver[1][0]+n-k]<<"\n";
	for(ll i=1;i<=m;i++) cout<<ans[i]<<" "; 
	return 0;
}
