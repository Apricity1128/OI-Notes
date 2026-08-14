#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const ll mod=998244353;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("3.in","r",stdin);
	freopen("data.out","w",stdout);
}
inline ll add(ll x) {
	return x>mod?(x-mod):x;
}
struct M{
	ll a[4][4];
	M() {
		memset(a,0,sizeof a);
	}
	void clear()  {
		memset(a,0,sizeof a);
	}
	void init() {
		a[0][0]=a[1][1]=a[2][2]=a[3][3]=1;
	}
	ll * operator [] (int x) {
		return a[x];
	} 
	M operator + (M b) {
		for(int i=0;i<4;i++) {
			for(int j=0;j<4;j++) {
				b.a[i][j]=add(b.a[i][j]+a[i][j]);
			}
		}
		return b;
	}
	M operator * (M b) {
		M c;
		for(int i=0;i<4;i++) {
			for(int j=0;j<4;j++) {
				c[i][j]=add(c[i][j]+a[i][0]*b[0][j]%mod);
				c[i][j]=add(c[i][j]+a[i][1]*b[1][j]%mod);
				c[i][j]=add(c[i][j]+a[i][2]*b[2][j]%mod);
				c[i][j]=add(c[i][j]+a[i][3]*b[3][j]%mod);

			}
		}
		return c;
	} 
};
const int N=3e5+500; 
M t[N*4],tag[N*4];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid (l+r>>1)
inline void push_up(int p) {
	t[p]=t[ls(p)]+t[rs(p)];
}
inline void push_down(int p) {
	t[ls(p)]=t[ls(p)]*tag[p],t[rs(p)]=t[rs(p)]*tag[p];
	tag[ls(p)]=tag[ls(p)]*tag[p],tag[rs(p)]=tag[rs(p)]*tag[p];
	tag[p].clear();
	tag[p].init();
}
M trans[7];
int a[N],b[N],c[N];
void build(int p,int l,int r) {
	tag[p].init();
	if(l==r) {
		t[p][0][0]=a[l];
		t[p][0][1]=b[l];
		t[p][0][2]=c[l];
		t[p][0][3]=1;
		return ;
	}
	build(ls(p),l,mid);
	build(rs(p),mid+1,r);
	push_up(p);
}
void update(int p,int l,int r,int nl,int nr,int id) {
	if(nl<=l&&r<=nr) {
		t[p]=t[p]*trans[id];
		tag[p]=tag[p]*trans[id];
		return ;
	}
	push_down(p);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,id);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,id);
	push_up(p); 
}
M query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	M ans;
	push_down(p);
	if(nl<=mid) ans=ans+query(ls(p),l,mid,nl,nr);
	if(mid<nr) ans=ans+query(rs(p),mid+1,r,nl,nr);
	return ans;
}
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read(),b[i]=read(),c[i]=read();
	}
	build(1,1,n);
	for(int i=1;i<=6;i++) trans[i].init();
	trans[1][1][0]=1;
	trans[2][2][1]=1;
	trans[3][0][2]=1;
	int m=read();
	for(int i=1;i<=m;i++) {
		int op=read(),l=read(),r=read();
		if(op<=3) {
			update(1,1,n,l,r,op);
		}else if(op<=6) {
			int v=read();
			if(op==4) {
				trans[4][3][0]=1ll*v;
			}
			if(op==5) {
				trans[5][1][1]=1ll*v;
			}
			if(op==6) {
				trans[6][2][2]=0;
				trans[6][3][2]=1ll*v;
			}
			update(1,1,n,l,r,op);
		}
		else if(op==7) {
			M ans=query(1,1,n,l,r);
			printf("%lld %lld %lld\n",ans[0][0]%mod,ans[0][1]%mod,ans[0][2]%mod);
		}
	} 
	return 0;
}

