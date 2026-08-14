#include<bits/stdc++.h>
#define db if(0)
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int N=1e5+505;
int c[N];
int son[N],siz[N];
vector<int>s[N];
void dfs1(int x,int fa){
	siz[x]=1;
	int maxson=-1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>=maxson) {
			maxson=siz[y];
			son[x]=y;
		}
	}	
db	cout<<x<<" "<<son[x]<<endl;

} 
int t[N];
int ans[N];
void calc(int rt,int x,int fa){
db	if(rt==2) cout<<"Cr"<<x<<endl;;
	if(t[c[x]]==0) ans[rt]++;
	t[c[x]]++;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa||y==son[rt]) continue;
		calc(rt,y,x);
	}
	
}
void init(int x,int fa){
	t[c[x]]--;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		init(y,x);
	}
}
int n;
void dfs2(int x,int fa){

	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa||y==son[x]) continue;		
		dfs2(y,x);
		if(y!=son[x]) init(y,x);
	}
	if(son[x])dfs2(son[x],x);
	ans[x]+=ans[son[x]];
db	cout<<x<<endl;
db	for(int i=1;i<=n;i++) cout<<t[i]<<" ";
db	cout<<endl;
	calc(x,x,fa);
db	cout<<x<<endl;
db	for(int i=1;i<=n;i++) cout<<t[i]<<" ";
db	cout<<endl;
}
int main() {
	//fil();
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		c[i]=read();
	}
	dfs1(1,0);
	dfs2(1,0);
	int m=read();
	for(int i=1;i<=m;i++) {
		printf("%d\n",ans[read()]);
	}
	return 0;
}

