#include<bits/stdc++.h>
using namespace std;
#define ll long long
namespace IO{//by cyffff
	
}
const int N=100+10,K=10;
int n,m,k,p[N],up;
int cnt,head[N];
int dp[N][1<<K];
struct Edge{
	int to,nxt,w;
}a[N*10];
inline void add(int u,int v,int w){
	cnt++;
	a[cnt].to=v;
	a[cnt].w=w;
	a[cnt].nxt=head[u];
	head[u]=cnt;
}
queue<int>q;
bool vis[N];
inline void SPFA(int s){
	while(!q.empty()){
		int rt=q.front();
		q.pop();
		vis[rt]=0;
		for(int i=head[rt];i;i=a[i].nxt){
			int t=a[i].to;
			if(dp[t][s]>dp[rt][s]+a[i].w){
				dp[t][s]=dp[rt][s]+a[i].w;
				if(!vis[t])
					q.push(t),vis[t]=1;
			}
		}
	}
}int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int main(){
	memset(dp,127/3,sizeof(dp));
	n=read(),m=read(),k=read();
	for(int i=1;i<=m;i++){
		int u=read(),v=read(),w=read();
		add(u,v,w),add(v,u,w); 
	}
	for(int i=1;i<=k;i++){
		p[i]=read();
		dp[p[i]][1<<i-1]=0;
	}
	up=(1<<k)-1;
	for(int s1=0;s1<=up;s1++){
		for(int i=1;i<=n;i++){
			for(int s2=s1&s1-1;s2;s2=s2-1&s1)
				dp[i][s1]=min(dp[i][s1],dp[i][s2]+dp[i][s1^s2]);
			if(dp[i][s1]<1e9)
				printf("%d\n",i),q.push(i),vis[i]=1;
		}
		SPFA(s1);
	} 
//	write(dp[p[1]][up]);
//	flush();
}
