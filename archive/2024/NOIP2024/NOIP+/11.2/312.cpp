#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
//corner case?
const int N=5e5+500;
int n,a[N],cnt[N];
int f[N],val[N];
//int qry(int x) {
//	while(x) ans+=t[x];
//}
int find(int x) {
	if(f[x]==x) return f[x];
	return f[x]=find(f[x]);
}
void merge(int u,int v) {
//	cout<<u<<" "<<v<<"\n";
	int x=find(u),y=find(v);
	if(x==y) return ;
	f[x]=y;
	val[y]=max(val[x],val[y]);
//	cout<<"!"<<val[x]<<"\n";
}
vector<int>vec[N];
void work() {
	n=read();
	for(int i=1;i<=n;i++) vec[i].clear();
	for(int i=1;i<=n;i++) a[i]=read(),vec[a[i]].push_back(i);
	int mx=0;
	for(int i=1;i<=n;i++) f[i]=i,mx=max(mx,a[i]),val[i]=mx;
	mx=0;
	for(int i=1;i<=n;i++) {
		mx=max(mx,a[i]);
		if(mx!=a[i]) merge(i,vec[mx][0]);
	}
	for(int i=a[n]+1;i<=n;i++) {
		for(int x:vec[i]) merge(x,n);
	}
	int mn=a[n];
	for(int i=n-1;i>=1;i--) {
		if(a[i]<mn) {
			for(int j=a[i]+1;j<=mn;j++) {
				for(int x:vec[j]) {
					if(x<i) merge(x,i);
				}
			}
			mn=a[i];
		}
	}
//	cout<<endl;
	for(int i=1;i<=a[1]-1;i++) {
		for(int x:vec[i]) merge(x,1);
	}
	mx=a[1];
	for(int i=2;i<=n;i++) {
		if(a[i]>mx) {
			for(int j=mx;j<=a[i]-1;j++) {
				for(int x:vec[j]) if(x>i) merge(x,i);
			}
			mx=a[i];
		}
	}
	
	
	for(int i=1;i<=n;i++) {
		cout<<val[find(i)]<<" ";
	}
	cout<<"\n";
	return ;
}
signed main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}


