#include <bits/stdc++.h>
using namespace std;
int n,m;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
struct node{
	int v,w;
	bool operator < (node a) const{
		return w>a.w;
	} 
};
const int M=5e5+10,N=5e4+5;
struct edge{
	int u,v,w;
}e[M*2];
vector<node>s[N];
priority_queue<node>q;
int dis[N],vis[N],cnt[N];
void dij(){
	q.push(node{1,0});
	memset(dis,0x3f,sizeof dis);
	dis[1]=0;
	while(!q.empty()) {
		node x=q.top();q.pop();
		int u=x.v;
		if(vis[u]) continue;
		vis[u]=1;
		for(int i=0;i<s[u].size();i++) {
			int v=s[u][i].v,w=s[u][i].w;
			if(v==0) continue;
			if(dis[v]>dis[u]+w) {
				cnt[v]=1;
				dis[v]=dis[u]+w;
				q.push(node{v,dis[v]});
			}else if(dis[v]==dis[u]+w) {
				cnt[v]++;
				q.push(node{v,dis[v]});
			}
//			cout<<u<<" "<<v<<" "<<w<<" "<<cnt[v]<<endl;

		}
	}
	return ;
}
//int find(int x){
//	if(f[x]==x) {
//		return f[x];
//	} 
//	return f[x]=find(f[x]);
//} 
//
//bool merge(int u,int v){
//	int x=find(u),y=find(v);
//	if(x==y) return 0;
//	f[x]=y;
//	return 1;
//
//map<node,int>p;
bool cmp(edge a,edge b){
	return a.w>b.w;
}
bool cmp2(node a,node b){
	if(a.v==b.v) 
	return a.w<b.w;
	else return a.v<b.v;
}
int main(){
	freopen("distree.in","r",stdin);
	freopen("distree.out","w",stdout);
	n=read(),m=read();
	int mm=m,ans=0;
	for(int i=1;i<=m;i++){
		int u=read(),v=read(),w=read();
		if(u==v) {
			mm--;
			continue;
		}
		s[u].push_back(node{v,w});
	}
	int tot=0;
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),cmp2);
		for(int j=0;j<s[i].size();j++) {
			int v=s[i][j].v;
			if(vis[v]) {
				s[i][j].v=0;
				mm--;
			}
			vis[v]=1;
 		}
 		for(int j=0;j<s[i].size();j++) {
 			int v=s[i][j].v;
 			if(v==0) continue; 
			e[++tot]=edge{i,v,s[i][j].w};
			ans+=s[i][j].w;
 			vis[v]=0;
		}
	}
	dij();
	sort(e+1,e+1+m,cmp);
	for(int i=1;i<=tot;i++) {
		int u=e[i].u,v=e[i].v,w=e[i].w;
		if((dis[v]==dis[u]+w&&cnt[v]>1)||dis[v]<dis[u]+w) {
			mm--;
			ans-=w;
			if(mm==n-1) {
				cout<<ans;
				return 0;
			}
		}	
	}
	return 0;
}
/*
5 7
2 3 6
1 4 4
3 5 4
3 4 5
1 5 5
1 2 5
4 5 4
*/
