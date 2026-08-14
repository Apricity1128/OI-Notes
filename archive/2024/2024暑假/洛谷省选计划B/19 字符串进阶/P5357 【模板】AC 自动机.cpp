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
const int S=26,N=2e6+5;
char s[N];
int trans[N][S],ed[N],id[N],fail[N];
int cnt=0;
int insert(char *s) {
	int n=strlen(s+1);
	int u=0;
	for(int i=1;i<=n;i++) {
		if(trans[u][s[i]-'a']) u=trans[u][s[i]-'a'];
		else {
			trans[u][s[i]-'a']=++cnt;u=cnt;
		}
	}
	return u;
}
vector<int>g[N];
void build() {
	queue<int>q;
	for(int i=0;i<26;i++) if(trans[0][i]) q.push(trans[0][i]);
	while(!q.empty()) {
		int x=q.front();q.pop();
		g[fail[x]].push_back(x);
		for(int i=0;i<26;i++) {
			if(trans[x][i]) fail[trans[x][i]]=trans[fail[x]][i],q.push(trans[x][i]);
			else trans[x][i]=trans[fail[x]][i];
		} 
	} 
}
void dfs(int x,int fa) {
	for(int y:g[x]) {
		if(y==fa) continue;
		dfs(y,x);
		ed[x]+=ed[y];
	}
}
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",s+1);
		id[i]=insert(s);
	}
	scanf("%s",s+1);
	int m=strlen(s+1);
	int u=0;
	build();
	for(int i=1;i<=m;i++) {
		u=trans[u][s[i]-'a'];
		ed[u]++;
	}
	dfs(0,-1);
	for(int i=1;i<=n;i++) {
		cout<<ed[id[i]]<<"\n";
	}
	return 0;
}

