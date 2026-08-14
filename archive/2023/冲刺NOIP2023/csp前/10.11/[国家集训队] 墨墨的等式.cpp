#include <bits/stdc++.h>
#define ll long long
using namespace std;
ll read(){
	char c=getchar();ll h=0,tag=1ll;
	while(!isdigit(c)) tag=(c=='-'?-1ll:1ll),c=getchar();
	while(isdigit(c)) h=(h<<1ll)+(h<<3ll)+(c^48),c=getchar();
	return h*tag;
}
const int N=4e6+500,M=N*2;
int head[N],nxt[M],to[M];
ll bq[M],cnt=1;
void add(int x,int y,int z){
	to[++cnt]=y;
	bq[cnt]=z;
	nxt[cnt]=head[x];
	head[x]=cnt;
}
struct node{
	ll v,w;
	bool operator < (node a) const{
		return w>a.w;
	}
};
priority_queue<node>q;
int vis[N];
ll d[N],a[N];
void dij(){
	memset(d,0x3f,sizeof d);
	q.push(node{0,0});
	d[0]=0;
	while(!q.empty()) {
		node x=q.top();q.pop();
		int u=x.v;
		if(vis[u]) continue;
		for(int i=head[u];i;i=nxt[i]) {
			ll v=to[i],w=bq[i];
			if(d[v]>d[u]+w) {
				d[v]=d[u]+w;
				q.push(node{v,d[v]});		
				if(vis[v]) continue
				vis[u]=1;

			}			
		}
	}	
}
ll calc(ll l) {
	ll ans=0;
	for(int i=0;i<a[1];i++) {
		if(d[i]<=l) ans+=(l-d[i])/a[1]+1ll;
	}
	return ans;
}
int main(){
	int n=read();
	ll l=read(),r=read();
	for(int i=1;i<=n;i++) {
		a[i]=read(); 
		if(a[i]==1) {
			cout<<r-l+1;
			return 0;
		}
	}
	for(int i=2;i<=n;i++) {
		for(int j=0;j<a[1];j++) add(j,(j+a[i])%a[1],a[i]);
	}
	dij();	
	ll ans=calc(r)-calc(l-1);
	cout<<ans<<endl;
	return 0;
}
