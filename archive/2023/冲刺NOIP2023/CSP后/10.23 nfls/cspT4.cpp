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
}const int N=1e5+500;

#define db double 
struct node{
	int a,b,c,tim;
}tr[N];
int f[N],dep[N],vis[N];
vector<int>s[N];
void dfs0(int x,int fa) {
	f[x]=fa;
	dep[x]=dep[fa]+1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs0(y,x);
	}
	return ;
}
int cnt;
void dfs(int x) {
	if(vis[x]) {
		return ;
	}
	dfs(f[x]);
	vis[x]=++cnt;
}
struct tree{
	int id,val;
}t[N];
bool cmp(tree a,tree b){
	return a.val<b.val;
}
int n;
int calc(int id,int l,int r) {
	return (r+l)*(r-l+1)/2*tr[id].c+tr[id].b*(r-l+1);
}
bool check(int mid){
	for(int i=1;i<=n;i++) {
		int guaidian=floor((db)(1.00-tr[i].b)/(db)(tr[i].c));
		int l=0,r=1e9,mid,ans=0;
		while(l<=r) {
			mid=(l+r)/2;
			if(mid<=guiadian) {
				
			}else if(mid>guaidian) {
				
			} 
		}
		calc(i);
		tr[i].tim=mid-((db)(tr[i].a)/(db)(tr[i].b))+1;
		t[i]=tree{i,tr[i].tim};
	}
	sort(t+1,t+1+n,cmp);
	cnt=1;
	for(int i=1;i<=n;i++) {
		dfs(t[i].id);
		if(vis[t[i].id]>t[i].val) {
			return 0;
		}
	}
	return 1;
}
int main(){
	n=read();
	for(int i=1;i<=n;i++) {
		tr[i].a=read(),tr[i].b=read(),tr[i].c=read();
	}
	vis[1]=1;
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs0(1,0);
	int L=0,R=1e9+100,ans=0; 
	while(L<=R) {
		int mid=(L+R)/2,c=0;
		if(check(mid)) {
			R=mid-1;
			ans=mid;
		}else{
			L=mid+1; 
		}
	}
	return 0;
}

