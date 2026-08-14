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
const ll maxn=1e6+100;
const ll inf=0x3f3f3f3f;
const double eps=1e-9;
const ll mod=1e9+7;
inline ll rd(){ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void fill(){
	freopen("xor.in","r",stdin);
	freopen("xor.out","w",stdout);
}
ll n;
ll a[maxn],mk[100],sum[maxn];
ll tong[maxn],ans=inf;
void ask(){
	ll maxx=0;
	for(ll i=1;i<=10;i++) tong[i]=0;
	for(ll i=1;i<=n;i++) tong[mk[i]]=(tong[mk[i]]^a[i]);
	for(ll i=1;i<=n;i++) maxx=max(maxx,tong[i]);
	ans=min(ans,maxx);
} 
void dfs(ll pos,ll top){
	if(pos==n+1){
		ask();
		return;
	}
	for(ll i=1;i<=10;i++) sum[i]=0;
	for(ll i=1;i<pos;i++) sum[mk[i]]++;
	for(ll i=1;i<=top;i++){
		if(sum[i]==1){
			mk[pos]=i;
			dfs(pos+1,top);
		}
	}
	mk[pos]=top+1;
	dfs(pos+1,top+1);
}
void case1(){
	mk[1]=1;
	dfs(2,1);
	cout<<ans<<"\n";
}
void case2(){
	int s[5]={0};
	for(int i=1;i<=n;i++) s[a[i]]++;
	if(s[1]%2==0&&s[2]%2==0&&s[3]%2==0) cout<<0<<"\n";
	else if((s[2]+s[3])%2==0) cout<<1<<"\n";
	else if(s[1]+s[2]!=0) cout<<2<<"\n";
	else cout<<3<<"\n";
}
int main(){
	fill();
	n=rd();
	for(ll i=1;i<=n;i++) a[i]=rd();
	if(n<=10) return case1(),0;
	ll ma=0;
	for(int i=1;i<=n;i++) ma=max(ma,a[i]);
	if(ma<=3) case2();
	return 0;
}
