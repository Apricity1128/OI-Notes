#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=1e5+500;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("garakuta.in","r",stdin);
	freopen("garakuta.out","w",stdout);
}
pii line[N];
vector<int>s[N],g[N];
int tag,cnt;
int col[N];
void dfs(int x) {
	if(s[x].size()>1) {
		tag=-1;return ;
	} 
	for(int y:s[x]) {
		if(col[y]) {
			if(col[y]!=col[x]) {
				tag=-1;return ;
			}
			cnt++;
		}else{
			col[y]=(col[x]%2+1);
			dfs(y);
		}
	}
	for(int y:g[x]) {
		if(!col[y]) col[y]=(col[x]%2+1);
	}
}
int mod;
int qsm(int a,int b) {
	if(b==0) return 1%mod;
	if(b==1) return a%mod;
	int s=qsm(a,b/2)%mod;s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
int main() {
	fil();
	int n=read(),m=read();mod=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();line[i]=pii(u,v);
	}
	int ans=0;
	for(int i=0;i<(1<<m);i++) {
		for(int j=1;j<=n;j++) s[j].clear(),col[j]=0,g[j].clear();
		cnt=0,tag=0;
		for(int j=0;j<m;j++) {
			if((i&(1<<j))) {
				s[line[j+1].fi].push_back(line[j+1].se);
				g[line[j+1].se].push_back(line[j+1].fi);
			}
		}
		for(int j=1;j<=n;j++) {
			if(s[j].size()>0)if(!col[j]) col[j]=1,dfs(j);
		}
		if(tag==-1) continue;
		if(cnt==0) continue;
		ans=(ans+qsm(2,cnt)%mod)%mod;
	}
	cout<<ans<<endl; 
	return 0;
}

