#include <bits/stdc++.h>
#define ll long long
const int DEBUG=0;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
//	freopen("tribool4.in","r",stdin);
//	freopen("tribool.out","w",stdout);
}
const int N=2e5+500,T=2e5+1,F=2e5+2,U=2e5+3;

int trans(int a) {
	if(a==T) return F;
	if(a==F) return T;
	if(a==U) return U;
	else return -a;
}
int x[N];
struct dsu{
	int f[N],siz[N];
	void init(int n) {
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	} 
	void merge(int u,int v) {
		int a=find(u),b=find(v);
		if(a==b) return ;
		if(siz[a]>siz[b]) swap(a,b);
		f[a]=b;
		siz[b]+=siz[a];
	}
}d;
int sure[N];
vector<int>s[N];
void work() {
	int n=read(),m=read();
	for(int i=1;i<=2*n;i++) x[i]=i,sure[i]=0;
	for(int i=1;i<=2*n;i++) s[i].clear(); 
	for(int i=1;i<=m;i++) {
		char v;
		scanf(" %c",&v);
		if(v=='+'||v=='-') {
			int u=read(),p=read();//u=v;
			if(v=='+') x[u]=x[p];
			else x[u]=trans(x[p]);
		}else{
			int t=read();
			if(v=='T') x[t]=T;
			if(v=='F') x[t]=F;
			if(v=='U') x[t]=U;
		}
	}
	d.init(2*n); 
	for(int i=1;i<=n;i++) {
		if(x[i]>=1&&x[i]<=n) {
			d.merge(i,x[i]);
			d.merge(n+i,n+x[i]);
		} else if(x[i]<0){
			x[i]=-x[i];
			d.merge(i,n+x[i]);
			d.merge(n+i,x[i]);
		}
	}
	for(int i=1;i<=n;i++) {
		if(d.find(i)==d.find(n+i)) sure[i]=1;
		s[d.find(i)].push_back(i);
		s[d.find(n+i)].push_back(n+i);
	}
	for(int i=1;i<=2*n;i++) {
		if(d.find(i)==i) {
			bool tagU=0,tagT=0,tagF=0;
			for(auto j:s[i]) {
				if(x[(j>n?j-n:j)]==U||sure[j]) {
					tagU=1;
					break;
				}  
			}
			if(tagU||(tagT&&tagF)) {
				for(auto j:s[i]) {
					sure[j]=1;
				}
			}
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		if(sure[i]==0&&sure[n+i]==0) ans++;
	}
	cout<<n-ans<<endl;
	return ;
}
int main(){
	fil();
	int c=read(),t=read();
	while(t--) work();
	return 0;
}

