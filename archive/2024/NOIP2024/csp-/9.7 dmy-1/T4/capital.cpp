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
	freopen("ex_capital4.in","r",stdin);
	freopen("capital.out","w",stdout);
}
const int N=1e5+10;
vector<int>s[N];
int f[N],dep[N],siz[N],id[N],top[N],dis[N];
int tot=0;
int n,k;
void dfs1(int x,int fa) {
	f[x]=fa,dep[x]=dep[fa]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
	}
}
void dfs2(int x,int rt,int mid) {
	if(tot>k) return ; 
	dis[x]=1;
	for(int y:s[x]) {
		if(y==f[x]) continue;
		dfs2(y,rt,mid);		
		dis[x]=max(dis[x],dis[y]+1); 
	}
	if(dis[x]==mid) {
		if(f[x]==rt) return;
		tot++,dis[x]=0;
	} 
}
bool check(int rt,int mid) {
	tot=0,dfs2(rt,rt,mid);
	return (tot<=k);	
}
int work(int rt,int l,int r){
	if(l<1) l=1;if(r>n) r=n;
	for(int i=1;i<=n;i++) dis[i]=0;
	dfs1(rt,0);
	f[rt]=rt;
	int res=-1;
	while(l<=r){
		int mid=l+r>>1;
		if(check(rt,mid)) {
			res=mid;
			r=mid-1;
		} else{
			l=mid+1;
		}
	}
	return res;
}
int ans[N];
void dfs(int x,int fa) {
	for(int y:s[x]) {
		if(y==fa) continue;
		ans[y]=work(y,ans[x]-1,ans[x]+1);
		dfs(y,x);
	}
}
int main(){
	fil();
	n=read(),k=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	memset(ans,0x3f,sizeof ans);
	ans[1]=work(1,1,n);
	dfs(1,0);
	for(int i=1;i<=n;i++) {
		cout<<ans[i]<<" ";
	}
	return 0;
}

