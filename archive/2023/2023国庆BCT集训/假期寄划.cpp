#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("aminusb.in","r",stdin);
	freopen("aminusb.out","w",stdout);
}
const int N=3000;
vector<int>s[N],s2[N];
int n,m,k;
bool vis[N],mp[N][N];
int a[N];
void bfs(int st){
	queue<pair<int,int> >q;
	q.push(make_pair(st,0));
	memset(vis,0,sizeof vis);
	vis[st]=1;
	while(!q.empty()) {
		int u=q.front().first,step=q.front().second;q.pop();
		if(step>k) return  ;
		if(u!=st) {
			mp[u][st]=mp[st][u]=1;
		}
		for(int i=0;i<s[u].size();i++) {
			int y=s[u][i];
			if(vis[y]) continue;
			vis[y]=1;
			q.push(make_pair(y,step+1));
		}
	}
}
int d[N][3],f[N][3];
int tag[N];
signed main(){
	n=read(),m=read(),k=read()+1;
	//log_(10)n=log
	cout<<__lg(n)/__lg(10)<<endl;
	return 0;
	for(int i=1;i<n;i++) a[i+1]=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		bfs(i);
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			if(mp[i][j]) s2[i].push_back(j);
		}
	}
	for(int i=0;i<s2[1].size();i++) {
		tag[s2[1][i]]=1;
	}
	for(int i=2;i<=n;i++) {
		for(int j=0;j<s2[i].size();j++) {
			int y=s2[i][j];
			
			if(y==1||tag[y]==0) continue;
			
			for(int x=0;x<3;x++) {
				for(int y=0;y<3;y++) {
					
				}
			}
			if(tag[y]==1) {
				if(d[i]<=a[i]+a[y]) {
					g[i]=f[i];//sec-min
					f[i]=y;	
					dd[i]=max(d[i],dd[i]);
					d[i]=a[i]+a[y];
					
				}else if(a[i]+a[y]>dd[i]) {
					g[i]=y;
					dd[i]=a[i]+a[y];
				}
			}
		}
	}
	
	int ans=0;
	for(int i=2;i<=n;i++) {
		for(int j=0;j<s2[i].size();j++) {
			int y=s2[i][j]; 
			if(y==1||i==y) continue;
			if(f[y]!=f[i]&&i!=f[y]&&y!=f[i]) ans=max(ans,d[i]+d[y]);
			else {
				if(f[i]!=g[y]&&i!=g[y]&&y!=f[i]) ans=max(ans,d[i]+dd[y]);
				if(g[i]!=f[y]&&i!=f[y]&&y!=g[i]) ans=max(ans,d[y]+dd[i]);
				if(g[i]!=g[y]&&i!=g[y]&&y!=g[i]) ans=max(ans,dd[i]+dd[y]);
			}
//			cout<<ans<<endl;
		}
	}
	cout<<ans<<endl;
	return 0;
}

