#include <bits/stdc++.h>
#define int long long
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
	freopen("star.in","r",stdin);
	freopen("star.out","w",stdout);
}
const int N=1e5+500;
int dep[N],siz[N],f[N],son[N],top[N];
vector<int>s[N];int n;int a[N];
void dfs1(int x,int fa) {
	f[x]=fa;dep[x]=dep[fa]+1;
	siz[x]=1;int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
	}
}
void dfs2(int x,int topf) {
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int lca(int u,int v) {
	while(top[u]!=top[v]) {
		if(dep[top[u]]<dep[top[v]]) swap(u,v);
		u=f[top[u]];
	}
	if(dep[u]>dep[v]) swap(u,v);return u;
}
int q;
namespace sub1{
	void work() {
		for(int i=1;i<=q;i++) {
			int op=read();
			if(op==1) {
				int l=read(),r=read(),k=read();
				for(int j=l;j<=r;j++) a[j]+=k;
			}else if(op==2) {
				int d=read(),k=read();
				for(int j=1;j<=n;j++) {
					if(d%j==0) a[j]+=k;
				}
				
			}else if(op==3) {
				int d=read(),k=read();
				for(int j=1;j<=n;j++) {
					if(j%d==0) a[j]+=k;
				}
			}else {
				int u=read(),v=read();
				if(u==v) {
					cout<<a[u]<<"\n";continue;
				}
				int l=lca(u,v);
//				cout<<"lca:"<<l<<"\n";
				int ans=0;
				while(u!=l) ans+=a[u],u=f[u];
				while(v!=l) ans+=a[v],v=f[v];
				ans+=a[l];
				cout<<ans<<"\n";
			}
		}
	}
}
namespace sub2{
	int c[N],b[N],cf[N];
	void cg() {
		for(int i=1;i<=n;i++) {
			for(int j=1;i*j<=n;j++) {
				a[i*j]+=c[i];a[i]+=b[i*j];
			}
		}
		for(int i=1;i<=n;i++) cf[i]=cf[i-1]+cf[i],a[i]+=cf[i];
		for(int i=1;i<=n;i++) cf[i]=b[i]=c[i]=0;
	}
	struct node{
		int op,o1,o2,o3;
	};
	vector<node>qq;
	void work() {
		int B=500;int cnt=0;
		for(int i=1;i<=q;i++) {
			cnt++;
			if(cnt>=B) cg(),cnt=0,qq.clear();
			int op=read();
			if(op==1) {
				int l=read(),r=read(),k=read();
				cf[l]+=k,cf[r+1]-=k;
				qq.push_back(node{op,l,r,k});
			}else if(op==2) {
				int d=read(),k=read();
				b[d]+=k;qq.push_back(node{op,d,k,0});
			}else if(op==3) {
				int d=read(),k=read();
				c[d]+=k;qq.push_back(node{op,d,k,0});
			}else {
				int u=read(),v=read();
				int ans=a[u];
				for(auto tmp:qq) {
					int op=tmp.op;
					if(op==1) {
						int l=tmp.o1,r=tmp.o2,k=tmp.o3;
						if(l<=u&&u<=r) ans+=k; 
					}
					else if(op==2) {
						int d=tmp.o1,k=tmp.o2;
						if(d%u==0) ans+=k;
					}else if(op==3) {
						int d=tmp.o1,k=tmp.o2;
						if(u%d==0) ans+=k;
					}
				}
				cout<<ans<<"\n";
			} 
		}
	}
}
signed main(){
	fil();
	n=read(),q=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	dfs1(1,0);dfs2(1,1);
	if(n<=5000&&q<=5000) sub1::work();
	sub2::work();
	return 0;
}

