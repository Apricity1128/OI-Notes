#include <bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii pair<int,int>
using namespace std;
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return tag*h;
}
const int N=3e3+500;
vector<pii>s[N];
int d[N],inq[N],cnt[N]; 
void work() {
	int n=read(),m=read();
	for(int i=1;i<=n;i++) s[i].clear(),d[i]=1e15,inq[i]=cnt[i]=0;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		if(w>=0) s[u].push_back(pii{v,w}),s[v].push_back(pii{u,w});
		else s[u].push_back(pii{v,w});
	}
//	memset(d,0x3f,sizeof d);
	queue<int>q;
	q.push(1);d[1]=0,inq[1]=1;
	while(!q.empty()) {
		int x=q.front();q.pop();inq[x]=0;

		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].fi,w=s[x][i].se;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;
				if(!inq[y]){
					q.push(y),inq[y]=1;
							cnt[y]++;
		if(cnt[y]>=n) {
			return puts("YES"),void();
		}	
				} 
			}
		}
	}
	return puts("NO"),void();
}
signed main() {
//	fil();
	int T=read();while(T--) work();	
	return 0;
}
