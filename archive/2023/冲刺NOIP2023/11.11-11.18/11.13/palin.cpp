#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ex_palin2.in","r",stdin);
	freopen("palin.out","w",stdout);
}
const int N=1e5+155;
int n,q;
struct dsu{
	int f[N],siz[N];
	void init() {
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	void merge(int u,int v){
		int x=find(u),y=find(v);
		if(x==y) return ;
		if(siz[x]<siz[y]) swap(x,y);
		f[y]=x;
		siz[x]+=siz[y];
		return ;
	}
}d;
void work1() {
	for(int i=1;i<=q;i++) {
		int op=read();
		if(op==1) {
			int l=read(),r=read();
			int mid=(l+r)/2;
			if((r-l+1)%2==1) {
				for(int j=l;j<mid;j++) {
					d.merge(j,r-(j-l));
				}
			}else{
				for(int j=l;j<=mid;j++) {
					d.merge(j,r-(j-l));
				}
			}
		}else{
			int a=read(),b=read(),x=read(),y=read();
			if(b-a+1!=y-x+1) {
				puts("Not equal");
				continue;
			} 
			int delta=x-a,tag=1;
			for(int j=a;j<=b;j++) {
				if(d.find(j)!=d.find(j+delta)) {
					tag=0;
					break;
				} 
			}
			if(tag==1) {
				puts("Equal");
			}else{
				puts("Unknown");
			}
		}
	}
}
int main(){
//	fil();
	n=read(),q=read();
	d.init();
	if(n<=5000) work1();
	return 0;
}
