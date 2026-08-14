#include<iostream>
#include<cstdio>
#include<cstring>
#include<cstdlib>
#include<ctime>
#include<algorithm>
#include<cmath>
#include<vector>
#include<map>
#include<queue>
#include<stack>
#include<string>
#define ll long long
#define bug cout<<"bug"<<"\n"
#define mk make_pair
#define fi first
#define se second
#define pii pair<ll,ll>
#define fo(i,a,b) for(ll i=a;i<=b;i++)
#define rfo(i,a,b) for(ll i=a;i>=b;i--)
#define ls (p<<1)
#define rs (p<<1|1)
using namespace std;
const ll maxn=1e6+100;
const ll inf=0x3f3f3f3f3f3f3f3f;
const double eps=1e-9;
const ll mod=1e9+7;
inline ll rd(){ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void fill(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
int T;
int n,m;
vector<int> ver[maxn];
vector<int> ver1[maxn];
vector<pair<int,int>> Ver[maxn];
int deg[maxn],vis[maxn],fl[maxn],fa[maxn];
struct node{
	int u,v;
	int val;
}e[maxn];
int sum;
int find(int x){
	if(x==fa[x]) return x;
	fa[x]=find(fa[x]);
	return fa[x];
}
int cnt;
void Dfs(int u){
	vis[u]=1;
	for(int i=0;i<Ver[u].size();i++){
		pair<int,int> t=Ver[u][i];
		if(!vis[t.first]){
			cnt+=t.second;
			Dfs(t.first);
		}
	}
}
void case1(){
	for(int i=1;i<=n;i++){Ver[i].clear();fa[i]=i;fl[i]=0;}
	for(int i=1,x,y;i<=m;i++){
		x=rd(),y=rd();
		Ver[x].push_back(mk(y,i));
		Ver[y].push_back(mk(x,i));
		e[i].u=x,e[i].v=y,e[i].val=i;
	}
	sum=0;
	for(int i=1;i<=m;i++){
		if(find(e[i].u)!=find(e[i].v)){
			fa[find(e[i].u)]=fa[find(e[i].v)];
			sum+=i;
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) vis[j]=0;
		cnt=0;
		Dfs(i); 
		if(cnt==sum) fl[i]=1;
	}
	for(int i=1;i<=n;i++){
		cout<<fl[i];
	}
	cout<<"\n";
}
queue<int> q;
void topsort(){
	for(int i=1;i<=n;i++){
		if(deg[i]==1) q.push(i);
	}
	while(!q.empty()){
		int t=q.front();
		q.pop();
		vis[t]=1;
		for(int i=0;i<ver[t].size();i++){
			int v=ver[t][i];
			if(!vis[v]){
				deg[v]--;
				if(deg[v]==1) q.push(v);
			}
		}
	}
}
vector<pair<int,int>> tong;
void dfs(int u){
	for(int i=0;i<ver[u].size();i++){
		int t=ver[u][i];
		if(vis[t]&&(!fl[t])){
			fl[t]=1;
			dfs(t);
		}
	}
}
void case2(){
	for(int i=1;i<=n;i++){ver[i].clear();ver1[i].clear();deg[i]=vis[i]=0;fl[i]=0;}
	for(int i=1,x,y;i<=m;i++){
		x=rd(),y=rd();
		ver[x].push_back(y);
		ver[y].push_back(x);
		ver1[x].push_back(i);
		ver1[x].push_back(i);
		e[i].u=x,e[i].v=y,e[i].val=i;
		deg[y]++,deg[x]++;
	}
	topsort();
	int maxx=0;
	tong.clear();
	for(int i=1;i<=m;i++){
		if(!vis[e[i].u]&&!vis[e[i].v]){
			if(e[i].val>maxx){
				tong.clear();
				tong.push_back(mk(e[i].u,e[i].v));  
				maxx=e[i].val;
			}
			else if(e[i].val==maxx) tong.push_back(mk(e[i].u,e[i].v));  
		}
	}
	for(int i=0;i<tong.size();i++){
		pair<int,int> t=tong[i];
		fl[t.first]=1;
		fl[t.second]=1;
	}
	for(int i=1;i<=n;i++){
		if(fl[i]==1){
			dfs(i);
		}
	}
	for(int i=1;i<=n;i++){
		if(fl[i]) cout<<"1";
		else cout<<"0";
	}
	cout<<"\n";
}


void DFs(int u){
	if(cnt==-1) return ;
	vis[u]=1;
	int aa=0;
	for(int i=0;i<Ver[u].size();i++){
		pair<int,int> t=Ver[u][i];
		if(!vis[t.first]){
			cnt+=t.second;
			aa++;	
			DFs(t.first);
		}
		if(aa>=3){cnt=-1;return ;}
	}
}
void case3(){
	for(int i=1;i<=n;i++){Ver[i].clear();fa[i]=i;fl[i]=0;}
	for(int i=1,x,y;i<=m;i++){
		x=rd(),y=rd();
		Ver[x].push_back(mk(y,i));
		Ver[y].push_back(mk(x,i));
		e[i].u=x,e[i].v=y,e[i].val=i;
	}
	sum=0;
	for(int i=1;i<=m;i++){
		if(find(e[i].u)!=find(e[i].v)){
			fa[find(e[i].u)]=fa[find(e[i].v)];
			sum+=i;
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) vis[j]=0;
		cnt=0;
		DFs(i); 
		if(cnt==sum) fl[i]=1;
	}
	for(int i=1;i<=n;i++){
		cout<<fl[i];
	}
	cout<<"\n";
}
int main(){
	fill();
	T=rd();
	while(T--){
		n=rd(),m=rd();
		if(n<=5000){case1();continue;}
		if(n==m){case2();continue;}
		else{case3();continue;}
	}
	return 0;
}
