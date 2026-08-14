#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
struct edge{
	int u,v,w;
};
bool cmp(edge a,edge b) {
	return a.w<b.w;
}
int n,m;
const int N=1e4+100;
edge b[N],c[N];
int f[N],siz[N];
void init() {
	for(int i=1;i<=n+m+10;i++) f[i]=i,siz[i]=1;
}
int find(int x){
	if(f[x]==x) return x;
	else return f[x]=find(f[x]);
}
int kru() {
	int cnt=0,ans=0;
	init();
	for(int i=1;i<=m+n;i++) {
		int u=b[i].u,v=b[i].v,w=b[i].w;
//		cout<<u<<" "<<v<<" "<<w<<endl;
		int x=find(u),y=find(v);
		if(x!=y) {
			if(siz[x]>siz[y]) swap(x,y);
			f[x]=y;
			siz[y]+=siz[x];
			cnt++;			ans+=w;
			if(cnt==n) return ans;
		}
	}
	return -1;
}
int a[N];
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=edge{1,i+1,a[i]};
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		b[n+i]=edge{u+1,v+1,w};
	}
	sort(b+1,b+1+m+n,cmp);
	cout<<kru()<<endl;
	int q=read();
	for(int i=1;i<=q;i++) {
		int x,y;
		x=read()+1,y=read();
		bool tag=0;
		for(int j=1,cnt=0;j<=m+n;j++) {
			if(b[j].u==1&&b[j].v==x) {	
			}else{
				if(!tag&&b[j].w>=y) {
					c[++cnt]=edge{1,x,y};
					tag=1;
				}
				c[++cnt]=b[j];
			}
		}
		for(int j=1;j<=n+m;j++) {
			b[j]=c[j];
		}
		printf("%d\n",kru());
	}
	return 0;
}
