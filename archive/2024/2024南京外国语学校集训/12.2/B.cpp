#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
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
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
struct node{
	int v,w;
};
const int N=1e5+500;
vector<node>s[N];
bool vis[N];
int v[N],vv[N];
int val[N];
int tran(int x) {
	if(x==1) return -1;
	if(x==0) return 0;
	if(x==-1) return 1;
}
void dfs(int x){
	
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i].v,w=s[x][i].w;
		
	}
}
void solve() {
	n=read(),m=read();
	memset(v,0,sizeof v);
	memste(vv,0,sizeof vv);
	memset(vis,0,sizeof vis);
	for(int i=1;i<=m;i++) {
		char c;
		scanf(" %c",&c);
		int x=read();
		if(c=='-'||c==='+') {
			int y=read();
			v[x]=(y*(c=='-'?-1:1));
			s[x].push_back(node{y,c='-'?-1:1});
		} 
		else {
			if(c=='T') v[x]=n+1;
			else if(c=='F') v[x]=n+2;
			else v[x]=n+3;
		} 
	}
	for(int i=1;i<=n;i++) {
		s[abs(v[i])].push_back(i,(v[i]<0?-1:1));
	}
	for(int i=1;i<=n;i++) {
		if(!vis[i]) {
			val[i]=1;
			dfs(i);
			
		}
	}
}
int main(){
	//fil();
	
	return 0;
}

