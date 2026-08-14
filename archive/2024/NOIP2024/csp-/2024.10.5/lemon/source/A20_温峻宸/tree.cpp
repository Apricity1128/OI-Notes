#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>

#include<queue>
#include<stack>
#include<map>
#include<set>
#include<deque>
#include<vector>
#include<bitset>

#include<cassert>
#include<cstdlib>
#include<complex>
#include<ctime>

#define _ putchar('\n');
#define __ putchar(' ');

#define fi first
#define se second
#define mk make_pair
#define pii pair<int,int>
#define db double
#define ll long long
#define ull unsigned long long
#define DBG printf("DBG! line:%d func:%s\n",__LINE__,__FUNCTION__);
#define CLOSE ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define infile(x)  freopen(x,"r",stdin);
#define outfile(x) freopen(x,"w",stdout);

#define cmin(i,j) (i)=min((i),(j))
#define cmax(i,j) (i)=max((i),(j))
#define f(i,j,k) for(register int i=(j),K=(k);i<=(K);i++)
#define uf(i,j,k) for(register int i=(k),J=(j);i>=(J);i--)
#define mem(t,v) memset((t),v,sizeof(t))

#define md (1000000007)
#define inf (0x3f3f3f3f)
int re(){ll x=0;bool f=0;char ch=getchar();while(ch<48||ch>57){if(ch==45)f=1;ch=getchar();}while(ch>=48&&ch<=57){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}return f?-x:x;}int nu[30];
void wr(ll x,char p=' '){register int tot=1;if(x<0)putchar('-'),x=-x;nu[1]=x%10;x=x/10;for(;x;x=x/10)nu[++tot]=x%10;for(;tot;--tot)putchar(nu[tot]+'0');putchar(p);return ;}
ll qpow(ll a,ll k) {ll s=1;for(;k;k>>=1,a=a*a%md)if(k&1)s=s*a%md;return s;}
using namespace std;
const int M=3e5,N=M+10;
int fa[N],a[N],b[N],n,m;
vector<pii>e[N];
int find(int x){
	if(x==fa[x])return x;
	return fa[x]=find(fa[x]);
}
ll kru(){
	f(i,1,n)fa[i]=i;
	ll res=0;
	f(i,1,m){
		int u=find(a[i]),v=find(b[i]);
		if(u==v)continue;
		res+=i;
		fa[u]=v;
	}
	return res;
}
bool vis[2050];ll res;
void dfs(int u){
	vis[u]=1;
	for(pii x:e[u])
		if(vis[x.fi]==0){
			res+=x.se;
			dfs(x.fi);
		}
}
ll findMST(int u){
	mem(vis,0);
	res=0;
	dfs(u);
	return res;
}

void solve(){
	n=re(),m=re();
	f(i,1,n)e[i].clear();
	f(i,1,m){
		a[i]=re(),b[i]=re();
		e[a[i]].emplace_back(b[i],i);
		e[b[i]].emplace_back(a[i],i);
	}
	ll now=kru();
	// cerr<<now<<endl;

	f(i,1,n)putchar((now==findMST(i))+'0');puts("");
}
int main(){
	infile("tree.in");
	outfile("tree.out");
	int t=re();
	while(t--)solve();
	return 0;
}
