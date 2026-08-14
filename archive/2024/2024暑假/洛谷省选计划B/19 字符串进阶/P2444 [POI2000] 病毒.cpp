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
	freopen("P3121_2.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=3e6+50;
int trans[N][26];
int fail[N],ed[N];
int cnt;
void insert(char *s) {
	int n=strlen(s+1);
	int u=0;
	for(int i=1;i<=n;i++) {
		if(!trans[u][s[i]-'a']) trans[u][s[i]-'a']=++cnt;
//		ed[trans[u][s[i]-'A']]+=ed[u];
		u=trans[u][s[i]-'a'];
	}
//	cout<<"ed:"<<u<<"\n";
	ed[u]=n;
	return ;
}
void build() {
	queue<int>q;
	for(int i=0;i<26;i++) {
		if(trans[0][i]) q.push(trans[0][i]);
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		ed[x]+=ed[fail[x]];
		for(int i=0;i<26;i++) {
			if(trans[x][i]) {
				fail[trans[x][i]]=trans[fail[x]][i],q.push(trans[x][i]);
			}else trans[x][i]=trans[fail[x]][i];
		}
	}
}
int n,m;
vector<char>ans;;
char s[N];
int ins[N],vis[N],pos[N];
const int mod=1e4+7;
void dfs(int x) {
	vis[x]=1;
	ins[x]=1;
	for(int i=0;i<26;i++) {
		dfs(trans[x][i]);
	}
	ins[x]=0;
}
char t[N];
signed main(){
	fil();
	scanf("%s",t+1);
	n=read();
	int _26=1;
	for(int i=1;i<=n;i++) {
		scanf("%s",s+1);
		insert(s);
	}
	build();
	int m=strlen(t+1),u=0;
	stack<int>T;
	T.push(0);
	for(int i=1;i<=m;i++) {
		T.push(i);
		u=trans[u][t[i]-'a'];
		pos[i]=u;
		if(ed[u]) {
			for(int j=1;j<=ed[u];j++) T.pop();
			u=pos[T.top()];
//			u=pos[i-ed[u]];
		}
		pos[i]=u;
	}
	stack<int>st;
	while(!T.empty()) {
		ans.push_back(t[T.top()]);
		T.pop();
	}
	for(int i=ans.size()-2;i>=0;i--) cout<<ans[i];
	return 0;
}

