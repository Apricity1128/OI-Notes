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
int tot,tail;
const int N=2e6+500;
int ins[N],dfn[N],low[N],id[N];
int a[N],b[N];
int st[N];
vector<int>vec[N],s[N];
void tarjan(int x) {
	st[++tail]=(x);
	ins[x]=1;
	dfn[x]=low[x]=++tot;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(!dfn[y]) {
			tarjan(y);
			low[x]=min(low[x],low[y]);
		}else if(ins[y]) {
			low[x]=min(low[x],dfn[y]);
		}
	}
	if(low[x]==dfn[x]) {
		++tot;
		while(1) {
			int tmp=st[tail];tail--;
			ins[tmp]=0;id[tmp]=tot;
			b[tot]+=a[tmp];vec[tot].push_back(tmp);
			if(tmp==x) break;
		}
	}
}
#define reaD read
int dp[N];
signed main(){
	//fil();
	int n=reaD(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		if(u==v) continue;
		s[u].push_back(v);
	}
	for(int i=1;i<=n;i++) if(!dfn[i]) tarjan(i);
	for(int i=tot;i>=1;i--) {
		for(int x:vec[i]) {
			for(int y:s[x]) {
				if(id[y]!=i) dp[id[y]]=max(dp[id[y]],dp[i]+b[i]);
			}
		}
	}
	int ans=0;
	for(int i=1;i<=tot;i++) {
		ans=max(ans,dp[i]+b[i]);
	}
	cout<<ans<<"\n";
	return 0;
}
