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
void solve(int l,int r) {
	int mid=l+r>>1;
	for(int i=1;i<=n;i++) {
		dij(id(i,mid));
		for(int j=1;j<=q;j++) {
			ans[j]=min(ans[j],d[]);
		}
	}
}
int main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m-1;j++) {
			int w=read();
			s[id(i,j)].push_back(node{id(i,j+1),w});
			s[id(i,j+1)].push_back(node{id(i,j),w}); 
		} 
	}
	for(int i=1;i<n;i++) {
		for(int j=1;j<=m;j++) {
			int w=read();
			s[id(i,j)].push_back(node{id(i+1,j),w});
			s[id(i+1,j)].push_back(node{id(i,j),w});
		}
	}
	if(n<=m) {
		solve(1,m);
	}
	return 0; 
}

