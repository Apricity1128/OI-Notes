#include <bits/stdc++.h>
#define ll long long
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
	freopen("P3302_1.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e5+50;
int tot;
struct seg{
	int cnt;
	struct tree{
		int v,ls,rs;
	}t[N*110];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid ((l+r)>>1)
	inline void push_up(int p) {
		t[p].v=t[ls(p)].v+t[rs(p)].v;
	}
	void update(int pre,int &p,int l,int r,int x,int k) {
		if(!p) p=++cnt; //MLE
		t[p].v=t[pre].v;
		if(l==r) {
			t[p].v+=k;
			return ;
		}
		if(x<=mid) t[p].rs=t[pre].rs,update(ls(pre),ls(p),l,mid,x,k);
		else t[p].ls=t[pre].ls,update(rs(pre),rs(p),mid+1,r,x,k);
		push_up(p); 
	}
	int query(int lcap,int lcafp,int up,int vp,int l,int r,int kth) {
		if(l==r) {
//			cout<<"l:"<<l<<endl;
			return l;
		}
		int tmp=t[ls(up)].v+t[ls(vp)].v-t[ls(lcap)].v-t[ls(lcafp)].v;
//		cout<<"tmp:"<<tmp<<" "<<kth<<endl;
		if(tmp>=kth) {
//			cout<<"choseL\n";
			return query(ls(lcap),ls(lcafp),ls(up),ls(vp),l,mid,kth);
		}else {
//			cout<<"choseR\n";
			return query(rs(lcap),rs(lcafp),rs(up),rs(vp),mid+1,r,kth-tmp);
		}
	} 
}t;
int rt[N];
//struct tree{
	int f[N][22],dep[N];
	void insert(int x,int fa) {
		dep[x]=dep[fa]+1;
		f[x][0]=fa;
		for(int i=1;i<20;i++) f[x][i]=f[f[x][i-1]][i-1];
		return ;
	}
	int lca(int x,int y) {
		if(dep[x]<dep[y]) swap(x,y);
		int k=dep[x]-dep[y];
		for(int i=19;~i;i--) if(k>=(1<<i)) x=f[x][i],k-=(1<<i);
		if(x==y) return x;
		for(int i=19;~i;i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
		return f[x][0]; 
	}
//};
int root[N],siz[N],a[N],b[N];
vector<int>s[N];
int n;
void dfs(int x,int fa,int _rt) {
	siz[x]=1;
	root[x]=_rt;
	insert(x,fa);
	t.update(rt[fa],rt[x],1,tot,a[x],1);
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x,_rt);
		siz[x]+=siz[y];
	}
}
int main(){
	fil();
	int testcase=read();
	n=read();int m=read(),q=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=a[i];
	sort(b+1,b+1+n);
	tot=unique(b+1,b+1+n)-(b+1);
	for(int i=1;i<=n;i++) a[i]=lower_bound(b+1,b+1+tot,a[i])-b;
//	cout<<tot<<endl;
//	for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		if(!siz[i]) {
			dfs(i,0,i);
		}
	} 
	int lastans=0;
	while(q--) {
		char c;cin>>c;
		int x=read(),y=read();
		x^=lastans,y^=lastans;
		if(c=='Q') {
			
			int k=read()^lastans;
			int _lca=lca(x,y);
//			cout<<_lca<<endl;
//			cout<<"lca:"<<t.t[rt[_lca]].v<<endl;
			lastans=b[t.query(rt[_lca],rt[f[_lca][0]],rt[x],rt[y],1,tot,k)];
			printf("%d\n",lastans);
		}else{
			int rtx=root[x],rty=root[y];
			s[x].push_back(y);
			s[y].push_back(x);
			if(siz[rtx]>siz[rty]) {
				swap(rtx,rty);
				swap(x,y); 
			}
			dfs(x,y,rty);
			siz[rty]+=siz[rtx];
		}
	}
	return 0;
}
