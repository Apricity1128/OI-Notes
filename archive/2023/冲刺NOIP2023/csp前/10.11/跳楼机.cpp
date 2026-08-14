#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int h,x,y,z;
const int N=3e5+500,M=N*2;
int head[N],to[M],w[M],nxt[M],d[N],vis[N],cnt=1;
void add(int x,int y,int z){
	to[++cnt]=y;
	w[cnt]=z;
	nxt[cnt]=head[x];
	head[x]=cnt;
	return ;
}
void spfa(){
	queue<int>q;
	memset(d,0x3f,sizeof d);
	q.push(0);
	d[0]=1; //我们令最低楼层是0，但实际最低楼层是1 
	vis[0]=1;
	while(!q.empty()) {
		int x=q.front();q.pop();
		vis[x]=0;
		for(int i=head[x];i;i=nxt[i]) {
			int y=to[i],z=w[i];
			if(d[y]>d[x]+z) {
				d[y]=d[x]+z;
				if(vis[y]) continue;
				q.push(y);
				vis[y]=1;
			} 
		}
	}
} 
signed main(){
	h=read(),x=read(),y=read(),z=read();
	if(x==1||y==1||z==1) {
		cout<<h<<endl;
		return 0;
	}
	for(int i=0;i<x;i++) {
		add(i,(i+y)%x,y);
		add(i,(i+z)%x,z);
	}
	spfa();
	int ans=0;
	for(int i=0;i<x;i++) {
		if(d[i]<=h)ans+=(h-d[i])/x+1;
	}
	cout<<ans;
	return 0;
}

