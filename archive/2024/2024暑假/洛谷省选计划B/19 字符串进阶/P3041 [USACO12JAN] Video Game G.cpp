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
const int N=2e3+50;
int trans[N][3];
int fail[N],ed[N];
int cnt;
void insert(char *s) {
	int n=strlen(s+1);
	int u=0;
	for(int i=1;i<=n;i++) {
		if(!trans[u][s[i]-'A']) trans[u][s[i]-'A']=++cnt;
		u=trans[u][s[i]-'A'];
	}
	ed[u]++;
	return ;
}
void build() {
	queue<int>q;
	for(int i=0;i<3;i++) {
		if(trans[0][i]) q.push(trans[0][i]);
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		ed[x]+=ed[fail[x]];
		for(int i=0;i<3;i++) {
			if(trans[x][i]) {
				fail[trans[x][i]]=trans[fail[x]][i],q.push(trans[x][i]);
			}else trans[x][i]=trans[fail[x]][i];
		}
	}
}
int n,m;
int ans;
int dp[N][N];
char s[N];
signed main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",s+1);
		insert(s);
	}
	build();
	memset(dp,-0x3f,sizeof dp);
	dp[0][0]=0;
	for(int len=0;len<m;len++) {
		for(int u=0;u<=cnt;u++) {
			for(int i=0;i<3;i++) {
				dp[len+1][trans[u][i]]=max(dp[len+1][trans[u][i]],dp[len][u]+ed[trans[u][i]])/*printf("%d ",dp[len+1][trans[u][i]])*/;
			}
		}
	}
	for(int u=0;u<=cnt;u++) {
//		cout<<dp[m][u]<<endl;
		ans=max(ans,dp[m][u]);
	}
	cout<<ans<<endl;
	return 0;
}

