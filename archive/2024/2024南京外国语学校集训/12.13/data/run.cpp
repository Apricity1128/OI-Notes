#include <bits/stdc++.h>
#define int long long
#define db if(0)
const int SIZE=1<<14;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   //精髓读入
    }
    return *begin++;   //返回读入 
}
using namespace std;
//#define getchar getc
int read() {
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=h*10+c-48,c=getchar();
	return h;
}
int c,T;

const int N=1e6+505;
const int inf=1e15+7;
struct node{
	int l,r,v;
}s[N];
bool cmp(node a,node b) {
	if(a.r==b.r) {
		return a.l<b.l;
	}
	return a.r<b.r;
}
struct SEG{
	int tree[N*4],tag[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid ((l+r)>>1)
	void build(int p,int l,int r) {
		tree[p]=0;
		tag[p]=0;
		if(l==r) {
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
	}
	void push_up(int p) {
		tree[p]=max(tree[ls(p)],tree[rs(p)]);
		return ;
	}
	void push_down(int p,int l,int r) {
		if(!tag[p]) return ;
		tree[ls(p)]+=tag[p],tree[rs(p)]+=tag[p];
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tag[p]=0;
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k;
			tag[p]+=k;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		push_down(p,l,r);
		int ans=-inf;
		if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr));
		return ans;
	}
}t;int cnt,tot;

int n,m,k,d;
void print(int l,int r) {
	for(int j=l;j<=r;j++) {
		cout<<t.query(1,1,tot+10,j,j)<<" ";
	}
	cout<<endl;
	return ;
}
int a[N*5],b[N*5];
int find_pos(int x) {
db	cout<<"FIND_POS "<<x<<" "<<lower_bound(b+1,b+1+tot,x)-b<<endl;
	return lower_bound(b+1,b+1+tot,x)-b;
}
void solve() {
db	cout<<d<<endl;
	t.build(1,1,tot+10);
	int idx=1,dp0=0;
	for(int i=1;i<=tot;i++) {
		int L=max(1ll,find_pos(b[i]-k+1));
db		cout<<"#1 "<<i<<" "<<b[i]<<" "<<L<<endl;
		t.update(1,1,tot+10,i+1,i+1,dp0);
		t.update(1,1,tot+10,L,i,-d*a[i]);
		while(idx<=m) {
			if(s[idx].r>i) break;
db			cout<<"#2 "<<s[idx].l<<" "<<s[idx].r<<" "<<s[idx].v<<endl;
			if(L<=s[idx].l) t.update(1,1,tot+10,L,s[idx].l,s[idx].v);
			else return ;
			idx++;
		}
db		print(L,i);
		dp0=max(dp0,t.query(1,1,tot+10,L,i+1));
	}
	int L=max(1ll,find_pos(n-k+1));
	int ans=t.query(1,1,tot+10,L,tot);
	printf("%lld\n",max(ans,dp0));
	return ;
}
void fil() {
	freopen("run25.in","r",stdin);
//	freopen("run.out","w",stdout);
}
signed main(){
	fil();
	c=read(),T=read();
	while(T--) {
//		memset(s,0,sizeof s);
		n=read(),m=read(),k=read(),d=read();
		cnt=0;tot=0;
//		for(int i=1;i<=n;i++) b[++cnt]=i;
		for(int i=1;i<=m;i++) {
			int x=read(),y=read(),v=read();
			b[++cnt]=x-y+1;
			b[++cnt]=x;
			if(x-y>=1) b[++cnt]=x-y;
			if(x-y+2<=n) b[++cnt]=x-y+2;
			if(x+1<=n) b[++cnt]=x+1;
			if(x-1>=1) b[++cnt]=x-1;
			s[i]=node{x-y+1,x,v};
		}
		sort(b+1,b+1+cnt);
		tot=unique(b+1,b+1+cnt)-b-1;
//tot=cnt;
db		cout<<"a:";
		for(int i=1;i<=tot;i++) {
			a[i]=b[i]-b[i-1];
			
db			cout<<a[i]<<" ";
		}
		tot++;
		b[tot]=n;
		a[tot]=n-b[tot-1];
db		cout<<endl;
db		cout<<"b:";
db		for(int i=1;i<=tot;i++) cout<<b[i]<<" ";
db		cout<<endl;
		for(int i=1;i<=m;i++) {
			s[i].l=lower_bound(b+1,b+1+tot,s[i].l)-b;
			s[i].r=lower_bound(b+1,b+1+tot,s[i].r)-b;
		}
		sort(s+1,s+1+m,cmp);
		solve();
//		return 0;
	}
	return 0;
}
