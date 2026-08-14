#include <bits/stdc++.h>
#define ll long long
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
#define ui unsigned int
ui ss;

inline ui get(ui x) {
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	return ss = x; 
}
const int N=5e5+500;
int dep[N],dbot[N],son[N],top[N];
vector<int>s[N];
void dfs(int x,int fa) {
	dbot[x]=dep[x]=dep[fa]+1;	
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		if(dbot[y]>dbot[x]) {
			dbot[x]=dbot[y];
			son[x]=y;
		}
	}
}
int f[N][22];
vector<int>up[N],down[N];
void dfs2(int x,int topf) {
	top[x]=topf;
	if(x==topf) {
		for(int i=1,u=f[x][0];i<=dbot[x]-dep[x];i++) {
			up[x].push_back(u),u=f[u][0];
		}
		for(int i=1,u=son[x];i<=dbot[x]-dep[x];i++) {
			down[x].push_back(u),u=son[u];
		}
	}
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {
		if(y==f[x][0]||y==son[x]) continue;
		dfs2(y,y);
	}
}

int main(){
//	fil();
	int n=read(),q=read();
	cin>>ss;
	int rt=0;
	for(int i=1;i<=n;i++) {
		f[i][0]=read();
		if(f[i][0]==0) rt=i;
		else s[f[i][0]].push_back(i);
	}	
	for(int i=1;i<=20;i++) {
		for(int j=1;j<=n;j++) f[j][i]=f[f[j][i-1]][i-1];
	}
	dfs(rt,0);dfs2(rt,rt);
	int lans=0;
	ll ans=0;
	for(int i=1;i<=q;i++) {
		int x=(get(ss)^lans)%n+1;
		int k=(get(ss)^lans)%dep[x];
		if(k==0) {
			lans=x;
			ans^=(1ll*lans*i);continue;
		}
		int m=log2(k);
		int u=f[x][m];
		int _top=top[u];
		int c=dep[x]-dep[_top];
		if(dep[x]-dep[_top]==k) {
			lans=_top;
		}else if(dep[x]-dep[_top]<k) {
			lans=up[_top][k-c-1];
		}else{
			lans=down[_top][c-k-1];
		}
		ans^=(1ll*lans*i);
	}
	cout<<ans<<endl;
	return 0;
}

