#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define ull unsigned long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("color.in","r",stdin);
	freopen("color.out","w",stdout);
}
int n,m;
namespace sub1{
	const int N=1e3+500;
	struct fenwick{
		int t[N];
		#define lowbit(x) (x&-x)
		void update(int x,int k) {
			while(x<=n) {
				t[x]+=k; x+=lowbit(x); 
			}
		}
		int query(int x) {
			int ans=0;
			while(x) {
				ans+=t[x],x-=lowbit(x);
			}
			return ans;
		}
	}t[N];
	bitset<40110>a[N];
	int tmp[N];
	ull res[N];
	void work() {
		for(int q=1;q<=n;q++) {
			int op=read(),l=read(),r=read();
			if(op==1) {
				int x=read();
				for(int j=l;j<=r;j++) {
					if(a[x][j]==0) {
						t[j].update(x,1);a[x][j]=1;
					}
				}
			}
			if(op==2) {
				int x=read();
				for(int j=l;j<=r;j++) {
					if(a[x][j]==1) {
						t[j].update(x,-1);a[x][j]=0;
					}
				}
			}
			if(op==3) {
				ull v;
//				scanf("%llx",&v);
				cin>>v;
				int minn=n+1;
				for(int j=l;j<=r;j++) {
					int x=0,res=0;
					for(int i=10;i>=0;i--) {
						if(x+(1<<i)>n) continue;
						if(res+t[j].t[x+(1<<i)]==x+(1<<i)) {
							res+=t[j].t[x+(1<<i)],x+=(1<<i);
						}
					}
					tmp[j]=x;
					minn=min(minn,x);
				}
				for(int j=l;j<=r;j++) {
					if(tmp[j]==minn) res[j]+=v;
				}
			}
			if(op==4) {
				ull ans=0;
				for(int j=l;j<=r;j++) ans+=res[j];
				cout<<ans<<"\n"; 
			}
		}
	}
}
namespace sub2{
//	struct sgt{
//		int t[N*4],v[N*4],siz[N*4];
//		#define ls(x) (x<<1)
//		#define rs(x) (x<<1|1)
//		#define mid (l+r>>1)
//		void push_up(int p) {
//			t[p]=min(t[ls(p)],t[rs(p)]);
//			if(t[p]==t[ls(p)]) siz[p]+=siz[ls(p)];
//			if(t[p]==t[rs(p)]) siz[p]+=siz[rs(p)];
//			v[p]=v[ls(p)]+v[rs(p)];
//		}
//		void push_down(int p,int l,int r) {
//			tag[ls(p)]+=
//		}
//	};
}
int main() {
	fil();
	n=read(),m=read();
	if(n<=4*1e4) sub1::work();
	return 0;
}

