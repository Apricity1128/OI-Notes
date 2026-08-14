#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
int n,a[N]; 
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
int f[N];
int maxx;
void init(){
	for(int i=1;i<=n;i++) f[i]=i;
}
int find(int x){
	if(f[x]==x) return x;
	else return f[x]=find(f[x]);
}
int merge(int a,int b){
	int x=find(a),y=find(b);
	if(x==y) return false;
	else {
		f[x]=y;
		return 1;
	}
}
const int SN=4e3;
vector<int> cnt[SN];
struct E{
	int u,v,w;
}edge[N];
//int edge[N];
bool cmp(E a,E b){
	return a.w>b.w;
}
int kru(){
	int cnt=0;
	for(int i=1;i<=n;i++) {
		for(int j=i+1;j<=n;j++) {
			edge[++cnt].u=i,edge[cnt].v=j,edge[cnt].w=__gcd(a[i],a[j]); 
		}
	}
	init();
	int sum=0;
	sort(edge+1,edge+1+cnt,cmp);
	for(int i=1;i<=cnt;i++) {
		int u=edge[i].u,v=edge[i].v,w=edge[i].w;
		if(merge(u,v)) sum++;
		if(sum==n-1) {
			return w;
		}
	}
}
int main(){
	n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	cout<<kru();
	return 0;
}
