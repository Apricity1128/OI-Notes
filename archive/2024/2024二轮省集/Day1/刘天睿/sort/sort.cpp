#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("sort.in","r",stdin);
	freopen("sort.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=15;
int a[N],b[N],f[N];
vector<int>son[N];
vector<int>ans;
int n;
void dfs(int len,vector<int>v,vector<int>p) {
	if(len==n+1) {
		for(int i=1;i<v.size();i++) if(v[i]!=i) return ;
		ans=p;
		return ; 
	}
	for(int x:son[len]) {
		vector<int>c=v;
		p.push_back(x);
		swap(c[len],c[x]);
		dfs(len+1,c,p);
		p.pop_back();
	}
}
void work() {
	n=read();
	vector<int>v(n+1),d;
	for(int i=1;i<=n;i++) a[i]=read(),v[i]=a[i],son[i].clear();
	for(int i=1;i<=n;i++) f[i]=read();
	for(int i=1;i<=n;i++) {
		int x=i;
		while(x) son[x].push_back(i),x=f[x];
	}
	ans.clear();
	dfs(1,v,d);
	if(ans.empty()) return puts("NO"),void();
	puts("YES");
	for(int x:ans) printf("%d ",x);
	printf("\n");
}
int main() {
	fil();
	int T=read();while(T--) work();
	return 0;
}

