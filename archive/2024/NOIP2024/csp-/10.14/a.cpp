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
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
int huan;
const int N=1e5+5;
vector<int>vec,s[N],g[N];
int cnt[N],dep[N],vis[N],vis2[N],cnt2[N],deg[N],a[N];
void dfs(int x,int rt,int fa) {
	dep[x]=dep[fa]+1;
	vec.push_back(x);
	cnt[dep[x]]++;
	vis2[x]=1;
	if(!vis[x]) huan++;
	for(int y:g[x]) {
		if(y==rt) continue;
		dfs(y,rt,x);
	}
}
void work() {
	int n=read();
	for(int i=1;i<=n;i++) s[i].clear(),g[i].clear(),vis[i]=vis2[i]=dep[i]=cnt[i]=cnt2[i]=deg[i]=0;
	vec.clear();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		s[i].push_back(a[i]);
		g[a[i]].push_back(i);
		deg[a[i]]++; 
	}
	queue<int>q;
	for(int i=1;i<=n;i++) {
		if(deg[i]==0) q.push(i);
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		vis[x]=1;
		for(int y:s[x]) {
			deg[y]--;if(deg[y]==0) q.push(y); 
		}
	}
	int ans=(n*(n-1)/2);
	for(int i=1;i<=n;i++) {
		if(!vis[i]) {
			if(!vis2[i]) {
				huan=0;
				dfs(i,i,0);
				for(int j=1;j<=n;j++) {
					if(cnt[j]==0) break;
					cnt2[j%huan]+=cnt[j];cnt[j]=0;
				}
				for(int j=0;j<huan;j++) {
					ans-=(cnt2[j]*(cnt2[j]-1)/2);
					cnt2[j]=0;
				}
			}
		}
	}
	cout<<ans<<endl;
}
signed main(){
	fil();
	int T=read();while(T--) work();
	return 0;
}

