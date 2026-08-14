#include <bits/stdc++.h>
#define int __int128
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
	freopen("tree4.in","r",stdin);
//	freopen("data.out","w",stdout);
}
const int N=1e5+500;
__int128 i28=1;
vector<int>s[N];
int f[N],vis[N];
pii tim[N];
void pre(int x,int fa) {
	f[x]=fa;
	for(int y:s[x]) {
		if(y==fa) continue;
		pre(y,x);
	}
}
int tot=0;
void dfs(int x) {
	if(vis[x]) return ;
	if(!vis[x]) vis[x]=1,tot++;
	if(x==1) return ;
	dfs(f[x]);
}
void print(int x) {
	if(x<0) putchar('-'),x=-x;
	if(x>9) print(x/10);
	putchar(x%10+'0');
}
int n,a[N],b[N],c[N];
//const int i64=((int)1<<63)-1,i46=((int)1<<64);
bool check(int M) {
	for(int i=1;i<=n;i++) {
		tim[i].se=i;
		if(c[i]>0) {
			int d0=(1-b[i]+c[i]-1)/c[i];
			d0=max(d0,(int)1);
			int t=(c[i]*d0+b[i]+c[i]*M+b[i])*(M-d0+1)/2;
			if(t<=a[i]) {
				tim[i].fi=d0-(a[i]-t);
				continue;
			} 
			int l=d0,r=M,res=0;
			while(l<=r) {
				int mid=l+r>>1;
				int t2=(i28*c[i]*mid+b[i]+c[i]*M+b[i])*(M-mid+1)/2;
//				if(t2>i64) {
//					print(t2);putchar('\n');
////					cout<<t2<<endl;
//				}
//				assert(t2<i64);
				if(t2>=a[i]) {
					res=mid;
					l=mid+1;
				}else{
					r=mid-1;
				}
			} 
			tim[i].fi=res;
		}
		else if(c[i]==0) {
			tim[i].fi=M-(a[i]+b[i]-1)/(b[i])+1;
		}else{
			int d0=(1-b[i])/c[i];
			d0=min(d0,M);
			if(d0<=M) {
				int l=1,r=M,res=0;
				while(l<=r) {
					int mid=l+r>>1;
					int t2=(c[i]*mid+b[i]+c[i]*d0+b[i])*(d0-mid+1)/2+(M-d0);
					if(mid>d0) t2=(M-mid+1);
					if(t2>=a[i]) {
						res=mid;
						l=mid+1;
					}else{
						r=mid-1;
					}
				} 
				tim[i].fi=res;
			}
		}
	}
	sort(tim+1,tim+1+n);
	tot=0;
	memset(vis,0,sizeof vis);
	for(int i=1;i<=n;i++) {
		dfs(tim[i].se);
		if(tot>tim[i].fi) {
			return 0;
		}
	}
	return 1;
}
signed main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=read(),c[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	pre(1,0);
	int l=1,r=1e9+5,res;
	while(l<=r) {
		int mid=(l+r)>>1;
		if(check(mid)) {
			res=mid;
			r=mid-1;
		}else{
			l=mid+1;
		}
	}
	long long t=res;
	cout<<t<<endl;
	return 0;
}

