#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,m;
const int N=5e3+100,M=N*2;
int head[N],nxt[M],to[M],W[M],cnt[N],tot=1;
void add(int u,int v,int w){
	to[++tot]=v;
	W[tot]=w;
	nxt[tot]=head[u];
	head[u]=tot;
}
int d[N],vis[N];
int spfa(){
	queue<int>q;
	q.push(0);
	memset(d,0x3f,sizeof d); 
	vis[0]=1;
	d[0]=0;
	while(!q.empty()) {
		int x=q.front();q.pop();
		vis[x]=0;
		for(int i=head[x];i;i=nxt[i]) {
			int y=to[i],w=W[i];
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;
				cnt[y]=cnt[x]+1;
				if(cnt[y]>n+1) {
					return -1;
				}
				if(!vis[y]) q.push(y);
				vis[y]=1;
			}
		}
	}
	return 0;
} 
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		add(0,i,0);
	}
	for(int i=1;i<=m;i++) {
		int opt=read();
		int x=read(),y=read(),z;
		if(opt==1) {
			z=read();add(x,y,-z);
			
		}else if(opt==2) {
			z=read();
			add(y,x,z);
		}else{
			add(x,y,0);
			add(y,x,0);
		}
	}
	if(spfa()==-1) puts("No");
	else {
		puts("Yes");
	}
	
	return 0;
}

