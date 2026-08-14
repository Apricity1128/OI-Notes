#include<algorithm>
#include<cstring>
#include<cstdio>
#include<map>
#define LL long long
#define Re register int
#define mp make_pair
using namespace std;
const int N=1e5+3,M=3e5+3,logN=19;
inline void in(Re &x){
    int f=0;x=0;char c=getchar();
    while(c<'0'||c>'9')f|=c=='-',c=getchar();
    while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
    x=f?-x:x;
}
//O(m^2)
int n,T,x[M],y[M],op[M],Fa[N+M],pos[M],tag[N+M];
map<pair<int,int>,int>ans;
struct Merge{
	int fa[N+M];
	inline void CL(Re n){for(Re i=1;i<=n;++i)fa[i]=i;}
	inline int find(Re x){return x==fa[x]?x:fa[x]=find(fa[x]);}
}TR;
int o,head[N+M];
struct QAQ{int to,next;}a[N+M];
inline void add(Re x,Re y){a[++o].to=y,a[o].next=head[x],head[x]=o;}
inline void Add(Re x,Re y,Re t){
//	printf("x=%d, y=%d, t=%d\n",x,y,t);
	x=TR.find(x),y=TR.find(y);
//	printf("find(x)=%d, find(y)=%d\n",x,y);
	if(x==y)return;
//	printf("connect: (%d->%d), (%d,%d)\n",t,x,t,y);
	TR.fa[x]=TR.fa[y]=Fa[x]=Fa[y]=t;
	add(t,x),add(t,y);
}
int dfn_O,dfn[N+M],dfn_ed[N+M];
struct LCA{
	int deep[N+M],ant[N+M][21];
	inline void dfs(Re x,Re fa){
		deep[x]=deep[ant[x][0]=fa]+1,dfn[x]=++dfn_O;
//		printf("x=%d, deep[x]=%d, dfn[x]=%d, dfn_O=%d\n",x,deep[x],dfn[x],dfn_O);
		for(Re i=1;(1<<i)<=deep[x];++i)ant[x][i]=ant[ant[x][i-1]][i-1];
		for(Re i=head[x];i;i=a[i].next)dfs(a[i].to,x);
		dfn_ed[x]=dfn_O;
	}
	inline int lca(Re x,Re y){
		if(deep[x]<deep[y])swap(x,y);
		for(Re i=logN;i>=0;--i)if(deep[ant[x][i]]>=deep[y])x=ant[x][i];
		if(x==y)return x;
		for(Re i=logN;i>=0;--i)if(ant[x][i]!=ant[y][i])x=ant[x][i],y=ant[y][i];
		return ant[x][0];
	}
}T1;
struct BIT{
    int C[N+M];
    inline void add(Re x,Re v){while(x<=n+T)C[x]+=v,x+=x&-x;}
    inline void add(Re L,Re R,Re v){add(L,v),add(R+1,-v);}
    inline int ask(Re x){Re ans=0;while(x)ans+=C[x],x-=x&-x;return ans;}
}T2;
inline int ask(Re x,Re y){
	if(TR.find(x)!=TR.find(y))return 0;
	Re tmp=(ans.find(mp(x,y))!=ans.end()?ans[mp(x,y)]:0);
	tmp+=T2.ask(dfn[T1.lca(x,y)]);
	return tmp;
}
int main(){
	freopen("everyone.in","r",stdin);
	freopen("everyone.out","w",stdout);
	in(n),in(T),TR.CL(n+T);
	for(Re t=1;t<=T;++t){
		in(op[t]),in(x[t]);
		if(op[t]!=2){in(y[t]);if(x[t]>y[t])swap(x[t],y[t]);}
		if(op[t]==1)Add(x[t],y[t],n+t);
		if(op[t]==2){
			Re p=TR.find(x[t]);
			if(p>n)pos[t]=p;
		}
	}
	for(Re i=1;i<=n+T;++i)if(!Fa[i])T1.dfs(i,0);
//	for(Re i=1;i<=n+T;++i)printf("dfn[%d]=%d\n",i,dfn[i]);
	TR.CL(n+T);
	for(Re t=1;t<=T;++t){
		if(op[t]==1)++ans[mp(x[t],y[t])],TR.fa[TR.find(x[t])]=TR.find(y[t]);
		if(op[t]==2){
			if(pos[t])T2.add(dfn[pos[t]],dfn_ed[pos[t]],1);
		}
		if(op[t]==3)printf("%d\n",ask(x[t],y[t]));
	}
}
