#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1010;
int dep[N],siz[N],top[N],f[N],son[N],id[N],w[N],wl[N];
int cnt,n;
struct SEG{
	struct T{
		int sum,len,tag;
	}t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define MID int mid=l+r>>1; 
	void down(int u,int tag) {
		t[u].tag+=tag;
		t[u].sum+=tag;
		return ;
	}
	void push_down(int p) {
		down(ls(p),t[p].tag);
		down(rs(p),t[p].tag);
		t[p].tag=0;
		return ;
	}
	void push_up(int p) {
		t[p].sum=min(t[ls(p)].sum,t[rs(p)].sum);
	}
	void build(int p,int l,int r) {
		t[p].len=r-l+1;
		t[p].tag=0;
		if(l==r) {
			t[p].sum=wl[l];
			return ;
		}
		MID;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			down(p,k);
			return ;
		}
		MID;
		push_down(p);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p].sum;
		}
		int ans=0x3f3f3f3f;
		MID;
		push_down(p);
		if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr));
		return ans;
	}
}t;
struct node{
	int v,w;
};
vector<node>s[N];
struct SP{
	void dfs1(int x,int fa){
		siz[x]=1;
		dep[x]=dep[fa]+1;
		f[x]=fa;
		int maxson=-1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,z=s[x][i].w;
			if(y==fa) continue;
			w[y]=z;
			dfs1(y,x);
			siz[x]+=siz[y];
			if(siz[y]>=maxson) {
				maxson=siz[y];
				son[x]=y;
			}
		}
	}
	void dfs2(int x,int topf) {
		top[x]=topf;
		id[x]=++cnt;
		wl[cnt]=w[x];
		if(!son[x]) return ;
		dfs2(son[x],topf);
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v;
			if(y==f[x]||y==son[x]) continue;
			dfs2(y,y);
		}
	} 
	void add(int x,int y,int k) {
		while(top[x]!=top[y]) {
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			t.update(1,1,n,id[top[x]],id[x],k);
			x=f[top[x]];
		}
		if(dep[x]>dep[y]) swap(x,y);
		if(x==y) return ;
		t.update(1,1,n,id[x]+1,id[y],k);
	}
	int query(int x,int y) {
		int ans=0x3f3f3f3f;
		while(top[x]!=top[y]) {
			if(dep[top[x]]<dep[top[y]]) swap(x,y);	

			ans=min(ans,t.query(1,1,n,id[top[x]],id[x])); 
			x=f[top[x]];
		}
		if(dep[x]>dep[y]) swap(x,y);
		if(x==y) return ans;
		ans=min(ans,t.query(1,1,n,id[x]+1,id[y]));
		return ans;
	}
}hld; 

int neleaf[N];
vector <int> leaf;
bool cmp(int a,int b) {
	return dep[a]<dep[b];
}int ti[N];

void init(){
	cnt=0;
	for(int i=1;i<=n;i++) {
		son[i]=dep[i]=siz[i]=neleaf[i]=f[i]=top[i]=w[i]=wl[i]=ti[i]=0;
	}
	leaf.clear();
	for(int i=1;i<=n;i++) s[i].clear();
}
signed main(){
	fil();
int T=read();
dep[0]=-1;
while(T--) {
	n=read();
	int k=read();
	init();
	dep[0]=-1;
	for(int i=1;i<n;i++) {
		int fa=read();
		neleaf[fa]=1;
		f[i]=fa;
	}
	for(int i=1;i<n;i++) {
		int w=read();
		s[i+1].push_back(node{f[i],w});
		s[f[i]].push_back(node{i+1,w});
	}
	hld.dfs1(1,0);
	hld.dfs2(1,1);
	t.build(1,1,n);
	for(int i=1;i<=n;i++) {
		if(!neleaf[i]) leaf.push_back(i);
	}
	sort(leaf.begin(),leaf.end(),cmp);
	int tim=0,sum1=0,sum2=0,tag=0;
	for(int i=0;i<leaf.size();i++) {
		int x=hld.query(1,leaf[i]);	
		hld.add(1,leaf[i],-x);
		ti[dep[leaf[i]]]+=x;
//		sum1+=(dep[leaf[i]]-tim)*sum2;
//		if(sum1>=k) {
//			sum1-=(dep[leaf[i]]-tim)*sum2;
//			while(sum1<k) {
//				sum1+=sum2;
//				tim++;
//			}
//			printf("%d\n",tim);
//			tag=1;
//			break;
//		}
//		sum2+=x;
//		tim=dep[leaf[i]];
		// cout<<i<<" "<<sum1<<" "<<sum2<<" "<<x<<endl;
	}
	for(tim=1;tim<=n;tim++) {
		if(ti[tim]) {
			sum2+=ti[tim];
		}
		sum1+=sum2;
		if(sum1>=k) {
			cout<<tim<<endl;
			tag=1;
			break;
		}
	}
	if(tag) continue;
	tim--;
	tim+= (k-sum1)/sum2;
	if((k-sum1)%sum2>0) tim++;
	cout<<tim<<endl;
}
	return 0;
}
