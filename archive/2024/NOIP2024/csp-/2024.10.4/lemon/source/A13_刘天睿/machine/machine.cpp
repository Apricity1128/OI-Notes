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
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
}
const int N=5e5+500;
int a[N],n;
struct dsu{
	int f[N],siz[N],r[N],l[N];
	void init() {
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=0,r[i]=i,l[i]=i;
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	int merge(int u,int v) {
		int x=find(u),y=find(v);
		if(x==y) return r[x];
		if(siz[x]>siz[y]) swap(x,y);
		f[x]=y;
		r[y]=max(r[y],r[x]);
		l[y]=min(l[x],l[y]);
		siz[y]+=siz[x];
		return r[y];
	}
}d;
int q;
struct sgt{
	int t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	void push_up(int p) {
		t[p]=min(t[ls(p)],t[rs(p)]);
	}
	void upd(int p,int l,int r,int x,int k) {
		if(l==r) {
			t[p]=min(t[p],k);
			return ;
		}
		if(x<=mid) upd(ls(p),l,mid,x,k);
		else upd(rs(p),mid+1,r,x,k);
		push_up(p);
	}
	int qry(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p];
		}
		int ans=1e9;
		if(nl<=mid) ans=min(ans,qry(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=min(ans,qry(rs(p),mid+1,r,nl,nr));
		return ans; 
	}
}t;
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
//					puts("0");
				}else {
					int l=x,r=x;
					for(int j=x-1;j>=1;j--) {
						if(a[j]==1) {
							l=j;
						}
						if(a[j]==0) {
							break;
						}
					}
					for(int j=x+1;j<=n;j++) {
						if(a[j]==1) {
							r=j;
						}
						if(a[j]==0) {
							break;
						}
					}
					cout<<x<<" "<<l<<" "<<r<<endl;
					continue;
					int tag=0;
					for(int j=0;j<v.size();j++) {
						int nl=v[j].fi,nr=v[j].se;
						if(l<=nl&&nr<=r) {
//							if((s[r]-s[l-1])==r-l) {
								tag=1;
								break;
//							}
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
	memset(t.t,0x3f,sizeof t.t);
	d.init();	
	for(int i=1;i<=q;i++) {
		int op=read();
			if(op==0) {
				int l=read(),r=read(),x=read();
				if(x==0) {
					if(l==r) {
						d.siz[l]=1;
						if(d.siz[r+1]) d.merge(r,r+1);
					if(d.siz[l-1] ) d.merge(l,l-1);
						continue;
					}
					for(int i=l;i+1<=r;) {
						if(d.siz[i]==0) d.siz[i]=1;
						if(d.siz[i+1]==0) d.siz[i+1]=1;
						i=d.merge(i,i+1);
					}
					if(d.siz[r+1]) d.merge(r,r+1);
					if(d.siz[l-1] ) d.merge(l,l-1);
				}else{
					t.upd(1,1,n,l,r);
				}
			} else{
				int x=read();
				int anc=d.find(x);
				if(d.siz[anc]!=0) {
					puts("0");continue;
					continue;
				}
				int l,r;
				if(x-1>0) {
					if(d.siz[d.find(x-1)])l=d.l[d.find(x-1)];
					else l=x;
				}else{
					l=1;
				}
				if(x<n) {
					if(d.siz[d.find(x+1)]) r=d.r[d.find(x+1)];
					else r=x;
				} else{
					r=n;
				}
				if(t.qry(1,1,n,l,x)<=r) {
					puts("1");
				}else{
					puts("?");
				}
			}	
	}
	return 0;
}

