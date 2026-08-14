#include <bits/stdc++.h>
using namespace std;

inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("sample3.in","r",stdin);
	freopen("sample.out","w",stdout);
}
mt19937 mt(time(NULL));

int n,m;
const int N=2500;
char c[N][N];
int s[N][N],sum_lie[N];
int calc(int x,int y,int h,int w) {
	return s[x+h][y+w]+s[x-h][y-w]-s[x-h][y+w]-s[x+h][y-w];
}
void work() {
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",c[i]+1);
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			s[i][j]=0;
			if(c[i-1][j]=='1'&&c[i][j-1]=='1') c[i][j]='1'; 
		}
	} 
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			cout<<c[i][j];
		}
		cout<<"\n";
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			s[i][j]=s[i-1][j]+s[i][j-1]-s[i-1][j-1]+(c[i][j]-'0');
		}
	}
	for(int j=1;j<=m;j++) {
		for(int i=1;i<=n;i++) {
			sum_lie[j]+=(c[i][j]=='1'?10:0);
		}
	}
	
	for(int i=1;i<=n;i++) {
		
	}
}
int main() {
	fil();
	int T=read();
	while(T--) work();
	return 0;
}
