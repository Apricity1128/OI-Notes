#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("perfect.in","r",stdin);
	freopen("perfect.out","w",stdout);
}
struct node{
	int v,w;
	bool operator < (node a) const{
		return w>a.w; 
	}
};
const int N=1e7+100;
priority_queue<node>q;
int d[N];
bool vis[N];
vector<node>s[N];
void dij(int st,int ed){
	q.push(node{st,0});
	memset(d,0x3f,sizeof d);
	d[st]=0;
	while(!q.empty()){
		node x=q.top();
		q.pop();
		int u=x.v;
		if(u==ed) return ;
		if(vis[u]) continue;
		vis[u]=1;
		for(int i=0;i<s[u].size();i++){
			int v=s[u][i].v,w=s[u][i].w;
			if(d[v]>d[u]+w){
				d[v]=d[u]+w;
				q.push(node{v,d[v]});
			}
		}
	}
}
#define add(u,v,w) s[u].push_back(node{v,w});
int main(){
	fil();
	int n=310000;
	for(int i=0;i<=n;i++) {
		add(i,i+1,1);
		if(i!=0)add(i,i-1,1);
		add(i,0,3);
		for(int j=2;j<=32;j++) add(i,i*j,4+(j-1)*2);
	}
	int a=read(),b=read();
	dij(a,b);
	cout<<d[b]<<endl;
	return 0;
}
