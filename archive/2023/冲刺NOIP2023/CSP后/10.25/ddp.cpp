#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
const int inf=1e18;
struct M{
	int mat[4][4];
	M(){for(int i=0;i<=3;i++)for(int j=0;j<=3;j++) mat[i][j]=-inf;}
	int * operator [] (const int i) {
		return mat[i];	
	}
	M operator * (const M B) {
		M C;
		for(int i=0;i<=3;i++) {
			for(int j=0;j<=3;j++) {
				for(int k=0;k<=3;k++) {
					C[i][j]=max(C[i][j],mat[i][k]+B.mat[k][j]);
				}
			}
		}
		return C;
	}
}; 
const int N=5e4+55;
int a[N];
struct SEG{
	M tree[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	void push_up(int p) {
		tree[p]=tree[ls(p)]*tree[rs(p)];
		return ;
	}
	void build(int p,int l,int r) {
		if(l==r) {
			for(int i=0;i<=3;i++) tree[p][i][0]=0;
			tree[p][0][1]=tree[p][1][2]=tree[p][2][3]=a[l];
			query(p);
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
		return ;
	}
	void update(int p,int l,int r,int x,int k) {
		if(l==r) {
			tree[p][0][1]=tree[p][1][2]=tree[p][2][3]=k;
			return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
		return ;
	}
	int query() {
		int ans=-inf;
		for(int i=0;i<=3;i++) {
			ans=max(ans,tree[1][i][i]);
		}
		return ans;
	}
}t;
void fil() {
	freopen("poster.in","r",stdin);
	freopen("poster.out","w",stdout);
}
signed main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	t.build(1,1,n);
	printf("%lld\n",t.query());
	int q=read();
	for(int i=1;i<=q;i++) {
		int x=read(),k=read();
		t.update(1,1,n,x,k);
		printf("%lld\n",t.query());	
	}
	return 0;
}
