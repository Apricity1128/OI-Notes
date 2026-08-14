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
const ll maxn=2e6+100;
const ll inf=0x3f3f3f3f3f3f3f3f;
const double eps=1e-9;
const ll mod=1e9+7;
inline ll rd(){ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void fill(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
}
ll n;
ll a[maxn],b[maxn],c[maxn];
ll ans;
int main(){
	fill(); 
	n=rd();
	for(ll i=1;i<=n;i++) a[i]=rd();
	c[n+1]=inf;
	// case1 
	for(ll i=1;i<=n;i++) b[i]=a[i]+i;
	for(ll i=n;i>=1;i--) c[i]=min(c[i+1],b[i]);
	for(ll i=1;i<=n;i++) ans=max(ans,b[i]-c[i]-1);
	//case2
	for(ll i=1;i<=n;i++) b[i]=i-a[i];
	for(ll i=n;i>=1;i--) c[i]=min(c[i+1],b[i]);
	for(ll i=1;i<=n;i++) ans=max(ans,b[i]-c[i]-1);
	
	cout<<ans<<"\n";
	return 0;
}
