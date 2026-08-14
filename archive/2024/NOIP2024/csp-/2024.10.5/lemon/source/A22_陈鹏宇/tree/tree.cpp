#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
using namespace std;
const long long N=1e5+5;
long long T,n,m,u,v,f[5005],ans=0,ans1=0;
vector<long long > e[5005];
struct stu{
	int a1,a2;
}a[N];
bool vis[5005];
long long read1(){
	long long ina=0;
	bool flag=0;
	char c=getchar();
	if(c=='-'){
		flag=1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		ina*=10;
		ina+=(c-'0');
		c=getchar();
	} 
	if(flag){
		ina=ina*(-1);
	}
	return ina;
}
void dfs(int u){
	vis[u]=1;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(vis[v]==0){
			dfs(v);
			ans1++;
		}
	}
	return ;
}
void mst1(int u){
	memset(vis,0,sizeof vis);
	dfs(u);
	return ;
} 
int Find(int x){
	if(f[x]==x){
		return x;
	} 
	return f[x]=Find(f[x]);
}
void kru(){
	for(int i=1;i<=n;i++){
		f[i]=i;
	}
	for(int i=1;i<=m;i++){
		long long xx=Find(a[i].a1),yy=Find(a[i].a2);
		if(xx!=yy) {
			f[xx]=yy;
			ans+=1;
			if(ans==n-1){
				return ;
			}
		}
	}
	return ;
}
int main(){
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
	scanf("%lld",&T);
	while(T--){
		ans=0;
		for(int i=1;i<=n;i++){
			e[i].clear();
		}
		scanf("%lld%lld",&n,&m);
		for(int i=1;i<=m;i++){
			scanf("%lld%lld",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
			a[i].a1=u,a[i].a2=v;
		}
		kru();
		for(int i=1;i<=n;i++){
			ans1=0;
			mst1(i);
			if(ans1==ans){
				printf("1");
			}
			else{
				printf("0");
			} 
		}
		printf("\n");
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
