#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=4e4+100,inf=1.5e9+7;
int n,m;
struct node{
	int v,w;
};
vector<node>s[N];
int siz[N],maxx[N],dd[N],dis[N],sum,rt;
const int M=1e7+100;
bool vis[N],tf[M],ret[N];
struct bit{
	int tree[N];
	#define lowbit(x) (x&-x)
	void upd(int x,int k) {
		while(x<=N-100) {
			tree[x]+=k;
			x+=lowbit(x);
		}
	}
	int qry(int x) {
		int res=0;
		while(x) {
			res+=tree[x];
			x-=lowbit(x);
		}
		return res;
	}
}t;
void calcsiz(int x,int fa) {
	siz[x]=1;
	maxx[x]=0;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa||vis[y]) continue;
		calcsiz(y,x);
		maxx[x]=max(maxx[x],siz[y]);
		siz[x]+=siz[y]; 
	}
	maxx[x]=max(maxx[x],sum-siz[x]);
	if(maxx[x]<maxx[rt]) rt=x;
} 
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int cnt;
void calcdis(int x,int fa) {
	dd[++cnt]=dis[x]; //dd_i ： 
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa||vis[y]) continue;
		dis[y]=dis[x]+w;
		calcdis(y,x);
	} 
}
int q[N];
int ans,k;
queue<int>tag;
void dfz(int x,int fa) { 
//	cout<<x<<endl;
	tf[0]=1;
//	tag.push(0);
	vis[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(vis[y]||y==fa) continue;
		dis[y]=w;
		calcdis(y,x); 
		for(int j=1;j<=cnt;j++) {
			if(dd[j]<=k) ans+=t.qry(k-dd[j])+1;
		}
		for(int j=1;j<=cnt;j++) {
			if(dd[j]<=k) {
				t.upd(dd[j],1);
				tag.push(dd[j]); 
			}	
		}
//		ans+=t.qry(k);
//		cout<<t.qry(k)<<endl;
		cnt=0;
	}
	while(!tag.empty()) t.upd(tag.front(),-1),tag.pop();
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa||vis[y]) continue;
		sum=siz[y];
		rt=0;
		maxx[rt]=inf;
		calcsiz(y,x);
		calcsiz(rt,-1);
		dfz(rt,x);
	}
}
int main(){
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	k=read();
	rt=0;
	maxx[rt]=inf;
	sum=n;
	calcsiz(1,-1);
	calcsiz(rt,-1);
	dfz(rt,-1);
	cout<<ans<<endl;
	return 0;
}

