#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int n,m,c,q;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("gem3.in","r",stdin);
//	freopen("gem.out","w",stdout);
}
const int N=2e5+500;
int rt[N];
namespace seg{
	struct tree{
		int val,ls,rs; 
	}t[N*32];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define Mid (l+r>>1)
	int cnt;
	void update(int &p,int pre,int l,int r,int x,int k) {
		p=++cnt;
		t[p]=t[pre];
		if(l==r) {
			t[p].val=k;
			return ;
		}
		if(x<=Mid) update(ls(p),ls(pre),l,Mid,x,k);
		else update(rs(p),rs(pre),Mid+1,r,x,k);	
	}
	int query(int p,int l,int r,int x) {
		if(l==r) {
			return t[p].val;
		}
		if(x<=Mid) return query(ls(p),l,Mid,x);
		else return query(rs(p),Mid+1,r,x);
	}
}
vector<int>s[N];
int w[N],f[N][21],g[N][21];
const int b=1e5+100;
using namespace seg;
int dep[N];
namespace LCA{
	int id[N],father[N],siz[N],top[N],son[N];
	void dfs1(int x,int fa) {
		dep[x]=dep[fa]+1;father[x]=fa;
		siz[x]=1;
		int maxson=-1;
		for(int y:s[x]) {
			if(y==fa) continue;
			dfs1(y,x);
			if(siz[y]>maxson) {
				maxson=siz[y];
				son[x]=y;
			}
			siz[x]+=siz[y];
		}
	}
	int tot;
	void dfs2(int x,int topf) {
		top[x]=topf;
		if(!son[x]) return ;
		dfs2(son[x],topf);
		for(int y:s[x]) {
			if(y==father[x]||y==son[x]) continue;
			dfs2(y,y);
		}
	}
	int lca(int u,int v) {
		while(top[u]!=top[v]) {
			if(dep[top[u]]<dep[top[v]]) swap(u,v);
			u=father[top[u]];
		}
		if(dep[u]<dep[v]) return u;
		else return v;
	}
}
using namespace LCA;
void dfs(int x,int fa) {
	for(int y:s[x]) {
		if(y==fa) continue;
		if(w[y]) update(rt[y],rt[x],1,b,w[y],y);
		dfs(y,x);
	}
}
int p[N],pp[N];
int main(){
	fil();
	n=read(),m=read(),c=read();
//	for(int i=1;i<=m;i++) p[i]=0;
	for(int i=1;i<=c;i++) {
		p[i]=read();
		pp[p[i]]=i;
	} 
	
	for(int i=1;i<=n;i++) w[i]=pp[read()];
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	if(w[1]) update(rt[1],0,1,b,w[1],1); //rt
	dfs(1,0);
	dfs1(1,0);
	dfs2(1,1);
//	cout<<endl;
//	for(int i=1;i<=n;i++) cout<<w[i]<<" ";
//	cout<<endl;
	for(int i=1;i<=n;i++) {
		if(w[i]+1<=c) f[i][0]=query(rt[i],1,b,w[i]+1);
		if(w[i]-1>=1) g[i][0]=query(rt[i],1,b,w[i]-1);
//		cout<<i<<" "<<f[i][0]<<endl;
	}
	for(int j=1;j<=18;j++) {
		for(int i=1;i<=n;i++) {
			f[i][j]=f[f[i][j-1]][j-1];
			g[i][j]=g[g[i][j-1]][j-1];
		}
	}
	q=read(); 
	while(q--) {
		int u=read(),v=read(),l=lca(u,v);
		u=138112,v=151670;
		l=lca(u,v);
		int pos1=query(rt[u],1,b,1);
		if(w[u]==1) pos1=u;
		int las;
		cout<<"lca"<<l<<endl;
		if(pos1==0||dep[pos1]<dep[l]) {
//			cout<<"Case1:";
			cout<<pos1<<" "<<dep[pos1]<<" "<<dep[l]<<endl;
			int uu=u;
			while(uu!=l) {
				cout<<uu<<" "<<w[uu]<<" "<<dep[uu]<<endl;
				if(w[uu]==1) {
					cout<<"uu:"<<u<<" "<<dep[uu]<<endl;
//					break;
				}
				uu=father[uu];
			}
			int L=1,R=c,res=0,mid;
//			while(L<=R) {
				mid=L+R>>1;
				mid=25;
				int posn=query(rt[v],1,b,mid);
				if(w[v]==mid) posn=v;
				if(!posn||dep[posn]<dep[l]) {
					R=mid-1;
					continue;
				}
				cout<<posn<<endl;
				for(int i=18;i>=0;i--) {
					if(g[posn][i]&&dep[g[posn][i]]>=dep[l]) posn=g[posn][i];
				}
				cout<<posn<<endl;
				cout<<w[posn]<<endl;
				if(w[posn]==1) {
					L=mid+1;
					res=mid;
				}else{
					R=mid-1;
				}
//			}
//			printf("%d\n",res);
			
//			if(las==224&&res==2) {
				cout<<"case1\n";
				cout<<w[v]<<" "<<w[u]<<res<<endl;
				cout<<u<<" "<<v<<endl;
				return 0;
//			}
			las=res;
		}else{
			cout<<pos1<<endl;
			for(int i=18;i>=0;i--) {
				if(f[pos1][i]&&dep[f[pos1][i]]>=dep[l]) pos1=f[pos1][i]; 
			}
			int uu=u;
			while(uu!=l) {
				cout<<uu<<" "<<w[uu]<<" "<<dep[uu]<<endl;
				uu=father[uu];
			}			
			int ed=w[pos1];
			int L=ed+1,R=c,res=w[pos1],mid;
			cout<<pos1<<" "<<ed<<" \n";
			while(L<=R) {
				mid=L+R>>1;
				int posn=query(rt[v],1,b,mid);
				if(w[v]==mid) posn=v;
				if(!posn||dep[posn]<dep[l])  {
					R=mid-1;continue;
				}
				for(int i=18;i>=0;i--) {
					if(g[posn][i]&&dep[g[posn][i]]>=dep[l]) posn=g[posn][i];
				}
				cout<<mid<<" "<<w[posn]<<endl;
				if(w[posn]<=w[pos1]+1) {
					L=mid+1;
					res=mid;
				}else{
					R=mid-1;
				}
			}
//			printf("%d\n",res);
			if(las==224&&res==2) {
				cout<<"case2\n";
				cout<<u<<" "<<v<<endl;
				return 0;
			}
			las=res;
			return 0;
		}
	}
	return 0;
}

