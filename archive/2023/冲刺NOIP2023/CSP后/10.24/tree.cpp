#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
int dep[N];
dep[0]=-1;
int res=0;
void dfs0(int x,int fa) {
	dep[x]=dep[fa]+1;
	f[x]=fa;
	if(s[x].size()==1&&x!=1) leaf[x]=1; 
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,z=s[x][i].w;
		if(y==fa) continue;
		w[y]=z;
		dfs0(y,x); 
	}
}

void dfs(int x,int fa) {
	for(int i=0;i<s[x].size();i++) {		
		int y=s[x][i];
		if(y==fa) continue;
		dfs(y,x);
		imp[x]+=imp[y];
	}
}
bool cmp(node a,node b) {
	return imp[a.v]>imp[b.v];
}
void dfs2(int x,int fa) {
	sort(s[x].begin(),s[x].end(),cmp);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs2(y,x);
		if(sum[x]>=z) {
			sum[y]+=z;
			sum[x]-=z;
		}
	}
}
void dfs3(int x,int fa){
	
}
struct IMP{
	int id,int val;
};
bool cmp(IMP a,IMP b){
	return a.val<b.val;
}
int calc_min(int x,int y) {
	int ans=0x3f3f3f3f;
	while(y!=x) {
		ans=min(ans,w[y]);
		y=fa[y];
	}
	return ans;
}
bool check(int mid) {
	res=mid;
	for(int i=1;i<=n;i++) {
		if(leaf[i]) imp[i]=(mid-dep[i]+1)*calc_minn(1,n);
	}
	dfs(1,0);
	dfs2(1,0);
	
}
int main(){
	//fil();
	int T=read();
while(T--) {
	int n=read(),k=read();
	for(int i=1;i<n;i++) {
		int f=read();
		s[i+1].push_back(f);
		s[f].push_back(i+1);
	}
	for(int i=1;i<n;i++) {
		int w=read();
		s[i+1].push_back(node{fa[i],w});
		s[fa[i]].push_back(node{i+1,w});
	}
	int L=0,R=k,mid,ans=0;
	while(L<=R) {
		mid=(L+R)/2;
		if(check(mid)) {
			R=mid-1
			ans=mid;
		}else{
			L=mid+1;
		}
	}
	cout<<ans;
}
	return 0;
}

