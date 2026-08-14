#include<iostream>
#include<cstdio>
#include<queue>
#include<map>
#include<algorithm>
#include<cstring>
#define ll long long
using namespace std;
const int N=1e6+10;
struct node{
	ll from,Next,ver,edge;
	bool operator <(const node &x) const{
		return edge<x.edge;
	}
}e[2][N*2];
ll tot[2],Head[2][N*2],cnt,ans;
ll minn[N],vis[N],f[N],fa[N][30],fm[N][30],sm[N][30],d[N],mul[30];
ll n,m,x,y,z;
ll dis[N];
void add(ll x,ll y,ll z,ll k){
	e[k][++tot[k]].ver=y,e[k][tot[k]].edge=z,e[k][tot[k]].from=x;
	e[k][tot[k]].Next=Head[k][x],Head[k][x]=tot[k];
}
inline ll findf(ll x){
	if(f[x]==x) return x;
	else return f[x]=findf(f[x]);
}
void build(ll now,ll f){
	for(int i=Head[1][now];i;i=e[1][i].Next){
		ll l=e[1][i].ver;
		if(l==f) continue;
		d[l]=d[now]+1;
		/*sm[l][0]=*/fm[l][0]=e[1][i].edge;
		fa[l][0]=now;
		build(l,now);
	}
}
bool cmp(ll x,ll y){
	return x>y;
}
ll cal(ll x1,ll x2,ll x3,ll x4){
	ll a[6]={0};
	a[1]=x1,a[2]=x2,a[3]=x3,a[4]=x4;
	sort(a+1,a+5,cmp);
	for(int i=2;i<=4;i++){
		if(a[i]!=a[i-1]){
			return a[i];
		}
	}
	return -1;
}
ll lca(ll x,ll y){
	if(d[x]<d[y]) swap(x,y);
	for(int i=21;i>=0;i--){
		if(d[fa[x][i]]>=d[y]){
			x=fa[x][i];
		} 
	}
	if(x==y) return x;
	for(int i=21;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
ll query(ll x,ll y,ll val){
	ll res=0;
	for(int i=21;i>=0;i--){
		if(d[fa[x][i]]>=d[y]){
			if(val!=fm[x][i]) res=max(res,fm[x][i]);
			else res=max(res,sm[x][i]);
			x=fa[x][i];
		}
	}
	return res;
}
int main(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) f[i]=i;
	for(int i=1;i<=m;i++){
		cin>>x>>y>>z; 
		add(x,y,z,0);
		add(y,x,z,0);
	}
	sort(e[0]+1,e[0]+m*2+1);

	for(int i=1;i<=m*2;i++){
		ll fx=findf(e[0][i].from),fy=findf(e[0][i].ver);
		if(fx==fy) continue;
		cnt++;
		f[fx]=fy;
		add(e[0][i].from,e[0][i].ver,e[0][i].edge,1);
		add(e[0][i].ver,e[0][i].from,e[0][i].edge,1);
		ans+=e[0][i].edge;
		dis[i]=1;
		if(i%2==1) dis[i+1]=1;
		else dis[i-1]=1;
		if(cnt==n-1) break;
	}
	
	
	d[1]=1;
	fa[1][0]=0;
	build(1,0);
	for(int j=1;j<=21;j++){
		for(int i=1;i<=n;i++){
			fm[i][j]=max(fm[i][j-1],fm[fa[i][j-1]][j-1]);
			sm[i][j]=cal(fm[i][j-1],fm[fa[i][j-1]][j-1],sm[i][j-1],sm[fa[i][j-1]][j-1]);
			fa[i][j]=fa[fa[i][j-1]][j-1];
		}
	}
//	cout<<ans<<"\n";
	ll minn=1e18;
	for(int i=1;i<=m*2;i++){
		if(dis[i]) continue;
		ll u=e[0][i].from,v=e[0][i].ver;
		if(u==v) continue;
//		cout<<u<<" "<<v<<"\n"; 
		dis[i]=1;
		if(i%2==1) dis[i+1]=1;
		else dis[i-1]=1;
		ll Lca=lca(u,v);
//		cout<<"f s:"<<firm<<" "<<secm<<"\n";
		ll a=query(u,Lca,e[0][i].edge),b=query(v,Lca,e[0][i].edge);
		if(max(a,b)>=0){
			minn=min(minn,ans-max(a,b)+e[0][i].edge);
		}
		
	}
	cout<<minn<<"\n";
	return 0;
}

/*
5 6
1 2 1 
1 3 2 
2 4 3 
3 5 4 
3 4 3 
4 5 6 
*/

