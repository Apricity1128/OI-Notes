#include <bits/stdc++.h>
#define ll long long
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
int n,k;const int N=5e5+5;
vector<int>s[N];
int dep[N],cnt,f[N];
void dfs(int x,int fa) {
	dep[x]=dep[fa]+1;
	int mx=dep[x];
	for(int y:s[x]) {
//		if(y==fa) continue;
		dfs(y,x);
		mx=max(mx,dep[y]);		
	}
	if(x==1) return ; 
	if(mx-dep[x]==k-1&&(f[x]!=1)) {
		cnt++;
		dep[x]=-1999;
	}else{
		dep[x]=mx;
	}
}
int main(){
//	fil();
	n=read(),k=read();
	for(int i=1;i<=n;i++) {
		f[i]=read();
	}
	if(f[1]!=1) cnt++;
	for(int i=2;i<=n;i++) {
		s[f[i]].push_back(i);
	}
	dfs(1,0);
	cout<<cnt<<endl;
	return 0;
}

