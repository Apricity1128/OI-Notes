#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
struct node{
	int u,v;
	bool operator < (node a) const {
		return v>a.v;
	}
};
priority_queue<node>q;
int n,m;
int S,t;
vector<node>s[N];
#define calc(x) (x%7)
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
int dis[N],vis[N];
void dij(){
	q.push((node){S,0});
	memset(dis,0x3f,sizeof dis);
	dis[S]=0;
	while(!q.empty()){
		node x=q.top();q.pop();
		int u=x.u;
		if(u==t) return ;
		if(vis[u]) continue;
		vis[u]=1;
		for(int i=0;i<s[u].size();i++) {
			int y=s[u][i].u,time=s[u][i].v;
			int start=(x.v)%7,end=calc(time)%7;
			int wait;
			if(start<=end) {
				wait=(end-start)%7;
			}else{
				wait=(7-start+end)%7;
			}
//			cout<<start<<" "<<end<<" "<<wait<<endl;
			if(dis[y]>dis[u]+wait+1){
				dis[y]=dis[u]+wait+1;
				q.push((node){y,dis[y]});				
			}
		}
	}
}
 
int main(){
//	freopen("day.in","r",stdin);
//	freopen("day.out","w",stdout);
	n=read(),m=read(),S=read(),t=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back((node){v,w-1});
		s[v].push_back((node){u,w-1});
	}	
	dij();
	if(dis[t]>=0x3f3f3f3f-40) printf("-1");
	else cout<<dis[t];
	return 0;
}
