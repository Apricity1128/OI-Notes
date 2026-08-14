#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1e3+555;
char s[N],t[N];
int f[N][N][2];
int main() {
//	fil();
	scanf("%s",s+1);
	
	scanf("%s",t+1);
	int n=strlen(s+1),m=strlen(t+1);
//	f[0][0][0]=f[0][0][1]=1;
	f[1][0][0]=1,f[0][1][1]=1;
	int ans=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			f[i][j][0]=f[i-1][j][0]*(s[i]!=s[i-1])+f[i-1][j][1]*(s[i]!=t[j]);
			f[i][j][1]=f[i][j-1][0]*(t[j]!=s[i])+f[i][j-1][1]*(t[j]!=t[j-1]);
			ans+=(f[i][j][0]+f[i][j][1])*(i+j-1);
			cout<<f[i][j][0]<<" "<<f[i][j][1]<<"\n";
		}
	}
	cout<<ans<<endl;
	for(int i=1;i<=n;i++) {
	}
	cout<<f[n][m][0]+f[n][m][1]<<endl;
	return 0;
}

