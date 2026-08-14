#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
}
const int N=2e5+500;
int X[N],Y[N];
struct seg{
	struct tree{
		int ls,rs,cnt,len,tag;
	}t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	void push_up(int p) {
		t[p].cnt=t[ls(p)].cnt+t[rs(p)].cnt;
	}
	void build(int p,int l,int r) {
		t[p].len=Y[r]-Y[l];
		cout<<"len:"<<l<<" "<<r<<" "<<t[p].len<<endl;
		if(l==r) {
			t[p].cnt=0;
			return ;
		}
		build(ls(p),l,mid);build(rs(p),mid+1,r);
		push_up(p);
	}
	void push_down(int p) {
		if(t[p].tag==0) return ;
		t[ls(p)].tag^=t[p].tag,t[rs(p)].tag^=t[p].tag;
		t[ls(p)].cnt=t[ls(p)].len-t[ls(p)].cnt;
		t[rs(p)].cnt=t[rs(p)].len-t[rs(p)].cnt;
	}
	void update(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			t[p].tag^=1;
			t[p].cnt=t[p].len-t[p].cnt;
			return ;
		}
		push_down(p);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
}t;
const int M=3100;
int c[M][M],sum[M][M];
pii a[N];
void work() {
	int n=read(),m=read(),c1=0,c2=0;
	memset(c,0,sizeof c);memset(sum,0,sizeof sum);
	for(int i=1;i<=m;i++) {
		int x=read(),y=read();
		c[x][y]=1;
	}
	int cnt2=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			sum[i][j]=(sum[i-1][j]^sum[i][j-1]^sum[i-1][j-1]^c[i][j]);
			cnt2+=sum[i][j];
		}
	}
	if(cnt2%2==1) {
		puts("Alice");
	} else{
		if(m%2==1) {
			puts("Alice");
		}else{
			puts("Bob");
		}
	}
//	cout<<cnt2<<endl;
//	X[++c1]=n,Y[++c2]=n+1;Y[++c2]=1;
//	sort(X+1,X+1+c1);int totx=unique(X+1,X+1+c1)-X-1;
//	sort(Y+1,Y+1+c2);int toty=unique(Y+1,Y+1+c2)-Y-1;
//	sort(a+1,a+1+m);
//	cout<<"Y:";
//	for(int i=1;i<=toty;i++) {
//		cout<<Y[i]<<" ";
//	}
//	cout<<endl;
//	int res=0,sum=0;
//	t.build(1,1,toty);
//	for(int i=1;i<=m;i++) {
//		if(a[i].fi!=a[i-1].fi) {
//			int sum=t.t[1].cnt;
//			res+=sum*(a[i].fi-a[i-1].fi);sum=0;
//		}
//		int _y=lower_bound(Y+1,Y+1+toty,a[i].se)-Y;	
//		cout<<i<<" "<<_y<<endl;
//		t.update(1,1,toty,_y,toty,1);
//	} 
//	cout<<t.t[1].cnt<<endl;
//	res+=t.t[1].cnt*(n-a[m].fi);
//	cout<<res<<endl;
}
int main() {
	fil();
	int T=read();
	while(T--) work();
	return 0;
}
/*
1
4 2
2 2
2 4
*/

