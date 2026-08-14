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
	freopen("capital.in","r",stdin);
	freopen("capital.out","w",stdout);
}
const int N=1e6+10;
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
int work(int rt){
	for(int i=1;i<=n;i++) dis[i]==0;
	dfs1(rt,0);
	int l=1,r=n,res=-1;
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
int main(){
	n=read(),k=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		cout<<work(i)<<" ";
	}
	return 0;
}

