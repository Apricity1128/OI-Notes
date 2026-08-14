#include <bits/stdc++.h>
#define int long long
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
const int N=3e6+50,S=26;
int trans[N][S];
int fail[N],cnt,_dfn;
struct bit{
	#define lowbit(x) (x&-x)
	int t[N];
	void upd(int x,int k) {
		while(x<=_dfn) t[x]+=k,x+=lowbit(x);
	}
	int qry(int x) {
		int ans=0;
		while(x) ans+=t[x],x-=k;
		return ans;
	}
	void modify(int l,int r,int k) {
		upd(l,k);upd(r+1,-k);
	}
}t;
char s[N];
vector<int>g[N];
int id[N],dfn[N];
int insert(char *s) {
	int n=strlen(s+1);
	int u=0;
	for(int i=1;i<=n;i++) {
		int c=s[i]-'a';
		if(trans[u][c]==0) trans[u][c]=++cnt;
		u=trans[u][c];
	}
	return u;
}
void build() {
	queue<int>q;
	for(int i=0;i<S;i++) if(trans[0][i]) q.push(trans[0][i]);
	while(!q.empty()) {
		int x=q.front();q.pop();
		g[fail[x]].push_back(x);
		for(int i=0;i<S;i++) {
			if(trans[x][i]) fail[trans[x][i]]=trans[fail[x]][i],q.push(trans[x][i]);
			else trans[x][i]=trans[fail[x]][i];
		}
	}
}
int siz[N];
void dfs(int x,int fa) {
	dfn[x]=++_dfn,siz[x]=1;
	for(int y:g[x]) {
		if(y==fa) continue;
		dfs(y,x);
	}
}

int ask(char *s) {
	int n=strlen(s+1),u=0,ans=0;
	puts("ask");
	for(int i=1;i<=n;i++) {
		int c=s[i]-'a';
		cout<<c<<endl;
		u=trans[u][c];
		cout<<dfn[u]<<endl;
		ans+=t.qry(dfn[u]);
		cout<<"u:"<<u<<endl;
	}
	return ans;
}
int ins[N];
signed main(){
//	fil();
	int


