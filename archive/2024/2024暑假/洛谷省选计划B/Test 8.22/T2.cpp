#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
} 
const int N=5e5+500;
int n,m,i,j,k,K,s,t,inf,x,y,z;
int dis[N],ne[N],la[N],to[N],val[N],w[N],vis[N],viss[N],tot=1,ans1,ans2,temp;
int id1[N],id2[N],id3,id4,id5,id6,rx[N],ry[N],rc[N],bx[N],by[N],bc[N];
queue<int> q;
inline void merge(int x,int y,int z,int c){
	tot++,ne[tot] = la[x],la[x] = tot,to[tot] = y,val[tot] = z,w[tot] = c;
	tot++,ne[tot] = la[y],la[y] = tot,to[tot] = x,val[tot] = 0,w[tot] = -c;
}
bool spfa(){
	for(int i=0;i<inf;i++) dis[i]=-2e18;
	q.push(s);
	dis[s]=0;
	while(q.size()){
		int tmp = q.front();
		q.pop();
		vis[tmp] = 0;
		for(int i=la[tmp];i;i=ne[i]){
			if(val[i]>0&&dis[to[i]]<dis[tmp]+w[i]){
				dis[to[i]] = dis[tmp]+w[i];
				if(!vis[to[i]]) vis[to[i]]=1,q.push(to[i]);
			}
		}
	}
	return dis[t]>=-1e18;
}
int dinic(int x,int step){
	if(x==t) return step;
	viss[x] = 1;
	int used = 0;
	for(int i=la[x];i;i=ne[i]){
		if(dis[x]+w[i]==dis[to[i]]&&val[i]>0&&!viss[to[i]]){
			int temp = dinic(to[i],min(val[i],step-used));
			val[i] -= temp,val[i^1] += temp,used += temp;
			if(used==step) return used;
		}
	}
	return used;
}
signed main(){
//	freopen("ex_flower2.in","r",stdin);
//	freopen("game.out","w",stdout);
//	ios::sync_with_stdio(false);
	s=0,t=1,inf=2;
	id3=inf++,id4=inf++,id5=inf++,id6=inf++;
	n=read();
	int c1=0,c2=0;
	for(int i=1;i<=2*n;i++) {
		int typ=read(),x=read(),y=read();
		if(typ==0) {
			rx[++c1]=x;ry[c1]=y;
		}
		else {
			bx[++c2]=x;by[c2]=y;
		}
	}
	for(i=1;i<=n;i++){
		rc[i]=1,id1[i]=inf++,merge(s,id1[i],rc[i],0);
		merge(id1[i],id3,1e18,rx[i]+ry[i]);
		merge(id1[i],id4,1e18,rx[i]-ry[i]);
		merge(id1[i],id5,1e18,-rx[i]-ry[i]);
		merge(id1[i],id6,1e18,-rx[i]+ry[i]);
	}
	for(i=1;i<=n;i++){
		bc[i]=1,id2[i]=inf++,merge(id2[i],t,bc[i],0);
		merge(id3,id2[i],1e18,-bx[i]-by[i]);
		merge(id4,id2[i],1e18,-bx[i]+by[i]);
		merge(id5,id2[i],1e18,bx[i]+by[i]);
		merge(id6,id2[i],1e18,bx[i]-by[i]);
	}
	while(spfa()){
		for(i=0;i<inf;i++) viss[i]=0;
		temp=dinic(s,1e18);
		ans1+=temp,ans2+=temp*dis[t];
	}
	cout<<ans2<<endl;
	return 0;
}
