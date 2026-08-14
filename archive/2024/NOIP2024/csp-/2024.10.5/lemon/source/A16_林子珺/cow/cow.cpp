#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
const int N=2e5+10,INF=0x3f3f3f3f3f3f3f3f,mod=1e9+7,inv2=(mod+1)/2;
int q,x[N],y[N];
int dis[N],tot;
int pos(int x){return lower_bound(dis+1,dis+1+tot,x)-dis;}
int S(int l,int r){l%=mod,r%=mod;return (l+r)%mod*((r-l+1)%mod+mod)%mod*inv2%mod;}
namespace sub1{
	int a[N];
	void solve(){
		for(int i=1;i<=q;i++){
			a[pos(x[i])]=y[i];
			int ans=0,rm=a[1];
			for(int i=2;i<=tot;i++){
				int day=min(rm,dis[i]-dis[i-1]);
				ans=(ans+S(dis[i-1],dis[i-1]+day-1))%mod;
				rm-=day;
				rm+=a[i];
			}
			ans=(ans+S(dis[tot],dis[tot]+rm-1))%mod;
			cout<<ans<<'\n';
		}
	}
}
namespace sub2{
	int a[N],day[N];
	int fa[N];
	void init(){for(int i=1;i<N;i++)fa[i]=i;}
	int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
	void solve(){
		dis[++tot]=INF;
		int ans=0;
		init();
		for(int i=1;i<=q;i++){
			int s=find(pos(x[i]));
			int rm=y[i]-a[s];
			a[s]=y[i];
			while(dis[s]+day[s]+rm-1>=dis[s+1]){
				ans=(ans+S(dis[s]+day[s],dis[s+1]-1))%mod;
				rm-=dis[s+1]-(dis[s]+day[s]-1)-1;
				day[s]=dis[s+1]-dis[s];
				fa[s]=find(s+1);
				s=fa[s];
			}
			ans=(ans+S(dis[s]+day[s],dis[s]+day[s]+rm-1))%mod;
			day[s]+=rm;
			cout<<ans<<'\n';
		}
	}
}
signed main(){
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>q;
	for(int i=1;i<=q;i++)cin>>x[i]>>y[i],dis[++tot]=x[i];
	sort(dis+1,dis+1+tot);
	tot=unique(dis+1,dis+1+tot)-dis-1;
	sub2::solve();
	return 0;
	if(q<=5000)sub1::solve();
	else sub2::solve(); 
	cout.flush();
	return 0;
}

