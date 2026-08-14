#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("contact.in","r",stdin);
	freopen("contact.out","w",stdout);
}
const int N=1e5+100;
vector<int>s[N],t[N];
int n,k;
struct node{
	int val,id;
};
node a[N];
bool cmp(node a,node b){
	return a.val>b.val;
}
int v[N];
bool cmp2(int x,int y){
	return v[x]>v[y]; //v? <or > same
}
int vis[N];
struct dsu{
	void init(){
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	void merge(int x,int y) {
		int u=find(x),v=find(y);
		if(u==v) return ;
		if(siz[u]<siz[v]) swap(u,v);
		siz[u]+=siz[v];
		f[v]=u;
	}
}d;
void dfs(int x) {
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		
	}
}
struct 
signed main(){
	fil();
	n=read(),k=read();
	for(int i=1;i<=n;i++) a[i].val=read(),a[i].id=i,v[i]=a[i].val;
	for(int i=1;i<=k;i++) {
		int slen=read();  
		for(int j=1;j<=slen;j++) {
			int x=read();
			t[i].push_back(x);
			if(j>=2) d.merge(t[i][j-1],x);
		}
		sort(t[i].begin(),t[i].end(),cmp2);
		for(int j=0;j<min(slen,2);j++) {
			for(int g=0;g<slen;g++){
				e[++cnt]=E{t[i][j],t[i][g],v[t[i][j]]*v[t[i][g]]};
			}
		}
	}
	sort(e+1,e+1+cnt,cp);
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),cmp2);
		s[i].erase(unique(s[i].begin(),s[i].end()),s[i].end());
	}
	sort(a+1,a+1+n,cmp);
	int ans=0;
	for(int i=1;i<=n;i++) {
	}
	return 0;
}
//4357810612
//2116940871
//38711
//43027
