#include <bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;
const int N=5e5,M=6e6+100;
int head[N];
struct edge{
	int nxt,to,w; 
}e[M*2]; 
int cnt=1;
void add(int u,int v,int w){
	cnt++;
	e[cnt].w=w,e[cnt].to=v;
	e[cnt].nxt=head[u],head[u]=cnt;
}
int n,m,s,t,dep[N],now[N];
int bfs(){
	for(int i=1;i<=t;i++) dep[i]=INF,now[i]=head[i];
	queue<int>q;
	q.push(s);
	dep[s]=0;
	while(!q.empty()){
		int u=q.front();q.pop();
		if(u==t) return 1;
		for(int i=head[u];i;i=e[i].nxt){
			int v=e[i].to,w=e[i].w;
			if(dep[v]==INF&&w){
				q.push(v);
				dep[v]=dep[u]+1;
			}
		}
	} 
	return 0;
}
int dfs(int u,int sum){
	if(u==t) return sum;
	int res=0;
	for(int i=now[u];i&&sum;i=e[i].nxt){
		now[u]=i;
		int v=e[i].to,w=e[i].w;
		if(dep[v]==dep[u]+1&&w){
			int flow=dfs(v,min(w,sum));
			if(flow==0) dep[v]=INF;
			sum-=flow;
			res+=flow;
			e[i].w-=flow;
			e[i^1].w+=flow;			
		}
	}
	return res;
}
bool tag[N];
void print(int u){
	if(tag[u-1]) return ; 
	for(int i=head[u];i;i=e[i].nxt) {
		int v=e[i].to,w=e[i].w;
		if(v==1) continue;
		if(tag[v-n-1]) continue;
		if(w==0) {
			tag[u-1]=tag[v-n-1]=1;
			cout<<u-1<<" "<<v-n-1<<"\n";
			return ;
		}
	}
}
int X[N],Y[N];
signed main(){
	freopen("pair.in","r",stdin);
	freopen("pair.out","w",stdout);
	int T;
	cin>>T;
while(T--){
	cin>>n;
	n=n*2;
	s=1,t=n*2+2;
	for(int i=1;i<=t;i++) {
		tag[i]=0,head[i]=0;
	}
	cnt=1;
	for(int i=1;i<=n;i++) {
		scanf("%d%d",&X[i],&Y[i]);
		add(1,i+1,1);
		add(i+1,1,0);
		add(n+i+1,t,1);
		add(t,n+i+1,0);
	}	
	
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			if(i==j) continue;
			if(X[i]==X[j]||Y[i]==Y[j]) {
				add(i+1,j+1+n,1);
				add(j+1+n,i+1,0);
			}
		}	
	}
	int ans=0;
	while(bfs()) ans+=dfs(s,INF);
	cout<<ans/2<<endl;
	for(int i=2;i<=n+1;i++) {
		print(i);
	}
	int cnt=0;
	for(int i=1;i<=n;i++) {
		if(tag[i]==0) {
			if(cnt%2==0) {
				cout<<i<<" ";
			}else{
				cout<<i<<endl;
			}
			cnt++;
		}
	}
}
}

