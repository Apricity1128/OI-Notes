#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=4e5+5545;
int f[N];
int find(int x) {
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
void merge(int u,int v) {
	int x=find(u),y=find(v);
	if(x==y) return ;
	f[x]=y;
	return ;
}
vector<int>ss[N];
int du[N],dp1[N];
int n;
int a[N];
bool vis[N];
void popsort() {
	vis[find(1)]=1;
	memset(dp1,-0x3f,sizeof dp1);
	queue<int>q;
	for(int i=1;i<=n;i++) {
		if(a[find(i)]<a[1]) continue;
		for(int j=0;j<ss[i].size();j++) {
			if(a[ss[i][j]]<a[1]) continue;
			du[ss[i][j]]++;
		}
	}
	for(int i=1;i<=n;i++) {
		if(find(i)!=i) continue;
		if(du[i]==0) q.push(i);
	}
	dp1[find(1)]=1;
//	q.push(find(1));
	while(!q.empty()) {
		int x=q.front();q.pop();
		for(auto y:ss[x]) {
			
//db			printf("%d -> %d\n",x,y);
		
				if(vis[x]) {
					if(dp1[x]+1>dp1[y]) {	
				
				dp1[y]=dp1[x]+1;}vis[y]=1;
			}
			du[y]--;
			if(du[y]==0) q.push(y);
		}
	}
	cout<<max(0,dp1[find(n)])<<endl;
}
int m;
vector<int>s[N];
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read(),f[i]=i;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		if(min(a[v],a[u])<a[1]) continue;
		if(a[v]>=a[1]) s[u].push_back(v);
		if(a[u]>=a[1]) s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		for(int j=0;j<s[i].size();j++) {
			int y=s[i][j];
			if(a[y]==a[i]) {
				merge(i,y);
			}
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=0;j<s[i].size();j++) {
			s[i][j]=find(s[i][j]);
		}
	}
	for(int i=1;i<=n;i++) {
		if(find(i)!=i) {
			s[find(i)].insert(s[find(i)].end(),s[i].begin(),s[i].end());
		}
	}
	for(int i=1;i<=n;i++) {
		if(find(i)!=i) continue;
			sort(s[i].begin(),s[i].end());
			s[i].erase(unique(s[i].begin(),s[i].end()),s[i].end());
	}
	for(int i=1;i<=n;i++) {
		if(find(i)!=i) continue;
		for(int j=0;j<s[i].size();j++) {
			int y=s[i][j];
			if(a[y]>a[i]) ss[i].push_back(y);
		}
	}
	for(int i=1;i<=n;i++) {
		if(find(i)!=i) continue;
		sort(ss[i].begin(),ss[i].end());
		ss[i].erase(unique(ss[i].begin(),ss[i].end()),ss[i].end()); 
	}
	
	popsort();
	//fil();
	return 0;
}

