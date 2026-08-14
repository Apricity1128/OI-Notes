#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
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
int n;
const int N=1e5+500,mod=1e9+7;
vector<int>s[N];
int siz[N],s0[N];
void dfs(int x,int fa) {
	siz[x]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
}
bool cmp(int a,int b) {
	return siz[a]<siz[b];
}
int _mid,bian;
void dfs2(int x,int fa) {
	int sum=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs2(y,x);
		if(siz[y]<_mid) {
			sum+=siz[y];
		}else{
			bian++;
		}
	}
	siz[x]=sum;
}
int check(int mid) {
	_mid=mid,bian=0;
	dfs2(1,0);
	int x=siz[1];for(int i=1;i<=n;i++) siz[i]=s0[i];
	if(x<mid) return bian-1;
	
	return bian;
}
void work() {
	n=read();
	int k=read();
	for(int i=1;i<=n;i++) s0[i]=siz[i]=0,s[i].clear();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	dfs(1,0);
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),cmp);
	}
	for(int i=1;i<=n;i++) s0[i]=siz[i];
	int l=1,r=n,res=1;
	while(l<=r) {
		int mid=l+r>>1;
		if(check(mid)>=k) {
			res=mid;
			l=mid+1;
		} else{
			r=mid-1;
		}
	}
	cout<<res<<endl;
}
signed main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}

