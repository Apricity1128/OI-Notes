#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
const int N=2e4+10,INF=0x3f3f3f3f3f3f3f3f,mod=1e9+7,inv2=(mod+1)/2;
const int dx[]={-1,1,0,0},dy[]={0,0,-1,1};
int n,m,k,t;
pii p[N];
set<pii> st;
int S(int x){
	return (1+x)*x%mod*inv2%mod;
}
bool vaild(int x,int y){return x>=1&&x<=n&&y>=1&&y<=m;}
bool corner(int x,int y){return (x==1&&y==1)||(x==1&&y==m)||(x==n&&y==1)||(x==n&&y==m);}
bool edge(int x,int y){return (x==1&&y!=1&&y!=m)||(x==n&&y!=1&&y!=m)||(y==1&&x!=1&&x!=n)||(y==m&&x!=1&&x!=n);}
int count(int x,int y){
	int res=0;
	for(int i=0;i<4;i++){
		int nx=x+dx[i],ny=y+dy[i];
		res+=vaild(nx,ny);
	}
	return res;
}
int countT(int x,int y){
	int res=0;
	for(int i=0;i<4;i++){
		int nx=x+dx[i],ny=y+dy[i];
		res+=st.count(mp(nx,ny));
	}
	return res;
}
pii q[N];
int tot,ct[5];
void solve(){
	st.clear();
	tot=0;
	memset(ct,0,sizeof(ct));
	cin>>n>>m>>k>>t;
	for(int i=1;i<=t;i++)cin>>p[i].fi>>p[i].se,st.insert(p[i]);
	if(n==1||m==1){
		ct[1]=2;
		ct[2]=max(0ll,max(n,m)-2);
	}else{
		ct[2]=4;
		ct[3]=n+n+m+m-8;
		ct[4]=n*m%mod-ct[2]-ct[3];
	}
	for(int i=1;i<=t;i++){
		ct[count(p[i].fi,p[i].se)]--;
		for(int j=0;j<4;j++){
			int nx=p[i].fi+dx[j],ny=p[i].se+dy[j];
			if(!vaild(nx,ny)||st.count(mp(nx,ny))==1)continue;
			q[++tot]=mp(nx,ny);
		}
	}
	sort(q+1,q+1+tot);
	tot=unique(q+1,q+1+tot)-q-1;
	int ans=0;
	if(k==2){
		for(int i=1;i<=tot;i++){
			ct[count(q[i].fi,q[i].se)]--;
			int tt=ans;
			ans=(ans+n*m%mod-t-count(q[i].fi,q[i].se)+countT(q[i].fi,q[i].se)-1)%mod;
		}
		for(int i=1;i<=4;i++){
			ans=(ans+ct[i]*(n*m%mod-t-i-1)%mod)%mod;
		}
		ans=(ans*inv2)%mod;
		cout<<ans<<'\n';
	}else{
		cout<<"Do you play Genshin Impact?"<<'\n';
	}
}
signed main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}
/*
1
2 4 2 4
1 1
1 3
2 1
2 4
*/
