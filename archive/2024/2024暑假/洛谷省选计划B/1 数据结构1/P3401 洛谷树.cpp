#include <bits/stdc++.h>
#define int long long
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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e5+500;
struct node{
	int v,w;
};
vector<node>s[N];
int siz[N],id[N],top[N],w[N],f[N],son[N],dep[N],w0[N];
void dfs1(int x,int fa) {
	dep[x]=dep[fa]+1;
	siz[x]=1;
	f[x]=fa;
	int maxson=-1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa) continue;	
		w0[y]=s[x][i].w;
		w[y]=(w[x]^s[x][i].w);
		dfs1(y,x);
		siz[x]+=siz[y];
		if(maxson<siz[y]) {
			maxson=siz[y];son[x]=y;
		}
	}
}
int tot,wl[N];

void dfs2(int x,int topf) {
	id[x]=++tot;
	wl[id[x]]=w[x];
	top[x]=topf;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid (l+r>>1)
int t[N*4][11];
void push_up(int p) {
	for(int i=0;i<10;i++) {
		t[p][i]=t[ls(p)][i]+t[rs(p)][i];
	}
	return ;
}
void build(int p,int l,int r) {
	if(l==r) {
		for(int i=0;i<10;i++) {	t[p][i]=(wl[l]>>i)&1;}
		return ;
	}
	build(ls(p),l,mid);
	build(rs(p),mid+1,r);
	push_up(p);
}
int tag[N*4][12];
void down(int p,int len,int k) {
	tag[p][k]^=1;t[p][k]=len-t[p][k];
}
void push_down(int p,int l,int r,int k) {
	if(!tag[p][k]) return ;
	down(ls(p),mid-l+1,k);down(rs(p),r-mid,k);
	tag[p][k]=0;
}
int query(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		return t[p][k];
	}
	int ans=0;
	push_down(p,l,r,k);
	if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr,k);
	if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
	return ans;
}
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		for(int i=0;i<10;i++) {
			if(k&(1<<i)) {
				tag[p][i]^=1;
				t[p][i]=(r-l+1-t[p][i]);
			}
		}
		return ;
	}
	for(int i=0;i<10;i++ )push_down(p,l,r,i);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
}
int n;
int ask(int x,int y) {
	vector<int>cnt(10,0);
	int _x=x,_y=y;
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		for(int i=0;i<10;i++) {
			cnt[i]+=query(1,1,n,id[top[x]],id[x],i);
		}
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	for(int i=0;i<10;i++) {
		cnt[i]+=query(1,1,n,id[x],id[y],i);
	}
	int dis=dep[_x]+dep[_y]-2*dep[x]+1;
	int ans=0;
	for(int i=0;i<10;i++) {
		ans+=(1<<i)*(cnt[i]*(dis-cnt[i]));
	}
	return ans;
}
signed main(){
	//fil();
	n=read();
	int q=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	dfs1(1,0);dfs2(1,1);
	build(1,1,n);
	for(int i=1;i<=q;i++) {
		int op=read(),u=read(),v=read();
		if(op==1) {
			printf("%lld\n",ask(u,v));
		}else{
			int k=read();
			if(dep[u]<dep[v]) swap(u,v);
			update(1,1,n,id[u],id[u]+siz[u]-1,(k^w0[u]));
			w0[u]=k;
		}
	}
	return 0;
}
/*
100 5
81 60 671
79 70 529
62 30 126
84 6 647
11 82 915
37 97 40
87 6 496
95 10 798
62 38 754
99 85 224
58 29 558
26 12 433
82 36 547
43 5 971
8 74 984
85 3 455
97 78 221
8 34 855
82 31 468
49 62 161
40 77 657
48 62 84
98 56 977
62 9 594
62 94 121
62 90 439
11 16 920
38 39 605
62 22 53
23 59 617
7 81 382
51 66 140
37 14 272
71 94 400
96 57 559
18 10 964
65 27 95
64 4 253
77 25 538
6 7 315
65 69 747
62 91 399
55 12 164
41 70 15
88 69 227
19 47 10
58 59 639
51 61 32
23 35 529
32 47 991
19 46 62
37 67 542
33 50 839
15 62 616
84 20 640
40 81 792
30 17 21
23 86 906
27 28 244
74 52 161
25 32 383
42 95 163
99 51 441
62 73 292
89 62 203
4 62 871
5 90 683
80 60 577
5 76 676
56 3 498
20 96 842
92 29 128
62 24 557
41 46 357
67 31 303
62 13 402
26 28 220
62 44 258
62 2 962
34 88 572
62 63 0
92 53 304
29 45 967
52 16 913
33 53 715
78 100 899
93 95 59
56 18 656
21 67 926
1 55 511
83 62 108
67 68 798
23 79 665
57 100 873
62 75 6
44 54 435
71 1 299
50 61 910
52 72 812
1 31 46
*/
