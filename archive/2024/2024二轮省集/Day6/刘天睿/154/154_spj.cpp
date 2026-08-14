#include"testlib.h"
#include<bits/stdc++.h>
#define INF 1000000000
int n,p[1000010];
int fir[1000010],dis[2000010],nxt[2000010],id;
void link(int a,int b){nxt[++id]=fir[a],fir[a]=id,dis[id]=b;}
bool vis[1000010];
struct state{int f,_f,g,_g;}F[1000010],Gp[1000010],Gs[1000010];
void update(state&x,state&y,int z){
	int a=y.f,b=y._f;
	if(b!=x._f&&a+z>x.f)x.g=x.f,x._g=x._f,x.f=a+z,x._f=b;
	else if(b!=x._f&&b!=x._g&&a+z>x.g)x.g=a+z,x._g=b;
	a=y.g,b=y._g;
	if(b!=x._f&&a+z>x.f)x.g=x.f,x._g=x._f,x.f=a+z,x._f=b;
	else if(b!=x._f&&b!=x._g&&a+z>x.g)x.g=a+z,x._g=b;
}
void dfs(int x){
	vis[x]=1;F[x]={0,x,-INF,-1};
	std::vector<int>son;
	for(int i=fir[x];i;i=nxt[i])if(!vis[dis[i]])son.push_back(dis[i]),dfs(dis[i]);
	int pre=-1;
	for(int i=0;i<son.size();++i){
		update(F[x],F[son[i]],1);
		if(~pre)Gp[son[i]]=Gp[pre],update(Gp[son[i]],F[pre],1);
		else Gp[son[i]]={0,x,-INF,-1};
		pre=son[i];
	}
	pre=-1;
	for(int i=son.size()-1;~i;--i){
		update(F[x],F[son[i]],1);
		if(~pre)Gs[son[i]]=Gs[pre],update(Gs[son[i]],F[pre],1);
		else Gs[son[i]]={0,x,-INF,-1};
		pre=son[i];
	}
}
int P[1000010];
void DFS(int x,state now,int fa=-1){
	if(x!=1){
		update(now,Gp[x],0);update(now,Gs[x],0);
		++now.f,++now.g;
	}
	state _now=now;
	update(_now,F[x],0);
	if(_now.f==_now.g)P[x]=-1;
	else P[x]=_now._f;
	for(int i=fir[x];i;i=nxt[i])if(fa!=dis[i])DFS(dis[i],now,x);
}
int main(int argc, char* argv[]){
    registerTestlibCmd(argc, argv);
	n=inf.readInt();
	for(int i=1;i<=n;++i)p[i]=inf.readInt();
	std::string _std=ans.readToken(),_out=ouf.readToken();
	if(_std!=_out)quitf(_wa,"WA1: wrong answer at line 1");
	if(_std=="Possible"){
		int a,b;for(int i=1;i<n;++i)a=ouf.readInt(1,n),b=ouf.readInt(1,n),link(a,b),link(b,a);
		dfs(1);
		for(int i=1;i<=n;++i)if(!vis[i])quitf(_wa,"WA2: found circle in tree");
		DFS(1,{-INF,-1,-INF,-1});
		for(int i=1;i<=n;++i)if(p[i]!=P[i])quitf(_wa,"WA3: your a != input a at node %d (your=%d answer=%d)",i,P[i],p[i]);
	}
	quitf(_ok,"AC: Nin Tai Qiang Le");
}
