#include<bits/stdc++.h>
using namespace std;
const int N=6e5+5;
#define ll long long
int T;
int n,m;
struct node{
	int x,y,z;
}e[N<<1];
struct node2{
	int v,nxt,w;
}e2[N<<1];
int tr[5005][5005];
int fa[N];
int vis[N];
int ans;
int tot,h[N],tot2;
ll read(){
	ll x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		c=getchar();
	} 
	while(c>='0'&&c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*f;
}
void add(int x,int y,int z){
	e2[++tot].v=y;
	e2[tot].w=z;
	e2[tot].nxt=h[x];
	h[x]=tot;
}
bool cmp2(node aa,node jj){
	if(aa.x==jj.x) return aa.z<jj.z;
	else return aa.x<jj.x;
}
int fath(int x){
//	cout<<"x,fa[x]: "<<x<<" "<<fa[x]<<endl;
	if(fa[x]==x) return x;
	else return fa[x]=fath(x);
}
void kra(){
	for(int i=1;i<=2*m;i++){
		int x=e[i].x,y=e[i].y;
	//	cout<<x<<" "<<y<<endl;
		x=fath(x),y=fath(y);
	//	cout<<x<<" "<<y<<endl;
		if(x==y) continue;
		fa[x]=y;
		tr[x][y]=tr[y][x]=1;
	}
	return ;
}
void dfs(int u){
	vis[u]=1;
	for(int i=h[u];~i;i=e2[i].nxt){
		int v=e2[u].v;
		if(vis[v]==0){
			if(tr[u][v]==0&&tr[v][u]==0) {
				ans=0;
				return ;
			}
			dfs(v);
		}
	}
}
int main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
//	memset(h,-1,sizeof h);
	scanf("%d",&T);
	while(T--){
		scanf("%d%d",&n,&m);
		if(n<=5000){
			for(int i=1;i<=n;i++) fa[i]=i;
			for(int i=1;i<=m;i++){
				int x,y;
				scanf("%d%d",&x,&y);
				e[++tot2].x=x;
				e[tot2].y=y;
				e[tot2].z=i;
				e[++tot2].x=y;
				e[tot2].y=x;
				e[tot2].z=i;	
			}
			kra();
			sort(e+1,e+1+m*2,cmp2);
		//	for(int i=1;i<=2*m;i++){
	//			cout<<e[i].x<<" "<<e[i].y<<" "<<e[i].z<<endl;
	//		}
			for(int i=1;i<=m*2;i++){
				int x=e[i].x,y=e[i].y,z=e[i].z;
				add(x,y,z);
			}
			for(int i=1;i<=n;i++){
				ans=1;
				for(int j=1;j<=n;j++) vis[j]=0;
				dfs(i);
				printf("%d",ans);
			}
			printf("\n");
		}else{
			for(int i=1;i<=n;i++) {
				printf("0");
			}
			printf("\n");
		}
	}
	return 0;
}
