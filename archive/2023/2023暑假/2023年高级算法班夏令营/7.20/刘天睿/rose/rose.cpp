#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+100;
ll read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
int f[N],dep[N],kfa[N],id[N];
int cnt,siz[N];
void dfs1(int x,int fa){
	f[x]=fa;
	id[x]=++cnt;
	siz[x]=1;
	dep[x]=dep[fa]+1; 
	if(ls[x]) {
		dfs1(ls[x],x);
		siz[x]+=siz[ls[x]];
	}
	if(rs[x]){
		dfs1(rs[x],x);
		siz[x]+=siz[ls[x]];
	}
} 
void dfs2(int x){
	if(dep[x]==m) {
		kfa[x]=1;
	}
	if(dep[x]>m) {
		if(id[x]<=id[kfa[fa[x]]]+siz[ls[kfa[fa[x]]]] ) //x在kfa左子树
			kfa[x]=ls[kfa[fa[x]]];
		else 
			kfa[x]=rs[kfa[fa[x]]];
	}
	if(ls[x]) dfs2(ls[x]);
	if(rs[x]) dfs2(rs[x]);
}
void dfs3(int x){
	if()
}
int main(){
	
	return 0;
}

