#include <bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("machine6.in","r",stdin);
	freopen("machine.out","w",stdout);
}
const int N=5e5+500;
int a[N],n;
struct dsu{
	int f[N],siz[N],r[N],l[N];
	void init() {
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1,r[i]=i,l[i]=i;
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	void merge(int u,int v) {
		int x=find(u),y=find(v);
		if(x==y) return ;
		if(siz[x]>siz[y]) swap(x,y);
		f[x]=y;
		r[y]=max(r[y],r[x]);
		l[y]=min(l[x],l[y]);
		siz[y]+=siz[x];
		return ;
	}
}d;
int q;
namespace sub1{
	int s[N];vector<pii>v;
	void work() {
		for(int i=1;i<=q;i++) {
			int op=read();
			if(op==0) {
				int l=read(),r=read(),x=read();
				if(x==0) {
					for(int j=l;j<=r;j++) a[j]=1;
					for(int j=1;j<=n;j++) s[j]=s[j-1]+a[j];
				}else{
					v.push_back(pii(l,r));
				}
			} else{
				int x=read();
				if(a[x]==1) {
					puts("0");
				}else {
					int tag=0;
					for(int j=0;j<v.size();j++) {
						int l=v[j].fi,r=v[j].se;
						if(l<=x&&x<=r) {
							if((s[r]-s[l-1])==r-l) {
								tag=1;
								break;
							}
						}
						
					}
					if(tag==1) {
						puts("1");
					}else{
						puts("?");
					}
				}
			}
		}
	}
}
int main() {
	fil();
	n=read(),q=read();
	sub1::work();
//	for(int i=1;i<=q;i++) {
//		int op=read();
//			if(op==0) {
//				int l=read(),r=read(),x=read();
//				if(x==0) {
//					
//				}
//			} else{
//				
//			}	
//	}
	return 0;
}

