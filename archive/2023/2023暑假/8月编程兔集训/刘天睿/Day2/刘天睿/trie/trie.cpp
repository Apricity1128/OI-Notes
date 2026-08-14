#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
const int N=2e5+100;
void fil(){
	freopen("trie.in","r",stdin);
	freopen("trie.out","w",stdout);
	return ;
}
int f[N],cntt,dfn[N],siz[N];
struct node{
	int v,w;
};
vector<node>s[N];
void dfs1(int x,int fa,int c){
	dfn[x]=++cntt;
	f[x]=fa;
	siz[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,z=s[x][i].w;
		if(y==fa) continue;
		
		dfs1(y,x,z);
		siz[x]+=siz[y]; 
	}
}
int n;
int cf[N],a[N];
void modify(int l,int r,int k){
	if(l>r) return ;
	cf[l-1]--,cf[r]++;
//	cout<<l<<" "<<r<<" "<<k<<endl;
//	for(int i=l;i<=r;i++) {
//		a[i]+=k;
//	}
	return ;
}
priority_queue<int>q;
void dfs2(int x,int fa,int c){
	if(a[dfn[x]]>=0) {
		q.push(-x);
//		cout<<x<<" ";
	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,z=s[x][i].w;
		if(y==fa) continue;
		dfs2(y,x,z);
	}	
}
int main() {
//	fil();
//	cout<<6;
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		char c;
		cin>>c;
		s[u].push_back(node{v,c-'a'+1});
		s[v].push_back(node{u,c-'a'+1});
	}
	dfs1(1,0,0);
	vector<int> cnt[N];
	for(int i=1;i<=n;i++){
		for(int j=0;j<s[i].size();j++) {
			int v=s[i][j].v,w=s[i][j].w;
			cnt[w].push_back(v);
		}
		for(int j=0;j<s[i].size();j++) {
			int v=s[i][j].v,w=s[i][j].w;
			if(cnt[w].size()==2) {
				
				int x=cnt[w][0],y=cnt[w][1];				
//cout<<i<<"## "<<x<<" "<<y<<" "<<endl;
				if(y==f[i]) swap(x,y);
				if(x==f[i]) {
					//modify: [dfn[i],dfn[y]-1],[dfn[y]+siz[y],dfn[i]+siz[i]-1]
					modify(dfn[i],dfn[y]-1,-1);
					modify(dfn[y]+siz[y],dfn[i]+siz[i]-1,-1);
					
				}else{
					if(dfn[x]>dfn[y]) swap(x,y);
					//modify: [dfn[1],dfn[x]-1],[dfn[x]+siz[x],dfn[y]-1],[dfn[y]+siz[y],cnt]
					modify(dfn[1],dfn[x]-1,-1);
					modify(dfn[x]+siz[x],dfn[y]-1,-1);
					modify(dfn[y]+siz[y],cntt,-1);			
				}
				cnt[w].clear();
			}
			if(cnt[w].size()>=3){
				cout<<0<<endl;
				return 0;
			}
		}
		for(int j=0;j<s[i].size();j++) cnt[s[i][j].w].clear();
	}
	int sum=0;
	for(int i=0;i<=n;i++) {
		a[i]=sum; 
		sum+=cf[i];

	}
	dfs2(1,0,0);
//	return 0;
	cout<<q.size()<<endl;
	while(!q.empty()) {
		printf("%d ",-q.top());
		q.pop();
	}
	return 0;
}

