#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("history.in","r",stdin);
	freopen("history.out","w",stdout);
}
const int N=1e5+100;
vector<int>s[N];
struct node{
	int val,step;
};
node merge(node a,node b) {
	return node{a.val+b.val,a.step+b.step};
} 
node upd[N];
void dfs1(int x,int fa) {
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs1(y,x);
	}
}
int B,k;
int w[N];int n,m,T,tot;
node ss[N];
void predfs(int x,int fa){
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		predfs(y,x);
	}
	if(upd[x].step) {
		ss[x]=merge(ss[x],node{upd[x].val-2,upd[x].step});
		upd[fa]=merge(upd[fa],node{upd[x].val-upd[x].step,upd[x].step});
	}
	
	cout<<x<<" "<<ss[x].val<<" "<<ss[x].step<<endl;

} 
void dfs(int x,int fa){
	w[x]+=ss[x].val;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		ss[y]=merge(node{ss[x].val-ss[x].step,ss[x].step},ss[y]); 
		dfs(y,x);
	}
}
void calc() {
	predfs(1,0);
	for(int i=1;i<=n;i++) {
		upd[i].step=0,upd[i].val=0;
		ss[i].step=0,ss[i].val=0;
	}
	dfs(1,0);
}
struct Q{
	int x,val;
}ask[N];
//struct SP{
//	int id[N],siz[N],dep[N],son[N],f[N],top[N];
//	void dfs1(int x,int fa){
//		siz[x]=1;
//		dep[x]=dep[fa]+1;
//		f[x]=fa;
//		for(int i=0;i<s[x].size();i++) {
//			int u
//		}
//	} 
//};

int vis[N];
void work1_dfs(int x,int val) {
	w[x]+=val;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(vis[y]) continue;
		vis[y]=1;
		work1_dfs(y,val-1);
	}
}
void work1() {
	int las=0; 
	for(int i=1;i<=m;i++) {
		int op=read();
		if(op==1) {
			int a=read(),d=read();
			if(k){
				a^=las,d^=las;
			}
			vis[a]=1;
			work1_dfs(a,d);
			for(int j=1;j<=n;j++) vis[j]=0;
		}else{
			int x=read();
			if(k) x^=las;
			las=w[x];
			cout<<las<<endl;
		}
	}
}

void work3() {
	//lian
//	for
	
}
void work4() {
	int las=0,addtag=0;
	for(int i=1;i<=m;i++) {
		int op=read();
		if(op==1) {
			int a=read(),d=read();
			if(k){
				a^=las,d^=las;
			}
			if(a==1) { 
				w[1]+=d;
				addtag+=(d-1);	
			}else{
				w[1]+=(d-1);
				w[a]+=2;
				addtag+=(d-2);
			}
		}else{
			int x=read();
			if(k) x^=las;
			if(x==1) {
				las=w[1];
			}else{
				las=w[x]+addtag;
			}
			printf("%lld\n",las);
		}
	}
}


signed main(){
	fil();
	n=read(),m=read(),k=read(),T=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	tot=0;
	B=1;
	if(T==1) {
		work1();
	}
	if(T==2) {
		
	}
	if(T==3) {
		
	}
	if(T==4) {
		work4();
	}
	
	
	return 0;
}
