#include <bits/stdc++.h>
#define ll long long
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
	int val,son;
};
vector<node>fas[N];
node upd[N];
int f[N];
void dfs1(int x,int fa) {
	f[x]=fa;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs1(y,x);
	}
}
int B;
void predfs(int x,int son,int val) {
	if(val==0) return ;
	if(son==0) fas[x].push_back(node{val,0});
	else fas[x].push_back(node{val,son});
	if(f[x]) predfs(f[x],x,val-1);
}
int w[N];int n,m,T,tot;
int tag=0;
void dfs(int x,int fa) {
	if(s[x].size()>=100&&tag==0) return ;
	for(int i=0;i<fas[x].size();i++) {
		int y=fas[x][i].val;
		w[x]+=y;
		fas[x][i].val--;
	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		for(int j=0;j<fas[x].size();j++) {
			if(y==fas[x][j].son||fas[x][j].val<=0) continue;
			fas[y].push_back(fas[x][j]);
		}
		dfs(y,x);
	}		
	fas[x].clear();
}
void calc() {
	for(int i=1;i<=tot;i++) {
		predfs(upd[i].son,0,upd[i].val);
	}
	dfs(1,0);
}
int main(){
//	fil();
	n=read(),m=read(),T=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	if(T==5) {
		int addtag=0;
		for(int i=1;i<=m;i++) {
			int a=read(),d=read();
			if(a==1) {
				if(d==1) w[1]+=d;
				else w[1]+=d,addtag+=(d-1);
			}
			if(a!=1) {
				if(d==1) w[a]+=d;
				if(d==2) w[a]+=d,w[1]+=(d-1);
				if(d>=3) addtag+=(d-2),w[1]+=(d-1),w[a]+=2;
			}
		}
		for(int i=1;i<=n;i++) {
			if(i==1)printf("%d ",w[i]);
			else printf("%d ",w[i]+addtag);
		}
		return 0;
	}
	dfs1(1,0);
	tot=0;
	B=min(m,4500);
	for(int i=1;i<=m;i++) {
		int d=read(),a=read();
		upd[++tot]=node{a,d}; //d[i]：val,a[i]:son 
		if(tot==B) {
			calc();
			tot=0;
		}
	}
	tag=1;
	calc();
	for(int i=1;i<=n;i++) {
		printf("%d ",w[i]);
	}
	return 0;
}
