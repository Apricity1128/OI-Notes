#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
} 
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
} 
int n,m;
struct node{
	int v,w;
};
void dfs(int x,int fa) {
	siz[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
		if(siz[y]%2==0) {
			v.push_back();
		}
	}
}

int main() {
//	fil();
	n=read(),wmax=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	
	return 0;
}
