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
const int N=1e5+50,S=26;
int trans[N][S];
int fail[N],cnt,_dfn,dfn[N],id[N],siz[N];
vector<int>v[N],g[N];
void build() {
	queue<int>q;
	for(int i=0;i<S;i++) 
		if(trans[0][i]) q.push(trans[0][i]),v[0].push_back(trans[0][i]);
	while(!q.empty()) {
		int x=q.front();q.pop();
		g[fail[x]].push_back(x);
		for(int i=0;i<S;i++) {
			if(trans[x][i]) v[x].push_back(trans[x][i]),fail[trans[x][i]]=trans[fail[x]][i],q.push(trans[x][i]);
			else trans[x][i]=trans[fail[x]][i];
		}
	}
}
void dfs(int x) {
	dfn[x]=++_dfn,siz[x]=1;
	for(int y:g[x]) {
//		cout<<x<<" "<<y<<endl;
		dfs(y);
		siz[x]+=siz[y];
	}
//	cout<<x<<" "<<siz[x]<<endl;
}
struct bit{
	#define lowbit(x) (x&-x)
	int t[N];
	void upd(int x,int k) {
		while(x<=_dfn) t[x]+=k,x+=lowbit(x);
	}
	int qry(int x) {
		int ans=0;
		while(x) ans+=t[x],x-=lowbit(x);
		return ans;
	}
}t;
vector<pii>qry[N];
int ans[N];
void dfs2(int x) {
	t.upd(dfn[x],1);
	for(pii a:qry[x]) {
		ans[a.se]=t.qry(dfn[id[a.fi]]+siz[id[a.fi]]-1)-t.qry(dfn[id[a.fi]]-1);
	}
	for(int y:v[x]) {
		dfs2(y); 
	}
	t.upd(dfn[x],-1);
}
char s[N];
int main(){
//	fil();
	scanf("%s",s+1);
	int n=strlen(s+1);
	int u=0,ct=0;
	stack<int>st;
	st.push(0);
	for(int i=1;i<=n;i++) {
		if(s[i]=='P') {
			id[++ct]=u;
		}
		else if(s[i]=='B') {
			st.pop();
			u=st.top();
		}
		else{
			int c=s[i]-'a';
			if(!trans[u][c]) trans[u][c]=++cnt;
			u=trans[u][c];			st.push(u);

		}
	}
	build();
	dfs(0);
	int m=read();
	for(int i=1;i<=m;i++) {
		int x=read(),y=read();//y>x
		qry[id[y]].push_back(pii(x,i));
	}
	dfs2(0);
	for(int i=1;i<=m;i++) {
		cout<<ans[i]<<"\n";
	}
	return 0;
}


