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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=6e3+50;
int trans[N][26];
int fail[N],ed[N];
int cnt;
void insert(char *s) {
	int n=strlen(s+1);
	int u=0;
	for(int i=1;i<=n;i++) {
		if(!trans[u][s[i]-'A']) trans[u][s[i]-'A']=++cnt;
//		ed[trans[u][s[i]-'A']]+=ed[u];
		u=trans[u][s[i]-'A'];
	}
//	cout<<"ed:"<<u<<"\n";
	ed[u]=1;
	return ;
}
void build() {
	queue<int>q;
	for(int i=0;i<26;i++) {
		if(trans[0][i]) q.push(trans[0][i]);
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		ed[x]|=ed[fail[x]];
		for(int i=0;i<26;i++) {
			if(trans[x][i]) {
				fail[trans[x][i]]=trans[fail[x]][i],q.push(trans[x][i]);
			}else trans[x][i]=trans[fail[x]][i];
		}
	}
}
int n,m;
int ans;
int dp[200][N];
char s[N];
const int mod=1e4+7;
signed main(){
//	fil();
	n=read(),m=read();
	int _26=1;
	for(int i=1;i<=n;i++) {
		scanf("%s",s+1);
		insert(s);
	}
	for(int i=1;i<=m;i++) _26=_26*26%mod;
	build();
	dp[0][0]=1;
	for(int len=0;len<m;len++) {
		for(int u=0;u<=cnt;u++) {
			for(int i=0;i<26;i++) {
				if(!ed[trans[u][i]]) dp[len+1][trans[u][i]]=(dp[len+1][trans[u][i]]+dp[len][u])%mod/*printf("%d ",dp[len+1][trans[u][i]])*/;
			}
		}
	}
	for(int u=0;u<=cnt;u++) {
		ans+=dp[m][u];ans%=mod;
	}
//	cout<<ans<<endl;
	cout<<(_26-ans+mod)%mod<<endl;
	
	return 0;
}

