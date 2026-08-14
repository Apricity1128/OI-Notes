#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+5;
vector<pii>s[N];const int mod=1e9+7;
int f[N][2],g[N],ans[N];

void dfs1(int x,int fa){
    f[x][1]=-1e9;
    for(int i=0;i<s[x].size();i++) {
    	int y=s[x][i].fi,w=s[x][i].se;
    	if(y==fa) continue;
    	dfs1(y,x);
    	if(f[x][0]<f[y][0]+w)f[x][1]=f[x][0],f[x][0]=f[y][0]+w;
    	else if(f[x][1]<f[y][0]+w) f[x][1]=f[y][0]+w;
	}
}
void dfs2(int x,int fa){
    ans[x]=max(f[x][0],g[x]);
    for(int i=0;i<s[x].size();i++) {
    	int y=s[x][i].fi,w=s[x][i].se;
    	if(y==fa) continue;
    	g[y]=max(g[x],f[x][f[y][0]+w==f[x][0]])+w;    	
    	dfs2(y,x);
	}
}
signed main(){
    freopen("travel.in","r",stdin);
    freopen("travel.out","w",stdout);
    int n=read(); 
    for(int i=1;i<n;i++){
    	int u=read(),v=read(),w=read();
        s[u].push_back({v,w}); s[v].push_back({u,w});
    }
    dfs1(1,0);dfs2(1,0);
    sort(ans+1,ans+1+n);
    int res=0;
    for(int i=1;i<=n;i++) res=(res+ans[i]%mod*(n-i))%mod;
    cout<<res*2%mod<<endl;

    return 0;
}
