#include <bits/stdc++.h>
#define ll long long
#define int long long
using namespace std;
const int N=6e5+100,M=998244353;
int d[N],g[N];
int n,m,q;
ll qsm(ll a,ll b) {
	if(b==0) return 1;
	if(b==1) return a%M;
	ll s=qsm(a,b/2)%M;
	s=s*s%M;
	if(b%2==1) s=s*a%M;
	return s%M;
}
ll ny(ll a){
	return qsm(a,M-2)%M;
}
int g2[N],dsum[N];
vector<int>s[N];
signed main(){
	
	freopen("mod.in","r",stdin);
	freopen("mod.out","w",stdout);
	
	scanf("%lld%lld%lld",&n,&m,&q);
	for(int i=1;i<=n;i++) {
		scanf("%lld",&g[i]);
	}
	int u=0,v=0;
	for(int i=1;i<=m;i++) {
		scanf("%lld%lld",&u,&v);
		s[u].push_back(v);
		s[v].push_back(u);
		d[u]++,d[v]++;
	}
	for(int i=1;i<=n;i++) {
		dsum[g[i]]+=d[i];
	}
//	g[4159]=6;
	ll ans1=0,ans2=0;
	for(int i=1;i<=n;i++) {
		for(int j=0;j<s[i].size();j++) {
			int y=s[i][j];
			if(g[y]==g[i]) ans1+=1;
		}
		ans2=(ans2+(dsum[i]*dsum[i])%M)%M;
	}
//	cout<<ans1<<" "<<ans2<<"\n";
	cout<<(ans1*ny(2)%M-ans2%M*ny(4*m)%M+M)%M<<endl;
//	return 0;
	ll ny1=ny(2)%M,ny2=ny(4*m)%M;
	for(int i=1;i<=q;i++) {
		//pre	 O(m)
		int c,x;
		scanf("%lld%lld",&c,&x);
		g2[c]=x;
		for(int j=0;j<s[c].size();j++) {
			int v=s[c][j];
			if((g2[v]==g[c])||(!g2[v]&&g[v]==g[c])) {
				ans1-=2;
			}
			if((g2[v]==g2[c])||(!g2[v]&&g[v]==g2[c])) {
				ans1+=2;
			}
		}
		ans2-=dsum[g[c]]*dsum[g[c]];
		dsum[g[c]]-=d[c];
		ans2+=dsum[g[c]]*dsum[g[c]];
//		ans2+=d[c]*d[c];
		//
		ans2-=dsum[g2[c]]*dsum[g2[c]];
		dsum[g2[c]]+=d[c];
		ans2+=dsum[g2[c]]*dsum[g2[c]];
		printf("%lld\n",((ans1*ny1%M-ans2%M*ny2%M+M)%M));
	}	
	return 0;
}

/*
4 4 1
1 1 1 2
1 2
2 3
3 4
1 3
2 2
*/
//ans1=2,ans2=34
/*
WA:16320  408602020
AC:16374  408602402
*/
