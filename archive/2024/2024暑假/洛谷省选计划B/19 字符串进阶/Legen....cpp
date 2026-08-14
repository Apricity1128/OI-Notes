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
int cnt;
const int N=210;
struct mat{
	int a[N][N];
	mat() {	
		memset(a,-0x3f,sizeof a);
	}
	void init() {
		for(int i=0;i<N;i++) a[i][i]=0;
	}
	int * operator [] (const int x) {
		return a[x];
	}
	mat operator * (mat b) {
		mat c;
		for(int i=0;i<=cnt;i++) {
			for(int j=0;j<=cnt;j++) {
				for(int k=0;k<=cnt;k++) {
					c.a[i][j]=max(c.a[i][j],a[i][k]+b.a[k][j] );
				}
			}
		}
		return c;
	}
	void print() {
		for(int i=0;i<=cnt;i++) {
			for(int j=0;j<=cnt;j++) {
				cout<<a[i][j]<<" ";
			}
			cout<<endl; 
		}
	}
};
int a[N];
const int S=26;
int trans[N][S],fail[N],ed[N];
void insert(char *s,int x) {
	int n=strlen(s+1);
	int u=0;
	for(int i=1;i<=n;i++) {
		int c=s[i]-'a';
		if(!trans[u][c]) trans[u][c]=++cnt;
		u=trans[u][c];
	}
	ed[u]+=x;
	return ;
}
mat c;
void build() {
	queue<int>q;
	for(int i=0;i<S;i++) {
		if(trans[0][i]) q.push(trans[0][i]);
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		ed[x]+=ed[fail[x]];
		for(int i=0;i<S;i++) {
			if(trans[x][i]) fail[trans[x][i]]=trans[fail[x]][i],q.push(trans[x][i]);
			else trans[x][i]=trans[fail[x]][i];
		}
	}	
	for(int i=0;i<=cnt;i++) {
		for(int cc=0;cc<26;cc++)
			c[i][trans[i][cc]]=ed[trans[i][cc]];
	}
}
mat ksm(mat a,int b) {
	if(b==1) return a;
	mat s=ksm(a,b/2);
	s=s*s;
	if(b%2==1) s=s*a;
	return s;
}

char s[N];
signed main(){
//	fil();
	int n=read(),l=read();
	for(int i=1;i<=n;i++)  {
		a[i]=read(); 
	}
	for(int i=1;i<=n;i++) {
		scanf("%s",s+1);
		insert(s,a[i]);
	}
	build();
//	c.print();
	c=ksm(c,l);
	mat d;
	d[0][0]=0;
	d=d*c;
	int ans=0;
	for(int i=0;i<=cnt;i++) {
		ans=max(ans,d[0][i]);
	}
	cout<<ans<<endl;
	return 0;
}

