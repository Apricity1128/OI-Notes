#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=2e5+100;
int f[N];
int n,m,k;
void init(){
	for(int i=1;i<=n;i++) f[i]=i;
//	return 0;
}
struct node{
	int v,w;
};
int find(int x){
	if(f[x]==x) return x;
	else return f[x]=find(f[x]);
}
const int M=2e5+100;
struct edge{
	int u,v,w;
}e[M];
ll kru(){
	init();
	ll ans=0,maxx=0;
	for(int i=1;i<=m;i++) {
		int u=find(e[i].u),v=find(e[i].v),w=e[i].w;
		if(w>=k) {
			f[u]=v;
			ans+=(w-k);
			break;
		}
	}
	for(int i=1;i<=m;i++){
		ll u=find(e[i].u),v=find(e[i].v),w=e[i].w;
		if(u==v) continue;
		f[u]=v;
		if(w<=k) {
			maxx=max(maxx,w);
		}else{
			ans+=(w-k);
		}
	}
	if(ans!=0) return ans;
	else return k-maxx;
}
ll kru2(){
	init();
	ll ans=0,maxx=0;
	for(int i=m;i>=1;i--) {
		ll u=find(e[i].u),v=find(e[i].v),w=e[i].w;
		if(w<=k) {
			f[u]=v;
			maxx=max(maxx,w);
			break;
		}
	}
	for(int i=1;i<=m;i++){
		ll u=find(e[i].u),v=find(e[i].v),w=e[i].w;
		if(u==v) continue;
		f[u]=v;
		if(w<=k) {
			maxx=max(maxx,w);
		}else{
			ans+=(w-k);
		}
	}
	if(ans!=0) return ans;
	else return k-maxx;
}
bool cmp(edge a,edge b){
	return a.w<b.w;;
}
vector<node>s[N];
int main(){
int T;
cin>>T;
	while(T--){
		cin>>n>>m>>k;
		for(int i=1;i<=m;i++){
			int u,v,w;
			scanf("%d%d%d",&u,&v,&w);
			e[i]=edge{u,v,w};
//			s[u].push_back(node{v,w});
//			s[v].push_back(node{u,w});
		}
		sort(e+1,e+1+m,cmp);
		init();
		ll ans1=kru(),ans2=kru2();
		//把比
//		cout<<ans1<<" "<<ans2<<endl;
		cout<<min(ans1,ans2)<<endl;
		
//		for(int i=1;i<)
	}
	return 0;
}
