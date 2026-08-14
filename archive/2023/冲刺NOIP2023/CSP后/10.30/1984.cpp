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
	freopen("1984.in","r",stdin);
	freopen("1984.out","w",stdout);
}
int n,m,h,Q;
int calc(int u,int v,int w) {
	return m*h*(u-1)+h*(v-1)+(w-1);
}
struct node{
	int x,y,z;
};
int dx[10]={0,1,0,-1,0,0,0,0},dy[10]={1,0,-1,0,0,0,0,0},dz[10]={0,0,0,0,1,0,-1,0};
bool hf(int x,int y,int z){
	if(x<1||x>n||y<1||y>m||z<1||z>h) return 0;
	return 1;
}
const int N=1e5+100;
int vis[N];
int ans[N];
queue<node>q;
void cg(){
	memset(vis,0,sizeof vis);
	while(!q.empty()) {
		node t=q.front();q.pop();
		int x=t.x,y=t.y,z=t.z;	
		if(vis[calc(x,y,z)]) continue;
		vis[calc(x,y,z)]=1;
		for(int i=0;i<8;i++) {
			int nx=x+dx[i],ny=y+dy[i],nz=z+dz[i];
			if(!hf(nx,ny,nz)) continue;
			if(ans[calc(nx,ny,nz)]>ans[calc(x,y,z)]+1) {
				ans[calc(nx,ny,nz)]=ans[calc(x,y,z)]+1;
				q.push(node{nx,ny,nz});
			}
		}
	}
}
int c(node a,node b) {
	return abs(a.x-b.x)+abs(a.y-b.y)+abs(a.z-b.z);
}
node v[N];
int main(){
	memset(ans,0x3f,sizeof ans);
	fil();
	n=read(),m=read(),h=read(),Q=read();
	int B=sqrt(Q+1),tot=0;
	while(Q--) {
		int opt=read();int x=read(),y=read(),z=read();
		if(tot>=B) tot=0,cg();
		if(opt==1) {
			q.push(node{x,y,z});
			ans[calc(x,y,z)]=0;	
			v[++tot]=node{x,y,z};
		}
		if(opt==2) {
			int t=calc(x,y,z);
			int res=ans[t];
			for(int j=1;j<=tot;j++) {
				res=min(res,c(v[j],node{x,y,z}));
			}
			printf("%d\n",res);
		}
	}
	return 0;
}


