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
const int N=1e3+100;
struct node{
	int w,s,v;
}a[N];
int f[N][N*22];
signed main(){
//	fil();
	//i on j
	// s_j-a_i>s_i-a_j
	// s_j+a_j>s_i+a_i
	int n=read();
	for(int i=1;i<=n;i++) {
		int w=read(),s=read(),v=read();
		a[i]=node{w,s,v};
	}
	sort(a+1,a+1+n,[](node x,node y) {
	if(x.s+x.w==y.s+y.w) {
		return x.s<y.s;
	}
	return x.s+x.w<y.s+y.w;
});
	int m=2e4,ans=0;
	for(int i=1;i<=n;i++) {
//		cout<<a[i].w<<" "<<a[i].s<<" "<<a[i].v<<endl;
		for(int j=0;j<a[i].w;j++) f[i][j]=f[i-1][j];
		for(int j=a[i].w;j<=min(m,a[i].s+a[i].w);j++) {
			f[i][j]=max(f[i-1][j],f[i-1][j-a[i].w]+a[i].v);
			ans=max(ans,f[i][j]);
		}
		for(int j=min(m,a[i].s+a[i].w)+1;j<=m;j++) f[i][j]=f[i-1][j];
	}
	cout<<ans;
	return 0;
}

