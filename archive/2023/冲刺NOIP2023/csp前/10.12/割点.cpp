#include <bits/stdc++.h>
#define ll long long
const int DEBUG=0;
#define debug if(DEBUG==1)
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
const int N=2e4+400;
int cut[N];
int dfn[N],low[N],cnt;
vector<int>s[N];
void tarjan(int x,int rt){
	dfn[x]=low[x]=++cnt;
	int son=0;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(!dfn[y]) {
			son++;
			tarjan(y,rt);
			low[x]=min(low[x],low[y]);		
			if(low[y]>=dfn[x]&&x!=rt) cut[x]=1;
		}else{
			if(dfn[y]>=dfn[x]) low[x]=min(low[x],dfn[y]);
		}
	}
	if(x==rt&&son>=2) cut[x]=1;
}
int main(){
	//fil();
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		if(!dfn[i])	 tarjan(i,i);
	}
	int tot=0;
	for(int i=1;i<=n;i++) {
		if(cut[i]) tot++;
	}
	cout<<tot<<endl;
	for(int i=1;i<=n;i++) {
		if(cut[i]) printf("%d ",i);
	}
	return 0;
}
