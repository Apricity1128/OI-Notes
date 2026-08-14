#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar(); 
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("brave.in","r",stdin);
	freopen("brave.out","w",stdout);
}
const int N=3050;
char a[N][N];
int cnt[3][N][N];
signed main(){
	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			char c;
			scanf(" %c",&c);
			a[i][j]=c;
		}
	}		
	for(int i=1;i<=n;i++) {
		cnt[1][i][0]=0; //O
		for(int j=1;j<=m;j++) {
			cnt[1][i][j]=cnt[1][i][j-1]+(a[i][j]=='O');
		} 
	}
	for(int j=1;j<=m;j++) {
		for(int i=1;i<=n;i++) {
			cnt[2][i][j]=cnt[2][i-1][j]+(a[i][j]=='I');
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(a[i][j]=='J') {
				ans+= (cnt[1][i][m]-cnt[1][i][j])*(cnt[2][n][j]-cnt[2][i][j]);
//				cout<<ans<<endl;
			}
		}
	}
	cout<<ans;
	return 0;
}
