#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("constructure.in","r",stdin);
	freopen("constructure.out","w",stdout);
}
const int M=4e5+100,N=4e5+100;
struct edge{
	int u,v,w;
}e[M];
bool cmp(edge a,edge b){
	return a.w<b.w;
}
int f[N];
int find(int x){
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
} 
vector<int>ans;
signed main(){
	fil();
	int n=read(),m=read(),k=read(),z=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		e[i]=edge{u,v,w};
	} 
	sort(e+1,e+1+m,cmp);
	for(int i=1;i<=n;i++) f[i]=i;
	for(int i=1;i<=m;i++) {
		int u=find(e[i].u),v=find(e[i].v),w=e[i].w;
		if(u==v) continue;
		f[u]=v;
		ans.push_back(w);
	}
	int sum=0;
	for(int i=n-2;i>=0;i--) {
		if(ans[i]>z&&k) {
			k--;
			ans[i]=z;
			sum+=z;
		}else{
			sum+=ans[i];
		}
	} 
	
	cout<<sum<<endl;
	return 0;
}
